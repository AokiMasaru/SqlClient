#include <gtest/gtest.h>
#include "sql_client.hpp"

TEST(SQLClientTest, Instantiation) {
    ASSERT_NO_THROW(SQLClient client);
}

TEST(SQLClientTest, ConnectAndDisconnect) {
    SQLClient client;
    ASSERT_TRUE(client.connect("DSN=my-odbc-dsn;"));
    client.disconnect();
}

TEST(SQLClientTest, Execute) {
    SQLClient client;
    ASSERT_TRUE(client.connect("DSN=my-odbc-dsn;"));
    ASSERT_TRUE(client.execute("SELECT 1;"));
    client.disconnect();
}
