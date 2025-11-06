#ifndef DB_H
#define DB_H

#include <muduo/base/Logging.h>
#include <mysql/mysql.h>

#include <iostream>
#include <vector>

// 数据库配置信息
static std::string server = "127.0.0.1";
static unsigned int port = 4406;
static std::string user = "root";
static std::string password = "123456";
static std::string dbname = "chat";

/**
// START TRANSACTION 第二个参数为 0：关闭自动提交；1：开启自动提交（默认）
int ret = mysql_autocommit(conn, 0);

// 若干次查询语句
mysql_query(conn, sql) * n ...

// 事务回滚
mysql_rollback(conn)

// 事务提交
mysql_commit(conn)

// 关闭连接
mysql_close(conn)
*/
// 数据库操作类
class MySQL
{
       public:
        // 初始化数据库连接，默认不开启事务
        MySQL();
        // 释放数据库连接资源
        ~MySQL();
        // 连接数据库
        bool connect();
        // 更新操作
        bool update(std::string sql);
        // 查询操作
        MYSQL_RES *query(std::string sql);
        // 获取连接
        MYSQL *getConnection();

       private:
        MYSQL *_conn;
        bool _autoCommit;
};

#endif