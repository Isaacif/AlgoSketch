cmake_minimum_required(VERSION 3.21)
project(algosketch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Dependencies
find_package(raylib CONFIG REQUIRED)

# Collect sources
set(SOURCES
    src/window.cpp
    src/drawing.cpp
    src/sortingsc.cpp
    src/algorithms.cpp
    src/logger.cpp
    src/main.cpp
)

set(HEADERS
    include/algosketch/window.hpp
    include/algosketch/drawing.hpp
    include/algosketch/sortingsc.hpp
    include/algosketch/algorithms.hpp
    include/utils/logger.hpp
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME}
    PRIVATE src
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link raylib
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Windows console subsystem
if (MSVC)
  target_link_options(${PROJECT_NAME} PRIVATE /SUBSYSTEM:CONSOLE)
endif()

