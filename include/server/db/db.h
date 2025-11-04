#ifndef DB_H
#define DB_H

#include <muduo/base/Logging.h>
#include <mysql/mysql.h>

#include <iostream>
#include <vector>
using namespace std;
using namespace muduo;

// 数据库配置信息
static string server = "127.0.0.1";
static unsigned int port = 4406;
static string user = "root";
static string password = "123456";
static string dbname = "chat";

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
        bool update(string sql);
        // 批量更新事务，处理回滚, 适用于前后sql不相互依赖
        bool update(vector<string> sqlVec);
        // 查询操作
        MYSQL_RES *query(string sql);
        // 获取连接
        MYSQL *getConnection();

       private:
        MYSQL *_conn;
};

#endif