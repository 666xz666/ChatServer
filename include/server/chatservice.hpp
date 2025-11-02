#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include <functional>
#include <unordered_map>

#include "json.hpp"
#include "muduo/net/TcpConnection.h"
using namespace std;
using namespace muduo;
using namespace muduo::net;
using namespace nlohmann;

using MsgHandler =
    function<void(const TcpConnectionPtr& conn, json js, Timestamp)>;

class ChatService
{
   public:
    // 获取单例对象的接口函数
    static ChatService* instance();
    // 获取msgid对应的Handler
    MsgHandler getHandler(int msgid);
    // 处理登录业务
    void login(const TcpConnectionPtr& conn, json js, Timestamp);
    // 处理注册业务
    void reg(const TcpConnectionPtr& conn, json js, Timestamp);

   private:
    // 注册消息以及对应的Handler回调操作
    ChatService();

    // 存储消息id和其对应的业务处理方法
    unordered_map<int, MsgHandler> _msgHandlerMap;
};

#endif