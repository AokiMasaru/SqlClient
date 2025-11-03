#ifndef SQL_CLIENT_HPP
#define SQL_CLIENT_HPP

#include <string>
#include <sql.h>
#include <sqlext.h>

class SQLClient {
public:
    SQLClient();
    ~SQLClient();

    bool connect(const std::string& dsn);
    void disconnect();
    bool execute(const std::string& query);

private:
    SQLHENV henv;
    SQLHDBC hdbc;
    SQLHSTMT hstmt;
};

#endif // SQL_CLIENT_HPP
