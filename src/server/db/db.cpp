#include "db.h"

using namespace std;

MySQL::MySQL() { _conn = mysql_init(nullptr); }

MySQL::~MySQL()
{
        if (_conn != nullptr) mysql_close(_conn);
}

bool MySQL::connect()
{
        MYSQL* p = mysql_real_connect(_conn, server.c_str(), user.c_str(),
                                      password.c_str(), dbname.c_str(), port,
                                      nullptr, 0);
        if (p != nullptr)
        {
                // 设置连接编码，确保客户端、连接、结果集的编码统一为 utf8mb4
                // 注意，就算数据库编码提前设置为utf8mb4也要设置连接编码，否则会出问题
                mysql_query(_conn, "SET NAMES utf8mb4");
                // LOG_INFO << "connect mysql success!";
        }
        else
        {
                LOG_INFO << "connect mysql error! msg: " << mysql_errno(_conn);
        }

        return p;
}

MYSQL* MySQL::getConnection() { return _conn; }

bool MySQL::update(string sql)
{
        if (mysql_query(_conn, sql.c_str()))
        {
                const char* errorMsg = mysql_error(_conn);
                LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql
                         << "[ERROR]更新失败! sql: " << sql
                         << " msg: " << errorMsg;
                return false;
        }

        LOG_INFO << "execute update sql: " << sql;
        return true;
}

MYSQL_RES* MySQL::query(string sql)
{
        if (mysql_query(_conn, sql.c_str()))
        {
                LOG_INFO << __FILE__ << ":" << __LINE__ << ":" << sql
                         << "[ERROR]查询失败! sql: " << sql
                         << " msg: " << mysql_error(_conn);
                return nullptr;
        }

        LOG_INFO << "execute query sql: " << sql;
        return mysql_use_result(_conn);
}


