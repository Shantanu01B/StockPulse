#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "Product.h"
#include "DatabaseManager.h"
#include <map>
#include <string>
#include <vector>
#include <mutex>

class InventoryManager {
private:
    std::map<std::string, Product> inventory;
    DatabaseManager dbManager;
    mutable std::mutex invMutex; // mutable allows locking in const methods
    int lowStockThreshold;

public:
    InventoryManager(int threshold = 10);
    ~InventoryManager();

    // CRUD
    bool addProduct(const Product& product);
    bool removeProduct(const std::string& id);
    bool updateStock(const std::string& id, int additionalQuantity);
    
    // Actions that modify product
    bool processSale(const std::string& id, int quantity);

    // Queries
    bool getProduct(const std::string& id, Product& outProduct) const;
    std::vector<Product> getAllProducts() const;
    std::vector<Product> getLowStockProducts() const;
    
    // For saving data gracefully
    void saveData();
    
    // configuration
    void setLowStockThreshold(int threshold);
    int getLowStockThreshold() const;
};

#endif // INVENTORY_MANAGER_H
