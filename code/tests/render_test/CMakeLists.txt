# CMakeList.txt : CMake project for game, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project (render_test)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)
find_package (VulkanHeaders REQUIRED)
find_package (VulkanLoader REQUIRED)
# Set preprocessorS
add_definitions(-DASSET_DIR="${PROJECT_SOURCE_DIR}/assets")

# Add source to this project's executable.
add_executable (${PROJECT_NAME} "src/main.cpp" "src/config.h")

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "render_test")

target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES} ${VulkanHeaders_LIBRARIES} ${VulkanLoader_LIBRARIES})

target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

target_link_libraries(${PROJECT_NAME} PRIVATE settlement)
