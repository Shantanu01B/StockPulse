cmake_minimum_required(VERSION 3.10)
project(StockPulse)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add multithreading support
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# Add all source files
file(GLOB SOURCES "*.cpp")

# Add database client library headers and link directories
include_directories(C:/msys64/mingw64/include/mysql)
link_directories(C:/msys64/mingw64/lib)

add_executable(StockPulse ${SOURCES})
target_link_libraries(StockPulse Threads::Threads mariadb)
