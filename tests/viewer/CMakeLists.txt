# CMakeList.txt : CMake project for fishytown, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (viewer)

# Add source to this project's executable.
add_executable (viewer WIN32 "src/main.cpp")

set_target_properties(viewer PROPERTIES OUTPUT_NAME "viewer")

target_link_libraries(viewer PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)

target_link_libraries(viewer PRIVATE settlement)
target_link_libraries(viewer PRIVATE settlement_core)




# TODO: Add tests and install targets if needed.
