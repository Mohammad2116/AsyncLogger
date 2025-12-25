#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <fstream>

enum class LogLevel
{
    Info,
    Warning,
    Error
};

class AsyncLogger
{
public:
    explicit AsyncLogger(const std::string& fileName);
    ~AsyncLogger();

    AsyncLogger(const AsyncLogger&) = delete;
    AsyncLogger& operator=(const AsyncLogger&) = delete;

    void log(LogLevel level, const std::string& message);

private:
    void workerLoop();
    std::string levelToString(LogLevel level) const;

    std::ofstream file_;
    std::queue<std::string> queue_;

    std::mutex mutex_;
    std::condition_variable cv_;

    bool running_;
    std::thread worker_;
};
