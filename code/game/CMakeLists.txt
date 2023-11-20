# CMakeList.txt : CMake project for game, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project (game)

find_package(SDL2 REQUIRED)

# Add source to this project's executable.
add_executable (${PROJECT_NAME} "src/main.cpp")

set_target_properties(game PROPERTIES OUTPUT_NAME "fishytown")

target_link_libraries(${PROJECT_NAME} PUBLIC SDL2::SDL2 SDL2::SDL2main)

target_link_libraries(${PROJECT_NAME} PRIVATE settlement)
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)
