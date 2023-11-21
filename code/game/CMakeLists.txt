# CMakeList.txt : CMake project for game, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project (game)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)

# Add source to this project's executable.
add_executable (${PROJECT_NAME} WIN32 "src/main.cpp" "src/config.h")

set_target_properties(game PROPERTIES OUTPUT_NAME "fishytown")

target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2 SDL2::SDL2main flecs flecs::flecs_static)

target_link_libraries(${PROJECT_NAME} PRIVATE settlement)
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)
