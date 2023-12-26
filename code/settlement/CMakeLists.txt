# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)
find_package (bgfx CONFIG REQUIRED)

# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement/ecs/window.h" "include/settlement/Game.h" "src/Game.cpp" "include/settlement/components/debug_component.h" "include/settlement/components/rendering_component.h" "include/settlement/modules/render_module.h" "src/render_module.cpp" "include/settlement/common.h" "include/settlement/defines.h" "include/settlement/modules/window_module.h" "src/window_module.cpp"  "include/settlement/components/camera_component.h" "src/window_system.cpp" "include/settlement/World.h" "include/settlement/components/shader_component.h" "include/settlement/math_common.h" "include/settlement/geometry_common.h" "include/settlement/ShaderCompile.h" "src/ShaderCompile.cpp" "include/settlement/modules/shader_module.h" "src/shader_module.cpp" "include/settlement/event.h" "include/settlement/ecs/input.h" "src/input_system.cpp" "include/settlement/ecs/render.h" "include/settlement/ecs/3D.h" "src/render_system.cpp" "src/window.cpp" "src/render.cpp")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)

# Import libraries
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES} ${bgfx_LIBRARIES})

# Import submodules
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

