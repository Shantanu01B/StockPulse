#ifndef ANALYTICS_ENGINE_H
#define ANALYTICS_ENGINE_H

#include "InventoryManager.h"

class AnalyticsEngine {
private:
    const InventoryManager& inventoryManager;

public:
    AnalyticsEngine(const InventoryManager& invMgr);

    int getTotalProductsCount() const;
    int getTotalSalesCount() const;
    int getLowStockCount() const;
    double getTotalInventoryValue() const;
    
    // Returns the ID and Sales count of top product
    std::pair<Product, int> getTopSellingProduct() const;

    void displayDashboard() const;
};

#endif // ANALYTICS_ENGINE_H
