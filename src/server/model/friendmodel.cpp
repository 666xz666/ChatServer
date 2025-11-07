#include "friendmodel.hpp"

#include "db.h"

using namespace std;

bool FriendModel::insert(int userId, int friendId)
{
        // 1.组装sql语句
        char sql[1024] = {0};
        const char* format = R"(
                INSERT INTO friend (userid, friendid) 
                SELECT %d, %d 
                WHERE EXISTS (SELECT 1 FROM user WHERE id = %d) 
                AND EXISTS (SELECT 1 FROM user WHERE id = %d) 
                AND NOT EXISTS (
                        SELECT 1 FROM friend 
                        WHERE (userid = %d AND friendid = %d) 
                )
        )";
        sprintf(sql, format, userId, friendId, userId, friendId, userId,
                friendId, userId, friendId);

        // 2.执行sql语句
        MySQL mysql;
        if (mysql.connect())
        {
                return mysql.update(sql);
        }

        return false;
}

vector<User> FriendModel::query(int userId)
{
        // 组装sql语句
        char sql[1024] = {0};
        const char* format = R"(
                SELECT a.id, a.name, a.state 
                FROM user a INNER JOIN friend b 
                ON b.friendid = a.id 
                WHERE b.userid = %d
        )";
        sprintf(sql, format, userId);

        // 执行sql
        vector<User> vec;
        MySQL mysql;
        if (mysql.connect())
        {
                MYSQL_RES* result = mysql.query(sql);
                if (result != nullptr)
                {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(result)) != nullptr)
                        {
                                User user;
                                user.setId(atoi(row[0]));
                                user.setName(row[1]);
                                user.setState(row[2]);
                                vec.push_back(user);
                        }

                        mysql_free_result(result);
                }
        }

        return vec;
}