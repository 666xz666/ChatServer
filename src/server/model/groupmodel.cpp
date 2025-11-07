#include "groupmodel.hpp"

#include "db.h"

using namespace std;
using namespace magic_enum;

bool GroupModel::createGroup(Group &group, int userId)
{
        // sql1. 创建群组sql
        char sql1[1024] = {0};
        const char *format1 = R"(
                INSERT INTO allgroup(groupname, groupdesc)
                SELECT '%s', '%s'
                WHERE EXISTS (SELECT 1 FROM user WHERE id = %d) 
        )";
        sprintf(sql1, format1, group.getGroupName().c_str(),
                group.getGroupDesc().c_str(), userId);

        bool flag = true;
        MySQL mysql;
        MYSQL *conn = nullptr;
        if (mysql.connect())
        {
                conn = mysql.getConnection();
                if (mysql_autocommit(conn, 0) != 0)
                {
                        return false;
                }

                // 这里已经开启事务
                if (mysql.update(sql1))
                {
                        int groupId = mysql_insert_id(conn);
                        group.setId(groupId);

                        // sql2. 创建群组用户关系
                        char sql2[1024] = {0};
                        string roleStr = string(enum_name(CREATOR));
                        const char *format2 = R"(
                                INSERT INTO groupuser(groupid, userid, grouprole) VALUES(%d, %d, '%s')
                        )";
                        sprintf(sql2, format2, group.getId(), userId,
                                roleStr.c_str());

                        // 执行sql2
                        flag = mysql.update(sql2);
                }
                else
                {
                        flag = false;
                }
        }
        else
        {
                flag = false;
        }

        // 提交或者回滚
        if (flag)
        {
                mysql_commit(conn);
        }
        else
        {
                mysql_rollback(conn);
        }

        return flag;
}

bool GroupModel::joinGroup(int userId, int groupId, EnGroupRole role)
{
        // 构造sql
        char sql[1024] = {0};
        string roleStr = string(enum_name(role));
        const char *format = R"(
                INSERT INTO groupuser(groupid, userid, grouprole)
                SELECT %d, %d, '%s'
                WHERE EXISTS (SELECT 1 FROM user WHERE id = %d)
                AND EXISTS (SELECT 1 FROM allgroup WHERE id = %d)
        )";
        sprintf(sql, format, groupId, userId, roleStr.c_str(), userId, groupId);

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                return mysql.update(sql);
        }

        return false;
}

vector<Group> GroupModel::queryGroups(int userId)
{
        /**
         * 1. 先根据userId查询出该用户所在所有的群组信息
         * 2. 根据群组信息，查询对应的所有群组用户信息并返回返回
         */

        // 1. 根据userId查询出该用户所在所有的群组信息
        // 构造sql
        char sql[1024] = {0};
        const char *format = R"(
                SELECT a.id, a.groupname, a.groupdesc 
                FROM allgroup a INNER JOIN groupuser b 
                ON a.id = b.groupid 
                WHERE b.userid = %d
        )";
        sprintf(sql, format, userId);

        vector<Group> groupVec;
        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                MYSQL_RES *res = mysql.query(sql);
                if (res != nullptr)
                {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res)) != nullptr)
                        {
                                Group group;
                                group.setId(atoi(row[0]));
                                group.setGroupName(row[1]);
                                group.setGroupDesc(row[2]);
                                groupVec.push_back(group);
                        }

                        mysql_free_result(res);
                }
        }

        // 2. 根据群组信息，查询对应所有的群组用户信息并返回
        for (Group &group : groupVec)
        {
                // 构造sql
                char sql[1024] = {0};
                const char *format = R"(
                        SELECT a.id, a.name, a.state, b.grouprole 
                        FROM user a INNER JOIN groupuser b 
                        ON a.id = b.userid 
                        WHERE b.groupid = %d
                )";
                sprintf(sql, format, group.getId());

                // 执行sql
                MYSQL_RES *res = mysql.query(sql);
                if (res != nullptr)
                {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res)) != nullptr)
                        {
                                GroupUser user;
                                user.setId(atoi(row[0]));
                                user.setName(row[1]);
                                user.setState(row[2]);
                                user.setRole(row[3]);
                                group.getUsers().push_back(user);
                        }

                        mysql_free_result(res);
                }
        }

        return groupVec;
}

vector<int> GroupModel::queryGroupUsers(int userId, int groupId)
{
        // 构造sql
        char sql[1024] = {0};
        const char *format = R"(
                SELECT userid 
                FROM groupuser 
                WHERE groupid = %d 
                AND userid != %d
        )";
        sprintf(sql, format, groupId, userId);

        vector<int> idVec;
        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                MYSQL_RES *res = mysql.query(sql);
                if (res != nullptr)
                {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res)) != nullptr)
                        {
                                idVec.push_back(atoi(row[0]));
                        }

                        mysql_free_result(res);
                }
        }

        return idVec;
}
