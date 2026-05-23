#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    std::string id;
    std::string name;
    std::string category;
    double price;
    int quantity;
    int salesCount;
    std::string lastUpdatedTime;

public:
    // Constructors
    Product();
    Product(std::string id, std::string name, std::string category, double price, int quantity, int salesCount = 0, std::string lastUpdatedTime = "");

    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getQuantity() const;
    int getSalesCount() const;
    std::string getLastUpdatedTime() const;

    // Setters
    void setName(const std::string& name);
    void setCategory(const std::string& category);
    void setPrice(double price);
    void setQuantity(int quantity);
    void setSalesCount(int salesCount);
    void setLastUpdatedTime(const std::string& time);

    // Business Logic Methods
    void reduceStock(int amount);
    void addStock(int amount);
    void incrementSales(int amount);
};

#endif // PRODUCT_H
