#ifndef GROUPMODEL_H
#define GROUPMODEL_H

#include <vector>

#include "group.hpp"
#include "public.hpp"

// 群组数据维护操作类
class GroupModel
{
       public:
        // 创建群组, 并为创建者添加群主身份
        bool createGroup(Group &group, int userId);
        // 加入群组
        bool joinGroup(int userId, int groupId, EnGroupRole role);
        // 查询用户所在群组信息
        std::vector<Group> queryGroups(int userId);
        // 根据指定的groupid查询群组用户id列表，除userid自己，主要用户群聊业务给群组其他成员群发消息
        std::vector<int> queryGroupUsers(int userId, int groupId);
};

#endif