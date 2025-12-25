#include "../include/AsyncLogger/AsyncLogger.h"

int main()
{
    AsyncLogger logger("app.log");

    logger.log(LogLevel::Info, "Application started");
    logger.log(LogLevel::Warning, "Low memory");
    logger.log(LogLevel::Error, "Something went wrong");

    return 0;
}
