#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <iostream>

class Logger {
public:
    enum class Level {
        INFO,
        SUCCESS,
        WARNING,
        ERR // using ERR because ERROR might conflict with windows macros
    };

    // Singleton pattern
    static Logger& getInstance();

    // Log a message
    void log(Level level, const std::string& message);

private:
    Logger();
    ~Logger();
    
    // Prevent copying
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::string levelToString(Level level);

    std::mutex logMutex;
    std::ofstream logFile;
};

#endif // LOGGER_H
