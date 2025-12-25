// AsyncLogger.cpp : Defines the entry point for the application.
//

#include "../include/AsyncLogger/AsyncLogger.h"

AsyncLogger::AsyncLogger(const std::string& fileName)
    : running_(true)
{
    file_.open(fileName, std::ios::app);

    worker_ = std::thread(&AsyncLogger::workerLoop, this);
}

void AsyncLogger::workerLoop()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(mutex_);

        cv_.wait(lock, [this] {
            return !queue_.empty() || !running_;
            });

        if (!running_ && queue_.empty())
            break;

        std::string msg = queue_.front();
        queue_.pop();

        lock.unlock();

        file_ << msg << std::endl;
    }
}


void AsyncLogger::log(LogLevel level, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (!running_)
        return;

    queue_.push(levelToString(level) + " " + message);
    cv_.notify_one();
}

AsyncLogger::~AsyncLogger()
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        running_ = false;
    }

    cv_.notify_one();

    if (worker_.joinable())
        worker_.join();
}

std::string AsyncLogger::levelToString(LogLevel level) const
{
    switch (level)
    {
    case LogLevel::Info:    return "[INFO]";
    case LogLevel::Warning: return "[WARN]";
    case LogLevel::Error:   return "[ERROR]";
    }
    return "[UNKNOWN]";
}
