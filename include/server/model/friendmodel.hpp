#ifndef FRIENDMODEL_H
#define FRIENDMODEL_H

#include <string>
#include <vector>

#include "user.hpp"
using namespace std;

// 朋友列表数据操作类
class FriendModel
{
       public:
        // 添加好友
        bool insert(int userId, int friendId);
        // 查询好友列表
        vector<User> query(int userId);
};

#endif