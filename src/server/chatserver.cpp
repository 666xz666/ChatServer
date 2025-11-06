#include "chatserver.hpp"

#include <functional>

#include "chatservice.hpp"
#include <muduo/base/Logging.h>
#include "json.hpp"

using namespace std;
using namespace placeholders;
using namespace nlohmann;
using namespace muduo;
using namespace muduo::net;

ChatServer::ChatServer(EventLoop* loop, const InetAddress& listenAddr,
                       const string& nameArg)
    : _server(loop, listenAddr, nameArg), _loop(loop)
{
        // 注册连接回调
        _server.setConnectionCallback(
            std::bind(&ChatServer::onConnection, this, _1));

        // 注册消息回调
        _server.setMessageCallback(
            std::bind(&ChatServer::onMessage, this, _1, _2, _3));

        // 设置线程数量
        _server.setThreadNum(4);
}

void ChatServer::start() { _server.start(); }

void ChatServer::onConnection(const TcpConnectionPtr& conn)
{
        // 客户端断开连接
        if (!conn->connected())
        {
                ChatService::instance()->clientCloseException(conn);
                conn->shutdown();
        }
}

void ChatServer::onMessage(const TcpConnectionPtr& conn, Buffer* buffer,
                           Timestamp time)
{
        string buf = buffer->retrieveAllAsString();
        // 数据反序列化
        json js = json::parse(buf);
        /**
         * 为了解耦网络模块和业务模块
         * 设计handler采用回调函数根据js["msgid"]进行对应处理
         */
        try
        {
                auto msgHandler =
                    ChatService::instance()->getHandler(js["msgid"].get<int>());
                msgHandler(conn, js, time);
        }
        catch (const std::exception& e)
        {
                LOG_ERROR << "JSON parse error or handler not found: "
                          << e.what();
                return;
        }
}
