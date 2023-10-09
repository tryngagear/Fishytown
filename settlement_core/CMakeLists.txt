# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement_core)

# Add source to this project's executable.
add_library (settlement_core STATIC "src/Application.cpp"  "include/settlement_core/Application.h" "include/settlement_core/types.h" "include/settlement_core/logging.h" "include/settlement_core/Window.h" "src/Window.cpp" "include/settlement_core/Timer.h" "src/Timer.cpp" "include/settlement_core/ISubsystem.h" "include/settlement_core/SubsystemManager.h" "include/settlement_core/common.h" "include/settlement_core/defines.h" "src/SubsystemManager.cpp")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/settlement_core)

target_include_directories(settlement_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(settlement_core PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)
target_link_libraries(settlement_core PRIVATE spdlog::spdlog)
target_link_libraries(settlement_core PRIVATE imgui::imgui)
target_link_libraries(settlement_core PRIVATE flecs::flecs_static)
