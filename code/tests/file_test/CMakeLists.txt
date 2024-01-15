# CMakeList.txt : CMake project for game, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project (file_test)

find_package (SDL2 CONFIG REQUIRED)

# Set preprocessorS
add_definitions(-DASSET_DIR="${PROJECT_SOURCE_DIR}/assets")

# Add source to this project's executable.
add_executable (${PROJECT_NAME} WIN32 "src/main.cpp" "src/config.h")

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "file_test")

target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES})

target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

target_link_libraries(${PROJECT_NAME} PRIVATE settlement)
