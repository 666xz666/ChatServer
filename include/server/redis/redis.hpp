#ifndef REDIS_H
#define REDIS_H

#include <hiredis/hiredis.h>

#include <functional>
#include <string>
#include <thread>

/*
redis作为集群服务器通信的基于发布-订阅消息队列时，会遇到两个难搞的bug问题，参考我的博客详细描述：
https://blog.csdn.net/QIANGWEIYUAN/article/details/97895611
*/

static const char REDIS_IP[] = "127.0.0.1";
static const int REDIS_PORT = 5379;
static const char REDIS_PASSWORD[] = "123456";

// Redis发布-订阅操作封装类
class Redis
{
       public:
        Redis();
        ~Redis();

        // 连接redis服务器
        bool connect();

        // 向redis指定的通道channel发布消息
        bool publish(int channel, std::string message);

        // 向redis指定的通道subscribe订阅消息
        bool subscribe(int channel);

        // 向redis指定的通道unsubscribe取消订阅消息
        bool unsubscribe(int channel);

        // 在独立线程中接收订阅通道中的消息
        void observer_channel_message();

        // 初始化向业务层上报通道消息的回调对象
        void init_notify_handler(std::function<void(int, std::string)> fn);

       private:
        // hiredis同步上下文对象，负责publish消息
        redisContext *_publish_context;

        // hiredis同步上下文对象，负责subscribe消息
        redisContext *_subcribe_context;

        // Redis登录
        bool _redisLogin(redisContext *c);

        // 回调操作，收到订阅的消息，给service层上报
        std::function<void(int, std::string)> _notify_message_handler;
};

#endif
