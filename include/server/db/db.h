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

// 数据库操作类
class MySQL
{
       public:
        // 初始化数据库连接
        MySQL();
        // 释放数据库连接资源
        ~MySQL();
        // 连接数据库
        bool connect();
        // 更新操作
        bool update(std::string sql);
        // 批量更新事务，处理回滚, 适用于前后sql不相互依赖
        bool update(std::vector<std::string> sqlVec);
        // 查询操作
        MYSQL_RES *query(std::string sql);
        // 获取连接
        MYSQL *getConnection();

       private:
        MYSQL *_conn;
};

#endif