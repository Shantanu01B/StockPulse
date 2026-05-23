#include "Product.h"
#include <chrono>
#include <iomanip>
#include <sstream>

// Helper to get current time as string
std::string getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");
    return ss.str();
}

Product::Product() : price(0.0), quantity(0), salesCount(0) {}

Product::Product(std::string id, std::string name, std::string category, double price, int quantity, int salesCount, std::string lastUpdatedTime)
    : id(id), name(name), category(category), price(price), quantity(quantity), salesCount(salesCount) {
    if (lastUpdatedTime.empty()) {
        this->lastUpdatedTime = getCurrentTime();
    } else {
        this->lastUpdatedTime = lastUpdatedTime;
    }
}

std::string Product::getId() const { return id; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }
int Product::getSalesCount() const { return salesCount; }
std::string Product::getLastUpdatedTime() const { return lastUpdatedTime; }

void Product::setName(const std::string& name) { this->name = name; this->lastUpdatedTime = getCurrentTime(); }
void Product::setCategory(const std::string& category) { this->category = category; this->lastUpdatedTime = getCurrentTime(); }
void Product::setPrice(double price) { this->price = price; this->lastUpdatedTime = getCurrentTime(); }
void Product::setQuantity(int quantity) { this->quantity = quantity; this->lastUpdatedTime = getCurrentTime(); }
void Product::setSalesCount(int salesCount) { this->salesCount = salesCount; this->lastUpdatedTime = getCurrentTime(); }
void Product::setLastUpdatedTime(const std::string& time) { this->lastUpdatedTime = time; }

void Product::reduceStock(int amount) {
    if (quantity >= amount) {
        quantity -= amount;
        this->lastUpdatedTime = getCurrentTime();
    }
}

void Product::addStock(int amount) {
    if (amount > 0) {
        quantity += amount;
        this->lastUpdatedTime = getCurrentTime();
    }
}

void Product::incrementSales(int amount) {
    if (amount > 0) {
        salesCount += amount;
    }
}
