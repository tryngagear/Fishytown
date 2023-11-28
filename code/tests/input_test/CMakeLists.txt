# CMakeList.txt : CMake project for game, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project (input_test)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)

# Add source to this project's executable.
add_executable (${PROJECT_NAME} WIN32 "src/main.cpp" "src/config.h" "src/input.h" "src/input.cpp")

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "input_test")

target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES})

target_link_libraries(${PROJECT_NAME} PRIVATE settlement)
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)
