# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement_core)

find_package(SDL2 CONFIG REQUIRED)

# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement_core/window.h" "src/window.cpp" "include/settlement_core/Application.h" "src/Application.cpp" "include/settlement_core/types.h" "include/settlement_core/logger.h" "include/settlement_core/Array.h" "include/settlement_core/Math/constants.h" "include/settlement_core/math/Vec.hpp" "src/AssetLoading/shader_loader.c" "include/settlement_core/configs.h")


#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)


# Import libraries
target_link_libraries(${PROJECT_NAME} PUBLIC ${SDL2_LIBRARIES})


