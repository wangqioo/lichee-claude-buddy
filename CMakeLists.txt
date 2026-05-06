# Top-level CMakeLists.txt for lichee-claude-buddy
cmake_minimum_required(VERSION 3.16)

# Include ESP-IDF build system
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Set project name (must be after project.cmake include
# but we can use the standard ESP-IDF way)
set(PROJECT_NAME "lichee-claude-buddy")

# Dependencies via idf_component.yml are in main/
project(lichee-claude-buddy)
