# CMakeList.txt : CMake project for AsyncLogger, include source and define
# project specific logic here.
#

cmake_minimum_required(VERSION 3.16)

project(AsyncLogger
    VERSION 1.0
    DESCRIPTION "Thread-safe asynchronous C++ logger"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(AsyncLogger
    src/AsyncLogger.cpp
)

target_include_directories(AsyncLogger
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

add_executable(AsyncLoggerExample
    examples/main.cpp
)

target_link_libraries(AsyncLoggerExample
    PRIVATE AsyncLogger
)
