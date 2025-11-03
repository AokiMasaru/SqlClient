#include "sql_client.hpp"
#include <iostream>
#include <stdexcept>

SQLClient::SQLClient() : henv(SQL_NULL_HENV), hdbc(SQL_NULL_HDBC), hstmt(SQL_NULL_HSTMT) {
    if (SQL_SUCCESS != SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv)) {
        throw std::runtime_error("Failed to allocate environment handle.");
    }
    if (SQL_SUCCESS != SQLSetEnvAttr(henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0)) {
        throw std::runtime_error("Failed to set ODBC version.");
    }
}

SQLClient::~SQLClient() {
    disconnect();
    if (henv != SQL_NULL_HENV) {
        SQLFreeHandle(SQL_HANDLE_ENV, henv);
    }
}

bool SQLClient::connect(const std::string& dsn) {
    if (SQL_SUCCESS != SQLAllocHandle(SQL_HANDLE_DBC, henv, &hdbc)) {
        return false;
    }

    SQLCHAR out_conn_str[256];
    SQLSMALLINT out_conn_str_len;

    SQLRETURN ret = SQLDriverConnect(hdbc, NULL, (SQLCHAR*)dsn.c_str(), SQL_NTS,
                                   out_conn_str, sizeof(out_conn_str), &out_conn_str_len,
                                   SQL_DRIVER_NOPROMPT);

    return SQL_SUCCEEDED(ret);
}

void SQLClient::disconnect() {
    if (hstmt != SQL_NULL_HSTMT) {
        SQLFreeHandle(SQL_HANDLE_STMT, hstmt);
        hstmt = SQL_NULL_HSTMT;
    }
    if (hdbc != SQL_NULL_HDBC) {
        SQLDisconnect(hdbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hdbc);
        hdbc = SQL_NULL_HDBC;
    }
}

bool SQLClient::execute(const std::string& query) {
    if (hdbc == SQL_NULL_HDBC) {
        return false;
    }

    if (SQL_SUCCESS != SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &hstmt)) {
        return false;
    }

    SQLRETURN ret = SQLExecDirect(hstmt, (SQLCHAR*)query.c_str(), SQL_NTS);

    return SQL_SUCCEEDED(ret);
}
