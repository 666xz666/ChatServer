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
                // C/C++代码默认的编码字符是ASCII，如果不设置，从MySQL上拉下来的中文显示乱码
                mysql_query(_conn, "set names gbk");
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

bool MySQL::update(vector<string> sqlVec)
{
        if (sqlVec.empty())
        {
                return true;
        }

        // 开启事务
        if (mysql_query(_conn, "START TRANSACTION"))
        {
                LOG_INFO << "Failed to start transaction: "
                         << mysql_error(_conn);
                return false;
        }

        bool success = true;

        // 执行所有SQL语句
        for (const auto& sql : sqlVec)
        {
                if (mysql_query(_conn, sql.c_str()))
                {
                        LOG_INFO << __FILE__ << ":" << __LINE__ << ":"
                                 << "[ERROR]批量更新失败! sql: " << sql
                                 << " msg: " << mysql_error(_conn);
                        success = false;
                        break;
                }
                LOG_INFO << "execute batch update sql: " << sql;
        }

        // 根据执行结果提交或回滚事务
        if (success)
        {
                mysql_query(_conn, "COMMIT");
                LOG_INFO << "Transaction committed successfully";
        }
        else
        {
                mysql_query(_conn, "ROLLBACK");
                LOG_INFO << "Transaction rolled back due to error";
        }

        return success;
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