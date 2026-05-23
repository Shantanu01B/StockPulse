#ifndef STOCK_PREDICTOR_H
#define STOCK_PREDICTOR_H

#include "InventoryManager.h"

class StockPredictor {
private:
    const InventoryManager& inventoryManager;

public:
    StockPredictor(const InventoryManager& invMgr);

    void generateRestockSuggestions() const;
};

#endif // STOCK_PREDICTOR_H
