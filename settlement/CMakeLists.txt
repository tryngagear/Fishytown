# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project ("settlement")

# Add source to this project's executable.
add_library (settlement STATIC "src/Application.cpp" "include/Application.h" "include/core/Window.h" "include/common.h" "src/Window.cpp" "include/logging.h")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include)

target_include_directories(settlement PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(settlement PRIVATE SDL2::SDL2 SDL2::SDL2-static)
