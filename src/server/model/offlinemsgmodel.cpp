#include "offlinemsgmodel.hpp"

#include "db.h"

using namespace std;

bool OfflineMsgModel::insert(int userId, string msg)
{
        // 构造sql
        char sql[1024] = {0};
        sprintf(sql, "INSERT INTO offlinemessage VALUES(%d, '%s')", userId,
                msg.c_str());  // FIXME: sql语句中的中文字符引发报错

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                return mysql.update(sql);
        }

        return false;
}

void OfflineMsgModel::remove(int userId)
{
        // 构造sql
        char sql[1024] = {0};
        sprintf(sql, "DELETE FROM offlinemessage WHERE userid = %d", userId);

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                mysql.update(sql);
        }

        // TODO: 处理离线消息删除sql失败的情况
}

vector<string> OfflineMsgModel::query(int userId)
{
        // 返回结果
        vector<string> msgs;

        // 构造sql
        char sql[1024] = {0};
        sprintf(sql, "SELECT message FROM offlinemessage WHERE userid = %d",
                userId);

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                MYSQL_RES* res = mysql.query(sql);
                if (res != nullptr)
                {
                        // 把查询到的所有离线信息放入msgs中
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res)) != nullptr)
                        {
                                msgs.push_back(row[0]);
                        }

                        // 释放查询结果指针
                        mysql_free_result(res);
                }
        }

        return msgs;
}