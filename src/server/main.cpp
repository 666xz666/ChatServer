#include <muduo/base/Logging.h>
#include <signal.h>

#include <iostream>

#include "chatserver.hpp"
#include "chatservice.hpp"

using namespace std;
using namespace muduo;
using namespace muduo::net;

// 服务器异常退出前，处理方法
void resetHandler(int)
{
        ChatService::instance()->reset();
        exit(0);
}

int main(int argc, char **argv)
{
        if (argc < 3)
        {
                cerr << "command invalid! example: ./ChatServer 127.0.0.1 6000"
                     << endl;
                exit(-1);
        }

        // 解析通过命令行参数传递的ip和port
        char *ip = argv[1];
        uint16_t port = atoi(argv[2]);

        // 设置日志级别为DEBUG便于调试
        // muduo::Logger::setLogLevel(muduo::Logger::DEBUG);

        signal(SIGINT, resetHandler);
        signal(SIGTERM, resetHandler);
        signal(SIGABRT, resetHandler);

        EventLoop loop;
        InetAddress addr(ip, port);
        ChatServer server(&loop, addr, "ChatServer");

        server.start();
        loop.loop();

        return 0;
}