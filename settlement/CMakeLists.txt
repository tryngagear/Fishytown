# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

# Add source to this project's executable.
add_library (settlement STATIC "src/Application.cpp" "include/settlement/core/Application.h" "include/settlement/core/Window.h" "include/settlement/common.h" "src/Window.cpp" "include/settlement/logging.h" "include/settlement/task/ITask.h" "include/settlement/task/RenderTask.h" "src/RenderTask.cpp"  "include/settlement/defines.h"   "include/settlement/core/Timer.h" "src/Timer.cpp" "include/settlement/task/GameplayTask.h" "src/GameplayTask.cpp"  "include/settlement/scene_graph/Scene.h" "src/Scene.cpp"  "include/settlement/task/ResourceTask.h" "include/settlement/task/TaskManager.h" "src/TaskManager.cpp")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/settlement)

target_include_directories(settlement PUBLIC ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(settlement PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)
target_link_libraries(settlement PRIVATE bgfx::bx bgfx::bimg bgfx::bgfx)
target_link_libraries(settlement PRIVATE spdlog::spdlog)
target_link_libraries(settlement PRIVATE imgui::imgui)
target_link_libraries(settlement PRIVATE flecs::flecs_static)
