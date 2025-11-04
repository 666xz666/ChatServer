#include "groupmodel.hpp"

#include "db.h"

using namespace std;
using namespace magic_enum;

bool GroupModel::createGroup(Group &group, int userId)
{
        // 构造sql
        // 1. 创建群组sql
        char sql1[1024] = {0};
        sprintf(
            sql1,
            "INSERT INTO allgrouop(groupname, groupdesc) VALUES('%s', '%s')",
            group.getGroupName().c_str(), group.getGroupDescription().c_str());
        // 2. 创建群组用户sql
        char sql2[1024] = {0};
        string roleStr = string(enum_name(CREATOR));
        sprintf(sql2,
                "INSERT INTO groupuser(groupid, userid, grouprole) VALUES(%d, "
                "%d, '%s')",
                group.getId(), userId, roleStr.c_str());
        // 3. 组装sql列表
        vector<string> sqlVec;
        sqlVec.push_back(string(sql1));
        sqlVec.push_back(string(sql2));

        // 执行sql
        MySQL mysql;
        if (mysql.connect())
        {
                return mysql.update(sqlVec);
        }

        return false;
}

bool GroupModel::joinGroup(int userId, int groupId, EnGroupRole role)
{
        // 构造sql
        char sql[1024] = {0};
        string roleStr = string(enum_name(role));
        sprintf(sql, "INSERT INTO groupuser VALUES(%d, %d, '%s')", groupId,
                userId, roleStr.c_str());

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
        sprintf(sql,
                "SELECT a.id, a.groupname, a.groupdesc FROM allgroup a \
                    INNER JOIN groupuser b ON a.id = b.groupid \
                    WHERE b.userid = %d",
                userId);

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
                                group.setGroupDescription(row[2]);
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
                sprintf(sql,
                        "SELECT a.id, a.name, a.state, b.grouprole FROM user a \
                            INNER JOIN groupuser b ON a.id = b.userid \
                            WHERE b.groupid = %d",
                        group.getId());

                // 执行sql
                MYSQL_RES *res = mysql.query(sql);
                if (res != nullptr)
                {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res)) != nullptr)
                        {
                                User user;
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
        sprintf(
            sql,
            "SELECT userid FROM groupuser WHERE groupid = %d AND userid != %d",
            groupId, userId);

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
