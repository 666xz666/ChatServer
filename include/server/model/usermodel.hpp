#ifndef USERMODEL_H
#define USERMODEL_H

#include "public.hpp"
#include "user.hpp"

// 用户数据操作类
class UserModel
{
       public:
        // user表的增加方法
        bool insert(User &user);
        // 通过id获取对象
        User getById(int id);
        // user表的字段更新操作
        bool updateStateById(std::string state, int id);

        // 用户全部设置成离线
        void resetState();

       private:
};

#endif