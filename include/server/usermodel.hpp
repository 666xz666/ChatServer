#ifndef USERMODEL_H
#define USERMODEL_H

#include "user.hpp"

// 用户数据库操作类
class UserModel
{
   public:
    // user表的增加方法
    bool insert(User &user);
    // 通过id获取对象
    User getById(int id);
    // user表的字段更新操作
    bool updateStateById(string state, int id);

   private:
};

#endif