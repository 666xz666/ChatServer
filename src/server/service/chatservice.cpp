#include "chatservice.hpp"

#include <muduo/base/Logging.h>

#include "public.hpp"

using namespace muduo;
using namespace muduo::net;
using namespace magic_enum;
using namespace std;
using namespace nlohmann;

ChatService* ChatService::instance()
{
        /**
         * 静态局部变量初始化：C++11标准规定，静态局部变量的初始化是线程安全的，编译器会自动处理同步机制
         * 唯一实例保证：static ChatService service;
         * 在整个程序生命周期内只初始化一次，避免了多次创建实例的问题
         * 内存安全：静态变量存储在全局数据区，不会因为函数结束而销毁，确保返回的指针始终有效
         * 无需额外同步：不需要手动添加互斥锁或其他同步机制，语言标准已经保证了线程安全
         * 这种单例模式实现方式是现代C++推荐的线程安全单例写法。
         */
        static ChatService service;
        return &service;
}

ChatService::ChatService()
{
        // 用户基本业务相关事件处理回调
        _msgHandlerMap.insert(
            {LOGIN_MSG, std::bind(&ChatService::login, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {REG_MSG, std::bind(&ChatService::reg, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {ONE_CHAT_MSG, std::bind(&ChatService::oneChat, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {ADD_FRIEND_MSG,
             std::bind(&ChatService::addFriend, this, _1, _2, _3)});

        // 群组业务相关业务事件处理回调
        _msgHandlerMap.insert(
            {CREATE_GROUP_MSG,
             std::bind(&ChatService::createGroup, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {JOIN_GROUP_MSG,
             std::bind(&ChatService::joinGroup, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {GROUP_CHAT_MSG,
             std::bind(&ChatService::groupChat, this, _1, _2, _3)});
        _msgHandlerMap.insert(
            {LOGOUT_MSG, std::bind(&ChatService::logout, this, _1, _2, _3)});

        // 连接Redis
        if (_redis.connect())
        {
                // 设置上报信息的回调
                _redis.init_notify_handler(std::bind(
                    &ChatService::handleRedisSubscribeMessage, this, _1, _2));
        }
        else
        {
                LOG_INFO << "[ERROR]未获取Redis连接";
        }
}

MsgHandler ChatService::getHandler(int msgid)
{
        auto find = _msgHandlerMap.find(msgid);
        if (find == _msgHandlerMap.end())
        {
                // 没找到对应的Handler
                return [=](const TcpConnectionPtr& conn, json js, Timestamp) {
                        LOG_ERROR << "msgid: " << msgid << " can not find!";
                };
        }
        else
        {
                return _msgHandlerMap[msgid];
        }
}

void ChatService::clientCloseException(const TcpConnectionPtr& conn)
{
        int id = -1;
        {
                lock_guard<mutex> lock(_connMutex);
                // 从连接上下文中获取用户id，直接根据键值删除连接映射
                if (conn->getContext().type() == typeid(json))
                {
                        auto contextJs =
                            boost::any_cast<json>(conn->getContext());
                        id = contextJs["id"];
                        // 从_connMap中删除
                        _userConnMap.erase(id);
                }
        }

        if (id != -1)
        {
                // 在redis中取消订阅
                _redis.unsubscribe(id);

                // 更新数据表中的在线状态
                _userModel.updateStateById(string(enum_name(OFFLINE)), id);
        }
}

void ChatService::reset()
{
        // 用户全部离线
        _userModel.resetState();
}

/**
 * // TODO: listed below
 * 1. errno枚举细化
 * 2. 考虑配置中心动态加载配置
 * 3. 考虑使用数据库连接池
 * 4. 基于Qt实现客户端
 * 5. 扩展消息类型
 * 6. 考虑兼容protobuf做序列化
 */

void ChatService::login(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // LOG_DEBUG<<"do login service...";

        // 解析字段
        int id = js["id"];
        string password = js["password"];

        // 验证登录
        User user = _userModel.getById(id);
        if (user.getId() != -1 && user.getId() == id &&
            user.getPassword() == password)
        {
                if (user.getState() == string(enum_name(ONLINE)))
                {
                        // 用户已在线
                        json response;
                        response["msgid"] = LOGIN_MSG_ACK;
                        response["errno"] = 2;
                        response["errmsg"] = "账号已在线！";
                        conn->send(response.dump(JSON_DUMP_INDENT));
                }
                else
                {
                        // 登录成功

                        // 保存在线用户对应的连接
                        {
                                // trick: 互斥锁在上一个花括号作用域内生效！
                                lock_guard<mutex> lock(_connMutex);
                                _userConnMap.insert({id, conn});
                        }

                        // 在连接上下文中保存用户id
                        json contextJs;
                        contextJs["id"] = id;
                        conn->setContext(contextJs);

                        // 向redis订阅channel(id)
                        _redis.subscribe(id);

                        // 更新用户状态信息
                        _userModel.updateStateById(string(enum_name(ONLINE)),
                                                   id);

                        // 响应
                        json response;
                        response["msgid"] = LOGIN_MSG_ACK;
                        response["errno"] = 0;
                        response["id"] = user.getId();
                        response["name"] = user.getName();

                        // 查询登录用户是否有离线消息
                        vector<string> msgs = _offlineMsgModel.query(id);
                        response["offlinemsgs"] = msgs;
                        // 读取该用户的离线消息后，把该用户的所有离线消息删除
                        _offlineMsgModel.remove(id);

                        // 查询好友信息并返回
                        vector<User> friends = _friendModel.query(id);
                        vector<string> vecFriends;
                        for (auto& _friend : friends)
                        {
                                json js;
                                js["id"] = _friend.getId();
                                js["name"] = _friend.getName();
                                js["state"] = _friend.getState();
                                vecFriends.push_back(js.dump(JSON_DUMP_INDENT));
                        }
                        response["friends"] = vecFriends;

                        vector<Group> groupVec = _groupModel.queryGroups(id);
                        vector<string> vecGroups;
                        for (auto& group : groupVec)
                        {
                                json js;
                                js["id"] = group.getId();
                                js["groupname"] = group.getGroupName();
                                js["groupdesc"] = group.getGroupDesc();
                                vector<string> vecGroupUsers;
                                for (auto& groupUser : group.getUsers())
                                {
                                        json js;
                                        js["id"] = groupUser.getId();
                                        js["name"] = groupUser.getName();
                                        js["state"] = groupUser.getState();
                                        js["role"] = groupUser.getRole();

                                        vecGroupUsers.push_back(
                                            js.dump(JSON_DUMP_INDENT));
                                }
                                js["users"] = vecGroupUsers;
                                vecGroups.push_back(js.dump(JSON_DUMP_INDENT));
                        }
                        response["groups"] = vecGroups;

                        conn->send(response.dump(JSON_DUMP_INDENT));
                }
        }
        else
        {
                // 验证失败
                json response;
                response["msgid"] = LOGIN_MSG_ACK;
                response["errno"] = 1;
                response["errmsg"] = "用户名或密码错误！";
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
}

void ChatService::logout(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        int id = js["id"];

        // 离线
        _userModel.updateStateById(string(enum_name(OFFLINE)), id);

        {
                lock_guard<mutex> lock(_connMutex);
                _userConnMap.erase(id);
        }

        // 在redis中取消订阅
        _redis.unsubscribe(id);

        // 响应
        json response;
        response["msgid"] = LOGOUT_MSG_ACK;
        response["errno"] = 0;
        conn->send(response.dump(JSON_DUMP_INDENT));
}

void ChatService::reg(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        string name = js["name"];
        string pwd = js["password"];

        // 构造ORM
        User user;
        user.setName(name);
        user.setPassword(pwd);

        // 执行插入
        bool state = _userModel.insert(user);
        if (state)
        {
                // 注册成功响应
                json response;
                response["msgid"] = REG_MSG_ACK;
                response["errno"] = 0;
                response["id"] = user.getId();
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
        else
        {
                // 注册失败响应
                json response;
                response["msgid"] = REG_MSG_ACK;
                response["errno"] = 1;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
}

void ChatService::oneChat(const TcpConnectionPtr& conn, json js, Timestamp)
{
        /**
         * msgid, id, name, to, msg
         */

        // 解析发送对象用户id
        int toId = js["toid"];

        // 判断是否在线，如果在线获取连接
        bool isOnline = false;
        if (toId != -1)
        {
                lock_guard<mutex> lock(_connMutex);
                auto it = _userConnMap.find(toId);
                if (it != _userConnMap.end())
                {
                        isOnline = true;
                        // 在线，直接转发消息
                        _userConnMap[toId]->send(js.dump(JSON_DUMP_INDENT));

                        json response;
                        response["msgid"] = ONE_CHAT_MSG_ACK;
                        response["errno"] = 0;
                        conn->send(response.dump(JSON_DUMP_INDENT));
                }
        }

        // 在表中查看是不是登录到别的服务器上了
        User toUser = _userModel.getById(toId);
        isOnline = toUser.getState() == string(enum_name(ONLINE));
        if (isOnline)
        {
                // 在线，但是不在这台服务器中登录
                _redis.publish(toId, js.dump());
                json response;
                response["msgid"] = ONE_CHAT_MSG_ACK;
                response["errno"] = 0;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
        else
        {
                // toId用户离线，存储离线消息
                if (_offlineMsgModel.insert(toId, js.dump()))
                {
                        json response;
                        response["msgid"] = ONE_CHAT_MSG_ACK;
                        response["errno"] = 0;
                        conn->send(response.dump(JSON_DUMP_INDENT));
                }
                else
                {
                        json response;
                        response["msgid"] = ONE_CHAT_MSG_ACK;
                        response["errno"] = 1;
                        conn->send(response.dump(JSON_DUMP_INDENT));
                }
        }
}

void ChatService::addFriend(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        int id = js["id"];
        int friendId = js["friendid"];

        // 添加好友
        bool res = _friendModel.insert(id, friendId);

        if (res)
        {
                // 添加成功
                json response;
                response["msgid"] = ADD_FRIEND_MSG_ACK;
                response["errno"] = 0;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
        else
        {
                // 添加失败
                json response;
                response["msgid"] = ADD_FRIEND_MSG_ACK;
                response["errno"] = 1;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
}

void ChatService::createGroup(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        int userId = js["id"];
        string name = js["groupname"];
        string desc = js["groupdesc"];

        // 创建群组
        Group group(-1, name, desc);
        if (_groupModel.createGroup(group, userId))
        {
                // 创建成功
                json response;
                response["msgid"] = CREATE_GROUP_MSG_ACK;
                response["errno"] = 0;
                response["groupid"] = group.getId();
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
        else
        {
                // 创建失败
                json response;
                response["msgid"] = CREATE_GROUP_MSG_ACK;
                response["errno"] = 1;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
}

void ChatService::joinGroup(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        int userId = js["id"];
        int groupId = js["groupid"];
        if (_groupModel.joinGroup(userId, groupId, NORMAL))
        {
                // 添加成功
                json response;
                response["msgid"] = JOIN_GROUP_MSG_ACK;
                response["errno"] = 0;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
        else
        {
                // 添加失败
                json response;
                response["msgid"] = JOIN_GROUP_MSG_ACK;
                response["errno"] = 1;
                conn->send(response.dump(JSON_DUMP_INDENT));
        }
}

void ChatService::groupChat(const TcpConnectionPtr& conn, json js, Timestamp)
{
        // 解析字段
        int userId = js["id"];
        int groupId = js["groupid"];
        vector<int> userIds = _groupModel.queryGroupUsers(userId, groupId);
        for (auto id : userIds)
        {
                lock_guard<mutex> lock(_connMutex);
                auto it = _userConnMap.find(id);
                if (it != _userConnMap.end())
                {
                        // 在线，转发消息
                        _userConnMap[id]->send(js.dump(JSON_DUMP_INDENT));
                }
                else
                {
                        User user = _userModel.getById(id);
                        if (user.getState() == string(enum_name(ONLINE)))
                        {
                                // 在别的服务器登录
                                _redis.publish(id, js.dump());
                        }
                        else
                        {
                                // 离线，存储离线消息
                                _offlineMsgModel.insert(id, js.dump());
                        }
                }
        }
}

// 从redis消息队列中获取订阅的消息
void ChatService::handleRedisSubscribeMessage(int userId, string msg)
{
        lock_guard<mutex> lock(_connMutex);
        auto it = _userConnMap.find(userId);
        if (it != _userConnMap.end())
        {
                it->second->send(msg);
        }
        else
        {
                // 可能在消息被发布到被订阅过程中用户下线
                // 存储离线信息
                _offlineMsgModel.insert(userId, msg);
        }
}
