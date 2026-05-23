#include "AnalyticsEngine.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

AnalyticsEngine::AnalyticsEngine(const InventoryManager& invMgr) : inventoryManager(invMgr) {}

int AnalyticsEngine::getTotalProductsCount() const {
    return inventoryManager.getAllProducts().size();
}

int AnalyticsEngine::getTotalSalesCount() const {
    int total = 0;
    auto products = inventoryManager.getAllProducts();
    for (const auto& p : products) {
        total += p.getSalesCount();
    }
    return total;
}

int AnalyticsEngine::getLowStockCount() const {
    return inventoryManager.getLowStockProducts().size();
}

double AnalyticsEngine::getTotalInventoryValue() const {
    double total = 0.0;
    auto products = inventoryManager.getAllProducts();
    for (const auto& p : products) {
        total += (p.getPrice() * p.getQuantity());
    }
    return total;
}

std::pair<Product, int> AnalyticsEngine::getTopSellingProduct() const {
    auto products = inventoryManager.getAllProducts();
    if (products.empty()) return {Product(), 0};

    Product topProduct = products[0];
    int maxSales = topProduct.getSalesCount();

    for (const auto& p : products) {
        if (p.getSalesCount() > maxSales) {
            maxSales = p.getSalesCount();
            topProduct = p;
        }
    }

    return {topProduct, maxSales};
}

void AnalyticsEngine::displayDashboard() const {
    Utils::printHeader("SALES ANALYTICS DASHBOARD");

    int totalProducts = getTotalProductsCount();
    int totalSales = getTotalSalesCount();
    int lowStock = getLowStockCount();
    double invValue = getTotalInventoryValue();
    auto topProduct = getTopSellingProduct();

    std::cout << "Total Products: " << totalProducts << "\n";
    std::cout << "Total Sales: " << totalSales << "\n";
    std::cout << "Low Stock Products: " << lowStock << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Inventory Value: $" << invValue << "\n";
    
    Utils::printDivider();

    if (topProduct.second > 0) {
        std::cout << "Top Selling Product:\n";
        std::cout << topProduct.first.getName() << " -> " << topProduct.second << " sales\n";
    } else {
        std::cout << "Top Selling Product: N/A\n";
    }
    
    Utils::printDivider();
}
