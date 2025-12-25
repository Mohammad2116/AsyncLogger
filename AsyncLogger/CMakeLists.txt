# CMakeList.txt : CMake project for AsyncLogger, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (AsyncLogger "AsyncLogger.cpp" "AsyncLogger.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET AsyncLogger PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
