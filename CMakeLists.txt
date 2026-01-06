cmake_minimum_required(VERSION 3.10)
project(TextGen VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O3")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/utils.cpp
    src/generator.cpp
    src/word_checker.cpp
    src/statistics.cpp
    src/config.cpp
    src/output_writer.cpp
)

# Create executable
add_executable(textgen ${SOURCES})

# Link pthread for threading
find_package(Threads REQUIRED)
target_link_libraries(textgen Threads::Threads)

# Install target
install(TARGETS textgen DESTINATION bin)
