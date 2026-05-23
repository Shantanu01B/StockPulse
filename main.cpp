#include "InventoryManager.h"
#include "SalesManager.h"
#include "AnalyticsEngine.h"
#include "StockPredictor.h"
#include "Logger.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <chrono>
#include <random>

// Global managers
InventoryManager inventoryManager;
SalesManager salesManager(inventoryManager);
AnalyticsEngine analyticsEngine(inventoryManager);
StockPredictor stockPredictor(inventoryManager);

void addProductMenu() {
    Utils::printHeader("ADD PRODUCT");
    std::string id, name, category;
    double price;
    int quantity;

    std::cout << "Enter Product ID: ";
    std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter Product Name: ";
    std::getline(std::cin, name);
    std::cout << "Enter Category: ";
    std::getline(std::cin, category);
    std::cout << "Enter Price: ";
    std::cin >> price;
    std::cout << "Enter Initial Quantity: ";
    std::cin >> quantity;

    Product p(id, name, category, price, quantity);
    inventoryManager.addProduct(p);
    Utils::waitForEnter();
}

void sellProductMenu() {
    Utils::printHeader("SELL PRODUCT");
    std::string id;
    int quantity;

    std::cout << "Enter Product ID to sell: ";
    std::cin >> id;
    std::cout << "Enter Quantity to sell: ";
    std::cin >> quantity;

    salesManager.processSale(id, quantity);
    Utils::waitForEnter();
}

void updateStockMenu() {
    Utils::printHeader("UPDATE STOCK");
    std::string id;
    int quantity;

    std::cout << "Enter Product ID to update: ";
    std::cin >> id;
    std::cout << "Enter Quantity to add: ";
    std::cin >> quantity;

    inventoryManager.updateStock(id, quantity);
    Utils::waitForEnter();
}

void viewInventoryMenu() {
    Utils::printHeader("CURRENT INVENTORY");
    auto products = inventoryManager.getAllProducts();
    
    if (products.empty()) {
        std::cout << "Inventory is empty.\n";
    } else {
        // Table Header
        std::cout << std::left 
                  << std::setw(10) << "ID" 
                  << std::setw(20) << "Name" 
                  << std::setw(15) << "Category" 
                  << std::setw(10) << "Price" 
                  << std::setw(10) << "Stock" 
                  << std::setw(10) << "Sales" << "\n";
        Utils::printDivider();

        for (const auto& p : products) {
            std::cout << std::left 
                      << std::setw(10) << p.getId() 
                      << std::setw(20) << p.getName() 
                      << std::setw(15) << p.getCategory() 
                      << std::setw(10) << p.getPrice() 
                      << std::setw(10) << p.getQuantity() 
                      << std::setw(10) << p.getSalesCount() << "\n";
        }
    }
    Utils::printDivider();
    Utils::waitForEnter();
}

void showAnalyticsMenu() {
    analyticsEngine.displayDashboard();
    Utils::waitForEnter();
}

void showRestockMenu() {
    stockPredictor.generateRestockSuggestions();
    Utils::waitForEnter();
}

// ---------------------------------------------------------
// Thread Simulation Feature
// ---------------------------------------------------------
void simulateConcurrentTransactions() {
    Utils::printHeader("CONCURRENT TRANSACTIONS SIMULATION");
    std::cout << "Starting simulation with multiple threads...\n";

    // Ensure we have some base products to manipulate
    inventoryManager.addProduct(Product("SIM1", "Sim_Milk", "Dairy", 2.50, 100));
    inventoryManager.addProduct(Product("SIM2", "Sim_Bread", "Bakery", 1.50, 100));

    auto saleWorker = [](std::string id, int count) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(50, 200);

        for (int i = 0; i < count; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(dist(gen)));
            salesManager.processSale(id, 1);
        }
    };

    auto restockWorker = [](std::string id, int count) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(100, 300);

        for (int i = 0; i < count; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(dist(gen)));
            inventoryManager.updateStock(id, 5);
        }
    };

    std::vector<std::thread> threads;
    
    // Thread 1: Sells SIM1
    threads.emplace_back(saleWorker, "SIM1", 20);
    // Thread 2: Sells SIM2
    threads.emplace_back(saleWorker, "SIM2", 20);
    // Thread 3: Restocks SIM1
    threads.emplace_back(restockWorker, "SIM1", 5);
    // Thread 4: Restocks SIM2
    threads.emplace_back(restockWorker, "SIM2", 5);

    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }

    std::cout << "\nSimulation Complete! Check logs above for threaded operations.\n";
    Utils::waitForEnter();
}

int main() {
    int choice = 0;
    while (choice != 8) {
        Utils::clearScreen();
        std::cout << "================================================\n";
        std::cout << "           STOCKPULSE INVENTORY SYSTEM          \n";
        std::cout << "================================================\n\n";
        std::cout << "1. Add Product\n";
        std::cout << "2. Sell Product\n";
        std::cout << "3. Update Stock\n";
        std::cout << "4. View Inventory\n";
        std::cout << "5. Analytics Dashboard\n";
        std::cout << "6. Restock Suggestions\n";
        std::cout << "7. Simulate Concurrent Transactions (Multithreading)\n";
        std::cout << "8. Exit\n";
        Utils::printDivider();
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                choice = 8; // Force exit choice
                break;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: addProductMenu(); break;
            case 2: sellProductMenu(); break;
            case 3: updateStockMenu(); break;
            case 4: viewInventoryMenu(); break;
            case 5: showAnalyticsMenu(); break;
            case 6: showRestockMenu(); break;
            case 7: simulateConcurrentTransactions(); break;
            case 8: 
                Logger::getInstance().log(Logger::Level::INFO, "Shutting down system...");
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                Utils::waitForEnter();
                break;
        }
    }

    // inventoryManager destructor will save data.
    return 0;
}
