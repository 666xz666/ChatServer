#include <iostream>

#include "chatserver.hpp"
using namespace std;

#include <muduo/base/Logging.h>

int main()
{
    // FIXME: 设置日志级别为DEBUG便于调试
    // muduo::Logger::setLogLevel(muduo::Logger::DEBUG);

    EventLoop loop;
    InetAddress addr("127.0.0.1", 6000);
    ChatServer server(&loop, addr, "ChatServer");

    server.start();
    loop.loop();

    return 0;
}