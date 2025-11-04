#ifndef PUBLIC_H
#define PUBLIC_H

/**
 * 公共头文件
 */

#include <iostream>
#include <magic_enum.hpp>
#include <unordered_map>

// 消息类型枚举
enum EnMsgType {
        LOGIN_MSG = 1,       // 登录消息
                             // （自动递增）
        LOGIN_MSG_ACK,       // 登录消息响应
        REG_MSG,             // 注册消息
        REG_MSG_ACK,         // 注册消息响应
        ONE_CHAT_MSG,        // 点对点聊天消息
        ONE_CHAT_MSG_ACK,    // 点对点聊天消息响应
        ADD_FRIEND_MSG,      // 添加好友消息
        ADD_FRIEND_MSG_ACK,  // 添加好友消息响应

        CREATE_GROUP_MSG,      // 创建群消息
        CREATE_GROUP_MSG_ACK,  // 创建群消息响应
        JOIN_GROUP_MSG,        // 加入群组消息
        JOIN_GROUP_MSG_ACK,    // 加入群组消息响应
        GROUP_CHAT_MSG,        // 群聊天消息
        GROUP_CHAT_MSG_ACK,    // 群聊天消息响应
        LOGOUT_MSG,            // 退出登录消息
        LOGOUT_MSG_ACK,        // 退出登录消息响应
};

// 用户的在线状态枚举
enum EnUserState {
        ONLINE,  // 在线
        OFFLINE  // 离线
};

// 用户的群身份枚举
enum EnGroupRole { CREATOR, NORMAL };

static const int JSON_DUMP_INDENT = 4;  // json对象序列化时格式化缩进值

#endif