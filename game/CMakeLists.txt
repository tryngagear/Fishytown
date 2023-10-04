# CMakeList.txt : CMake project for fishytown, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (game)

# Add source to this project's executable.
add_executable (game "src/main.cpp")

target_link_libraries(game PRIVATE settlement)

# TODO: Add tests and install targets if needed.
