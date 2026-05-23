#ifndef SALES_MANAGER_H
#define SALES_MANAGER_H

#include "InventoryManager.h"
#include <string>

class SalesManager {
private:
    InventoryManager& inventoryManager;

public:
    SalesManager(InventoryManager& invMgr);

    // Process a single sale transaction
    bool processSale(const std::string& productId, int quantity);
};

#endif // SALES_MANAGER_H
