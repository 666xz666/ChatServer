#ifndef PUBLIC_H
#define PUBLIC_H

/**
 * 公共头文件
 */

#include <iostream>
#include <magic_enum.hpp>
#include <unordered_map>
using namespace std;
using namespace magic_enum;

enum EnMsgType {
    LOGIN_MSG = 1,  // 登录消息
                    // （自动递增）
    LOGIN_MSG_ACK,  // 登录消息响应
    REG_MSG,        // 注册消息
    REG_MSG_ACK,    // 注册消息响应

};

enum EnUserState {
    ONLINE,  // 在线
    OFFLINE  // 离线
};

enum EnGroupRole {
    CREATOR,
    NORMAL
};

#endif