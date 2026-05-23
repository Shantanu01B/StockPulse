#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    logFile.open("system_logs.txt", std::ios::app);
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

std::string Logger::levelToString(Level level) {
    switch (level) {
        case Level::INFO: return "[INFO]";
        case Level::SUCCESS: return "[SUCCESS]";
        case Level::WARNING: return "[WARNING]";
        case Level::ERR: return "[ERROR]";
        default: return "[UNKNOWN]";
    }
}

void Logger::log(Level level, const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);

    // Get current time
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream timeStream;
    timeStream << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");

    std::string prefix = levelToString(level);
    std::string timeStr = " [" + timeStream.str() + "] ";
    std::string fullMessage = prefix + timeStr + message;

    // Output to console with ANSI colors for premium look
    std::string colorCode = "\033[0m"; // Reset default
    switch (level) {
        case Level::INFO:
            colorCode = "\033[36m";    // Cyan
            break;
        case Level::SUCCESS:
            colorCode = "\033[1;32m";  // Bold Green
            break;
        case Level::WARNING:
            colorCode = "\033[1;33m";  // Bold Yellow
            break;
        case Level::ERR:
            colorCode = "\033[1;31m";  // Bold Red
            break;
    }
    
    std::cout << colorCode << prefix << "\033[0m" << timeStr << colorCode << message << "\033[0m" << std::endl;

    // Output to file (clean plain text without ANSI escapes)
    if (logFile.is_open()) {
        logFile << fullMessage << std::endl;
    }
}
