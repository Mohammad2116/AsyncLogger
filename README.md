# AsyncLogger

A modern, thread-safe, asynchronous logging library written in C++17.

## ✨ Features
- Thread-safe logging
- Asynchronous file output
- RAII-based design
- Clean API (library-oriented)
- CMake build system
- Cross-platform (Windows / Linux)

---

## 📦 Project Structure

AsyncLogger/
├── include/AsyncLogger/AsyncLogger.h
├── src/AsyncLogger.cpp
├── examples/main.cpp
├── CMakeLists.txt
└── README.md


---

## 🛠 Build Instructions

### Requirements
- CMake 3.16+
- C++17 compatible compiler

### Build

```bash
mkdir build
cd build
cmake ..
cmake --build .

Usage Example 
#include <AsyncLogger/AsyncLogger.h>

int main()
{
    AsyncLogger logger("app.log");

    logger.log(LogLevel::Info, "Application started");
    logger.log(LogLevel::Warning, "Low memory detected");
    logger.log(LogLevel::Error, "Unexpected error");

    return 0;
}

Design Notes

Logging is asynchronous to avoid blocking producer threads

A dedicated worker thread handles file I/O

Internal synchronization is managed using std::mutex and std::condition_variable

Copy operations are disabled to ensure resource safety

License

MIT License