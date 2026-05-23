#include "DatabaseManager.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <iostream>

DatabaseManager::DatabaseManager() : conn(nullptr) {
    loadConfig();
    connectDB();
}

DatabaseManager::~DatabaseManager() {
    if (conn) {
        mysql_close(conn);
        conn = nullptr;
    }
}

void DatabaseManager::loadConfig() {
    // Set default values in case file doesn't exist
    host = "localhost";
    user = "root";
    password = "";
    database = "stockpulse";
    port = 3306;

    std::ifstream file("db_config.txt");
    if (!file.is_open()) {
        // File doesn't exist, create it with default values
        std::ofstream outFile("db_config.txt");
        if (outFile.is_open()) {
            outFile << "host=localhost\n";
            outFile << "user=root\n";
            outFile << "password=\n";
            outFile << "database=stockpulse\n";
            outFile << "port=3306\n";
            outFile.close();
        }
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string key, value;
        if (std::getline(ss, key, '=') && std::getline(ss, value)) {
            // Remove carriage return if read on Windows with \r\n
            if (!value.empty() && value.back() == '\r') {
                value.pop_back();
            }
            if (key == "host") host = value;
            else if (key == "user") user = value;
            else if (key == "password") password = value;
            else if (key == "database") database = value;
            else if (key == "port") port = std::stoul(value);
        }
    }
    file.close();
}

bool DatabaseManager::connectDB() {
    conn = mysql_init(nullptr);
    if (!conn) {
        Logger::getInstance().log(Logger::Level::ERR, "MySQL initialization failed.");
        return false;
    }

    // Connect to database server (without selecting schema first to ensure we can create it)
    if (!mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(), nullptr, port, nullptr, 0)) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to connect to MySQL server: " + std::string(mysql_error(conn)));
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    // Create database if it does not exist
    std::string createDbQuery = "CREATE DATABASE IF NOT EXISTS " + database;
    if (mysql_query(conn, createDbQuery.c_str())) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to create database: " + std::string(mysql_error(conn)));
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    // Select database
    if (mysql_select_db(conn, database.c_str())) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to select database: " + std::string(mysql_error(conn)));
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    // Create products table if it does not exist
    std::string createTableQuery = 
        "CREATE TABLE IF NOT EXISTS products ("
        "id VARCHAR(50) PRIMARY KEY, "
        "name VARCHAR(100) NOT NULL, "
        "category VARCHAR(100), "
        "price DOUBLE NOT NULL, "
        "quantity INT NOT NULL, "
        "sales_count INT DEFAULT 0, "
        "last_updated VARCHAR(100)"
        ")";

    if (mysql_query(conn, createTableQuery.c_str())) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to create products table: " + std::string(mysql_error(conn)));
        mysql_close(conn);
        conn = nullptr;
        return false;
    }

    Logger::getInstance().log(Logger::Level::SUCCESS, "Successfully connected to MySQL database: " + database);
    return true;
}

std::map<std::string, Product> DatabaseManager::loadData() {
    std::map<std::string, Product> inventory;
    if (!conn) {
        Logger::getInstance().log(Logger::Level::WARNING, "Database connection not active. Starting with empty inventory.");
        return inventory;
    }

    std::string query = "SELECT id, name, category, price, quantity, sales_count, last_updated FROM products";
    if (mysql_query(conn, query.c_str())) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to load products: " + std::string(mysql_error(conn)));
        return inventory;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        Logger::getInstance().log(Logger::Level::ERR, "Failed to retrieve result set: " + std::string(mysql_error(conn)));
        return inventory;
    }

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        std::string id = row[0] ? row[0] : "";
        std::string name = row[1] ? row[1] : "";
        std::string category = row[2] ? row[2] : "";
        double price = row[3] ? std::stod(row[3]) : 0.0;
        int qty = row[4] ? std::stoi(row[4]) : 0;
        int sales = row[5] ? std::stoi(row[5]) : 0;
        std::string lastUpdated = row[6] ? row[6] : "";

        Product p(id, name, category, price, qty, sales, lastUpdated);
        inventory[id] = p;
    }

    mysql_free_result(res);
    Logger::getInstance().log(Logger::Level::INFO, "Inventory loaded successfully from MySQL.");
    return inventory;
}

bool DatabaseManager::saveData(const std::map<std::string, Product>& inventory) {
    if (!conn) {
        Logger::getInstance().log(Logger::Level::ERR, "Database connection not active. Cannot save inventory.");
        return false;
    }

    // Upsert each product in the map using standard SQL commands
    for (const auto& pair : inventory) {
        const Product& p = pair.second;
        
        std::stringstream ss;
        ss << "INSERT INTO products (id, name, category, price, quantity, sales_count, last_updated) VALUES ("
           << "'" << p.getId() << "', "
           << "'" << p.getName() << "', "
           << "'" << p.getCategory() << "', "
           << p.getPrice() << ", "
           << p.getQuantity() << ", "
           << p.getSalesCount() << ", "
           << "'" << p.getLastUpdatedTime() << "'"
           << ") ON DUPLICATE KEY UPDATE "
           << "name = '" << p.getName() << "', "
           << "category = '" << p.getCategory() << "', "
           << "price = " << p.getPrice() << ", "
           << "quantity = " << p.getQuantity() << ", "
           << "sales_count = " << p.getSalesCount() << ", "
           << "last_updated = '" << p.getLastUpdatedTime() << "'";

        std::string query = ss.str();
        if (mysql_query(conn, query.c_str())) {
            Logger::getInstance().log(Logger::Level::ERR, "Failed to save product " + p.getName() + ": " + std::string(mysql_error(conn)));
            return false;
        }
    }

    return true;
}
