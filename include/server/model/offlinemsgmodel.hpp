#ifndef OFFLINEMSGMODEL_H
#define OFFLINEMSGMODEL_H

#include <string>
#include <vector>
using namespace std;

// 离线消息数据操作类
class OfflineMsgModel
{
       public:
        // 存储用户离线信息
        bool insert(int userId, string msg);
        // 删除用户离线信息
        void remove(int userId);
        // 查询用户离线信息
        vector<string> query(int userId);

       private:
};

#endif