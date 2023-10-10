# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement_resources)

# Add source to this project's executable.
add_library (settlement_resources STATIC "include/settlement_resources/Package.h" "src/Package.cpp" "include/settlement_resources/PackageLoader.h" "include/settlement_resources/Resource.h")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/settlement_resources)

target_include_directories(settlement_resources PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(settlement_resources PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)

