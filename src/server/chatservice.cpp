#include "chatservice.hpp"

#include <muduo/base/Logging.h>

#include "public.hpp"

using namespace muduo;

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
    _msgHandlerMap.insert(
        {LOGIN_MSG, std::bind(&ChatService::login, this, _1, _2, _3)});
    _msgHandlerMap.insert(
        {REG_MSG, std::bind(&ChatService::reg, this, _1, _2, _3)});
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
        if (conn->getContext().type() == typeid(int))
        {
            id = boost::any_cast<int>(conn->getContext());
            LOG_INFO << id;// FIXME
            // 从_connMap中删除
            _userConnMap.erase(id);
        }
    }

    // 更新用户的状态信息
    if (id != -1)
    {
        _userModel.updateStateById(string(enum_name(OFFLINE)), id);
    }
}

void ChatService::login(const TcpConnectionPtr& conn, json js, Timestamp)
{
    // LOG_DEBUG<<"do login service...";

    // 解析字段
    int id = js["id"];
    string password = js["password"];

    // 验证登录
    User user = _userModel.getById(id);
    if (user.getId() != -1 && user.getId() == id)
    {
        if (user.getState() == string(enum_name(ONLINE)))
        {
            // 用户已在线
            json response;
            response["msgid"] = LOGIN_MSG_ACK;
            response["errno"] = 2;
            response["errormsg"] = "账号已在线！";
            conn->send(response.dump());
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
            conn->setContext(id);

            // 更新用户状态信息
            _userModel.updateStateById(string(enum_name(ONLINE)), id);

            // 响应
            json response;
            response["msgid"] = LOGIN_MSG_ACK;
            response["errno"] = 0;
            response["id"] = user.getId();
            response["name"] = user.getName();
            conn->send(response.dump());
        }
    }
    else
    {
        // 验证失败
        json response;
        response["msgid"] = LOGIN_MSG_ACK;
        response["errno"] = 1;
        response["errormsg"] = "用户名或密码错误！";
        conn->send(response.dump());
    }
}

void ChatService::reg(const TcpConnectionPtr& conn, json js, Timestamp)
{
    // LOG_DEBUG<<"do register service...";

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
        conn->send(response.dump());
    }
    else
    {
        // 注册失败响应
        json response;
        response["msgid"] = REG_MSG_ACK;
        response["errno"] = 1;
        conn->send(response.dump());
    }
}