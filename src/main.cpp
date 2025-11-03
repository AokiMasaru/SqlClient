#include <iostream>
#include "sql_client.hpp"

int main() {
    try {
        SQLClient client;
        if (client.connect("DSN=my-odbc-dsn;")) {
            std::cout << "Connected to the database." << std::endl;
            client.execute("SELECT * FROM users;");
            client.disconnect();
            std::cout << "Disconnected from the database." << std::endl;
        } else {
            std::cerr << "Failed to connect to the database." << std::endl;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}
