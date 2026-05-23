# 📊 StockPulse – Smart Inventory Analytics & Prediction System

**StockPulse** is a modern, high-performance, console-based inventory management and stock analytics engine built in **C++17**. It integrates with a **MySQL / MariaDB database** for robust persistent data storage, features thread-safe concurrent sales simulation, dynamically predicts restock requirements, and logs activities with gorgeous color-coded console logs.

---

## 🚀 Key Features

*   **📊 Persistent MySQL/MariaDB Storage:** Real-time synchronization of products, inventory values, and sales logs to a MySQL/MariaDB database server.
*   **🛠️ Automatic Database Migrations:** The application automatically initializes the database schema (`stockpulse`) and builds the `products` table upon first startup.
*   **🟢 Premium ANSI-Colored Logs:** Dynamic, highly readable logging directly in your terminal using colorful visual categories (`[SUCCESS]`, `[INFO]`, `[WARNING]`, `[ERROR]`).
*   **⚡ Thread-Safe Inventory Management:** High-performance, concurrent access protection using `std::mutex` and `std::lock_guard` safeguarding critical paths.
*   **📈 Concurrent Simulation:** Simulates multi-threaded real-time customer checkouts and restocking actions concurrently without race conditions.
*   **🔮 Predictive Restocking Engine:** Intelligently recommends restocking targets based on velocity metric calculations, current inventory levels, and custom thresholds.
*   **💼 Executive Analytics Dashboard:** Birds-eye stats on inventory valuation, low stock triggers, top selling products, and total business sales.

---

## 🏗️ Architectural Overview & Design Patterns

The codebase adheres strictly to core **Object-Oriented Programming (OOP)** and SOLID principles:

*   **`Product`:** The core entity encapsulating stock attributes, prices, sales counts, and timestamps.
*   **`InventoryManager`:** Coordinates the collection of products. Implements thread-synchronization structures.
*   **`DatabaseManager`:** Manages connection lifecycle and translates C++ objects into robust relational SQL queries (using `INSERT ... ON DUPLICATE KEY UPDATE` upsert syntax).
*   **`SalesManager` & `AnalyticsEngine`:** Distinct business logic engines managing user purchases and generating key business analytics.
*   **`Logger`:** A globally accessible, thread-safe **Singleton** pattern that logs activities both to the console and to `system_logs.txt`.

---

## 📂 Project Structure

```text
StockPulse/
├── main.cpp                 # Main controller loop & Interactive CLI
├── Product.h/.cpp           # Product entity definition
├── InventoryManager.h/.cpp  # Thread-safe product dataset manager
├── DatabaseManager.h/.cpp   # MySQL database connector
├── SalesManager.h/.cpp      # Handles retail sale flows
├── AnalyticsEngine.h/.cpp   # Generates metrics & dashboard stats
├── StockPredictor.h/.cpp    # Restock analytics engine
├── Logger.h/.cpp            # ANSI-colored singleton logger
├── Utils.h/.cpp             # Shell CLI helpers & system clears
├── CMakeLists.txt           # Build system configuration
├── db_config.txt            # Local database config (ignored by git)
├── compile.bat              # Automation compilation script (Windows)
├── run.bat                  # Automation run & DLL path loader (Windows)
└── .gitignore               # Global git filtering protections
```

---

## 🛠️ Installation & Setup

### Prerequisites
1.  **C++17 Compiler:** GCC/MinGW-w64 (v8+ recommended) or MSVC.
2.  **CMake:** Version 3.10 or higher.
3.  **MySQL Server:** Standard local engine running on port `3306`.
4.  **MySQL Workbench** (Optional): Visual tool to inspect tables.

---

### Step-by-Step Configuration

#### 1. Setup MySQL Credentials
Open **`db_config.txt`** in the project root directory and customize it with your local MySQL credentials:
```txt
host=localhost
user=root
password=YOUR_MYSQL_PASSWORD
database=stockpulse
port=3306
```

> 🔒 **Security Notice:** `db_config.txt` is pre-configured in `.gitignore` to prevent database passwords from ever leaking onto your GitHub repository.

#### 2. Run Automation Scripts (Windows)
We provide custom automation batch scripts to build and load compilation libraries seamlessly:

*   **To Compile/Build:**
    Double-click **`compile.bat`** (or run `.\compile.bat` in your terminal). This configures CMake and builds `StockPulse.exe` safely.
*   **To Launch/Run:**
    Double-click **`run.bat`** (or run `.\run.bat` in your terminal). This temporarily loads local compiler MariaDB DLL dependencies into Windows PATH and executes the app cleanly.

---

### Manual Shell Build (Command Line)
If you prefer running build steps manually without scripts:

```powershell
# 1. Enter the build directory
mkdir build && cd build

# 2. Configure project
cmake ..

# 3. Compile executable
cmake --build .

# 4. Inject runtime compiler DLL dependency paths (Windows)
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH

# 5. Launch the application
.\StockPulse.exe
```

---

## 🎮 Interactive Menu Choices

When you run the system, you'll be greeted with the premium interactive dashboard:
```text
================================================
           STOCKPULSE INVENTORY SYSTEM          
================================================

1. Add Product
2. Sell Product
3. Update Stock
4. View Inventory
5. Analytics Dashboard
6. Restock Suggestions
7. Simulate Concurrent Transactions (Multithreading)
8. Exit
------------------------------------------------
Enter your choice:
```

### Gracious Shutdown & Saving
*   **Always exit the system by typing option `8. Exit`**.
*   This triggers a graceful shutdown sequence that calls the persistence engine, automatically writing all in-memory changes directly to your MySQL database using highly optimized relational transaction threads.

---

## 📊 Sample Visual Terminal Outputs

### 1. Colorized System Logger Output
Activities are logged clearly with distinct colors in real-time:
*   `[INFO] [18:29:47] Product Sold: Sim_Milk (1 units)`
*   `[INFO] [18:29:47] Current Stock: 104 units`
*   `[SUCCESS] [18:30:06] Inventory data saved successfully.`
*   `[WARNING] [18:30:15] Low Stock Alert: Sim_Bread -> Only 3 items remaining.`

### 2. Analytics Dashboard Dashboard (Option 5)
```text
================================================
 SALES ANALYTICS DASHBOARD
================================================

Total Products: 4
Total Sales: 62
Low Stock Products: 1
Inventory Value: $850.00
------------------------------------------------
Top Selling Product:
Sim_Milk -> 24 sales
------------------------------------------------
```

---

## 🌟 Future Roadmap
*   **ML-Powered Forecasts:** Incorporate regression models for demand predictive analysis.
*   **Modern Frontend:** Bridge backend database to a web application (React/Next.js).
*   **Secure API:** Establish a secure REST API for real-time warehouse integrations.
