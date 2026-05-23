#include "InventoryManager.h"
#include "Logger.h"

InventoryManager::InventoryManager(int threshold) : lowStockThreshold(threshold) {
    inventory = dbManager.loadData();
}

InventoryManager::~InventoryManager() {
    saveData();
}

void InventoryManager::saveData() {
    std::lock_guard<std::mutex> lock(invMutex);
    if(dbManager.saveData(inventory)) {
        Logger::getInstance().log(Logger::Level::SUCCESS, "Inventory data saved successfully.");
    }
}

bool InventoryManager::addProduct(const Product& product) {
    std::lock_guard<std::mutex> lock(invMutex);
    if (inventory.find(product.getId()) != inventory.end()) {
        Logger::getInstance().log(Logger::Level::ERR, "Product with ID " + product.getId() + " already exists.");
        return false;
    }
    inventory[product.getId()] = product;
    Logger::getInstance().log(Logger::Level::INFO, "Product Added Successfully: " + product.getName());
    return true;
}

bool InventoryManager::removeProduct(const std::string& id) {
    std::lock_guard<std::mutex> lock(invMutex);
    if (inventory.erase(id) > 0) {
        Logger::getInstance().log(Logger::Level::INFO, "Product " + id + " removed.");
        return true;
    }
    Logger::getInstance().log(Logger::Level::ERR, "Product ID " + id + " not found for removal.");
    return false;
}

bool InventoryManager::updateStock(const std::string& id, int additionalQuantity) {
    std::lock_guard<std::mutex> lock(invMutex);
    auto it = inventory.find(id);
    if (it != inventory.end()) {
        it->second.addStock(additionalQuantity);
        Logger::getInstance().log(Logger::Level::SUCCESS, "Stock Updated for " + it->second.getName() + " (+" + std::to_string(additionalQuantity) + ")");
        Logger::getInstance().log(Logger::Level::INFO, "Current Stock: " + std::to_string(it->second.getQuantity()) + " units");
        return true;
    }
    Logger::getInstance().log(Logger::Level::ERR, "Product ID " + id + " not found for stock update.");
    return false;
}

bool InventoryManager::processSale(const std::string& id, int quantity) {
    std::lock_guard<std::mutex> lock(invMutex);
    auto it = inventory.find(id);
    if (it != inventory.end()) {
        if (it->second.getQuantity() >= quantity) {
            it->second.reduceStock(quantity);
            it->second.incrementSales(quantity);
            Logger::getInstance().log(Logger::Level::INFO, "Product Sold: " + it->second.getName() + " (" + std::to_string(quantity) + " units)");
            Logger::getInstance().log(Logger::Level::INFO, "Remaining Stock: " + std::to_string(it->second.getQuantity()) + " units");
            
            // Check for low stock alert
            if (it->second.getQuantity() <= lowStockThreshold) {
                Logger::getInstance().log(Logger::Level::WARNING, "Low Stock Alert: " + it->second.getName() + " -> Only " + std::to_string(it->second.getQuantity()) + " items remaining.");
            }
            return true;
        } else {
            Logger::getInstance().log(Logger::Level::ERR, "Insufficient stock for " + it->second.getName() + ". Requested: " + std::to_string(quantity) + ", Available: " + std::to_string(it->second.getQuantity()));
            return false;
        }
    }
    Logger::getInstance().log(Logger::Level::ERR, "Product ID " + id + " not found for sale.");
    return false;
}

bool InventoryManager::getProduct(const std::string& id, Product& outProduct) const {
    std::lock_guard<std::mutex> lock(invMutex);
    auto it = inventory.find(id);
    if (it != inventory.end()) {
        outProduct = it->second;
        return true;
    }
    return false;
}

std::vector<Product> InventoryManager::getAllProducts() const {
    std::lock_guard<std::mutex> lock(invMutex);
    std::vector<Product> list;
    for (const auto& pair : inventory) {
        list.push_back(pair.second);
    }
    return list;
}

std::vector<Product> InventoryManager::getLowStockProducts() const {
    std::lock_guard<std::mutex> lock(invMutex);
    std::vector<Product> list;
    for (const auto& pair : inventory) {
        if (pair.second.getQuantity() <= lowStockThreshold) {
            list.push_back(pair.second);
        }
    }
    return list;
}

void InventoryManager::setLowStockThreshold(int threshold) {
    std::lock_guard<std::mutex> lock(invMutex);
    lowStockThreshold = threshold;
}

int InventoryManager::getLowStockThreshold() const {
    std::lock_guard<std::mutex> lock(invMutex);
    return lowStockThreshold;
}
