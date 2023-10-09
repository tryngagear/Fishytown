# CMakeList.txt : CMake project for fishytown, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (game)

# Add source to this project's executable.
add_executable (game WIN32 "src/main.cpp")

set_target_properties(game PROPERTIES OUTPUT_NAME "fishytown")

target_link_libraries(game PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)

target_link_libraries(game PRIVATE settlement)
target_link_libraries(game PRIVATE settlement_core)



# TODO: Add tests and install targets if needed.
