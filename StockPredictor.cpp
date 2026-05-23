#include "StockPredictor.h"
#include "Utils.h"
#include <iostream>

StockPredictor::StockPredictor(const InventoryManager& invMgr) : inventoryManager(invMgr) {}

void StockPredictor::generateRestockSuggestions() const {
    Utils::printHeader("SMART RESTOCK SUGGESTIONS");

    auto products = inventoryManager.getAllProducts();
    int suggestionsCount = 0;

    for (const auto& p : products) {
        // A simple algorithm for suggestion:
        // If sales are high compared to current stock, or stock is below threshold
        int threshold = inventoryManager.getLowStockThreshold();
        
        bool lowStock = p.getQuantity() <= threshold;
        bool highDemand = p.getSalesCount() > p.getQuantity() * 2 && p.getQuantity() > 0;
        
        if (lowStock || highDemand) {
            std::cout << "[RESTOCK SUGGESTION]\n";
            std::cout << "Product: " << p.getName() << "\n";
            std::cout << "Current Stock: " << p.getQuantity() << "\n";
            std::cout << "Sales Count: " << p.getSalesCount() << "\n";
            
            int suggestedRestock = p.getSalesCount() > 0 ? (p.getSalesCount() * 1.5) : 20; // Suggest 1.5x of sales
            if (suggestedRestock < threshold * 2) {
                suggestedRestock = threshold * 2;
            }
            std::cout << "Suggested Restock Quantity: " << suggestedRestock << "\n\n";
            suggestionsCount++;
        }
    }

    if (suggestionsCount == 0) {
        std::cout << "Inventory levels are optimal. No restock suggestions at this time.\n";
    } else {
        std::cout << "Total Pending Restock Suggestions: " << suggestionsCount << "\n";
    }

    Utils::printDivider();
}
