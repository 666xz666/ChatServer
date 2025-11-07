#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include <functional>
#include <mutex>
#include <unordered_map>

#include "friendmodel.hpp"
#include "groupmodel.hpp"
#include "json.hpp"
#include "muduo/net/TcpConnection.h"
#include "offlinemsgmodel.hpp"
#include "redis.hpp"
#include "usermodel.hpp"

using MsgHandler = std::function<void(const muduo::net::TcpConnectionPtr& conn,
                                      nlohmann::json js, muduo::Timestamp)>;

class ChatService
{
       public:
        // 获取单例对象的接口函数
        static ChatService* instance();
        // 获取msgid对应的Handler
        MsgHandler getHandler(int msgid);

        // 处理客户端异常退出
        void clientCloseException(const muduo::net::TcpConnectionPtr& conn);
        // 服务器异常，业务重置方法
        void reset();

        // 从redis消息队列中获取订阅的消息
        void handleRedisSubscribeMessage(int userId, std::string msg);

        // 处理登录业务
        void login(const muduo::net::TcpConnectionPtr& conn, nlohmann::json js,
                   muduo::Timestamp);
        // 处理注销业务
        void logout(const muduo::net::TcpConnectionPtr& conn, nlohmann::json js,
                    muduo::Timestamp);
        // 处理注册业务
        void reg(const muduo::net::TcpConnectionPtr& conn, nlohmann::json js,
                 muduo::Timestamp);
        // 一对一聊天服务
        void oneChat(const muduo::net::TcpConnectionPtr& conn,
                     nlohmann::json js, muduo::Timestamp);
        // 添加好友业务
        void addFriend(const muduo::net::TcpConnectionPtr& conn,
                       nlohmann::json js, muduo::Timestamp);
        // 创建群组业务
        void createGroup(const muduo::net::TcpConnectionPtr& conn,
                         nlohmann::json js, muduo::Timestamp);
        // 加入群组业务
        void joinGroup(const muduo::net::TcpConnectionPtr& conn,
                       nlohmann::json js, muduo::Timestamp);
        // 群组聊天业务
        void groupChat(const muduo::net::TcpConnectionPtr& conn,
                       nlohmann::json js, muduo::Timestamp);

       private:
        // 注册消息以及对应的Handler回调操作
        ChatService();
        // 存储消息id和其对应的业务处理方法
        std::unordered_map<int, MsgHandler> _msgHandlerMap;

        // [要考虑线程安全] 存储在线用户的通信连接
        std::unordered_map<int, muduo::net::TcpConnectionPtr> _userConnMap;
        // 定义互斥锁，保证_userConnMap是线程安全的
        std::mutex _connMutex;

        // 用户数据操作类对象
        UserModel _userModel;
        // 离线信息操作类对象
        OfflineMsgModel _offlineMsgModel;
        // 好友数据操作类对象
        FriendModel _friendModel;
        // 群组数据操作类对象
        GroupModel _groupModel;

        // Redis发布-订阅操作封装类对象
        Redis _redis;
};

#endif