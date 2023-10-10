# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

# Add source to this project's executable.
add_library (settlement STATIC "include/settlement/RenderSubsystem.h" "src/RenderSubsystem.cpp"   "include/settlement/defaults.h")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include)

target_include_directories(settlement PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(settlement PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)
target_link_libraries(settlement PRIVATE bgfx::bx bgfx::bimg bgfx::bgfx)
target_link_libraries(settlement PRIVATE spdlog::spdlog)
target_link_libraries(settlement PRIVATE imgui::imgui)
target_link_libraries(settlement PRIVATE flecs::flecs_static)

target_link_libraries(settlement PRIVATE settlement_core)
