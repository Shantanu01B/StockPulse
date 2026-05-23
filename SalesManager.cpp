#include "SalesManager.h"
#include "Logger.h"

SalesManager::SalesManager(InventoryManager& invMgr) : inventoryManager(invMgr) {}

bool SalesManager::processSale(const std::string& productId, int quantity) {
    if (quantity <= 0) {
        Logger::getInstance().log(Logger::Level::ERR, "Invalid sale quantity: " + std::to_string(quantity));
        return false;
    }

    // Delegate the actual thread-safe sale processing to InventoryManager
    return inventoryManager.processSale(productId, quantity);
}
