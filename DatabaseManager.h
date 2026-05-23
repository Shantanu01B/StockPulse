#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include "Product.h"
#include <mysql.h>
#include <map>
#include <string>

class DatabaseManager {
private:
    // Database connection parameters loaded dynamically
    std::string host;
    std::string user;
    std::string password;
    std::string database;
    unsigned int port;

    MYSQL* conn;

    // Helper functions
    void loadConfig();
    bool connectDB();

public:
    DatabaseManager();
    ~DatabaseManager();
    
    // Load products from MySQL table
    std::map<std::string, Product> loadData();

    // Save products from map to MySQL table
    bool saveData(const std::map<std::string, Product>& inventory);
};

#endif // DATABASE_MANAGER_H
