#include "usermodel.hpp"

#include <iostream>

#include "db.h"

using namespace std;
using namespace magic_enum;

bool UserModel::insert(User& user)
{
        // 组装sql语句
        char sql[1024] = {0};
        const char* format = R"(
                INSERT INTO user(name, password, state) values('%s', '%s', '%s')
        )";
        sprintf(sql, format, user.getName().c_str(), user.getPassword().c_str(),
                user.getState().c_str());

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                if (mysql.update(sql))
                {
                        // 获取插入成功用户数据的主键id
                        user.setId(mysql_insert_id(mysql.getConnection()));
                        return true;
                }
        }

        return false;
}

User UserModel::getById(int id)
{
        // 组装sql语句
        char sql[1024] = {0};
        const char* format = R"(
                SELECT id, name, password, state 
                FROM user 
                WHERE id = %d
        )";
        sprintf(sql, format, id);

        // 执行查询
        MySQL mysql;
        if (mysql.connect())
        {
                auto res = mysql.query(sql);
                if (res != nullptr)
                {
                        MYSQL_ROW row = mysql_fetch_row(res);
                        if (row != nullptr)
                        {
                                // 构造User对象并返回
                                User user;
                                user.setId(atoi(row[0]));
                                user.setName(row[1]);
                                user.setPassword(row[2]);
                                user.setState(row[3]);

                                mysql_free_result(res);
                                return user;
                        }

                        mysql_free_result(res);
                }
        }

        return User();  // 返回id为-1的无效用户
}

bool UserModel::updateStateById(string state, int id)
{
        // 组装sql语句
        char sql[1024] = {0};
        const char* format = R"(
                UPDATE user 
                SET state = '%s' 
                WHERE id = %d
        )";
        sprintf(sql, format, state.c_str(), id);

        // 执行更新操作
        MySQL mysql;
        if (mysql.connect())
        {
                return mysql.update(sql);
        }

        return false;
}

void UserModel::resetState()
{
        // 构造sql语句
        char sql[1024] = {0};
        const string strOFFLINE = string(enum_name(OFFLINE)),
                     strONLINE = string(enum_name(ONLINE));
        const char* format = R"(
                UPDATE user 
                SET state = '%s' 
                WHERE state = '%s'
        )";
        sprintf(sql, format, strOFFLINE.c_str(), strONLINE.c_str());

        // 执行更新操作
        MySQL mysql;
        if (mysql.connect())
        {
                mysql.update(sql);
        }
}
