#include "chatservice.hpp"

#include "public.hpp"
#include <muduo/base/Logging.h>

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
            LOG_ERROR << "msgid: "<<msgid<<" can not find!";
        };
    }
    else
    {
        return _msgHandlerMap[msgid];
    }
}

void ChatService::login(const TcpConnectionPtr& conn, json js, Timestamp)
{
    LOG_DEBUG<<"do login service...";
}

void ChatService::reg(const TcpConnectionPtr& conn, json js, Timestamp)
{
    LOG_DEBUG<<"do register service...";
    
}