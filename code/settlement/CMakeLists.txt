# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)

# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement/components/window_component.h" "include/settlement/Game.h" "src/Game.cpp" "include/settlement/components/debug_component.h" "include/settlement/components/rendering/rendering_component.h" "include/settlement/modules/rendering_module.h"  "include/settlement/common.h" "include/settlement/defines.h" "include/settlement/modules/window_module.h" "src/window_module.cpp"    "include/settlement/systems/windowing_system.h" "src/windowing_system.cpp" "include/settlement/World.h" "include/settlement/headers/shader.h" "include/settlement/math_common.h" "src/window_component.cpp" "include/settlement/geometry_common.h"   "src/rendering/rendering.cpp"   "src/window_component.cpp"  "include/settlement/components/rendering/material_component.h" "src/rendering/material.cpp" "include/settlement/modules/material_module.h" "include/settlement/components/rendering/mesh_component.h" "include/settlement/uniform.h" "include/settlement/components/rendering/canvas_component.h" "include/settlement/components/rendering/lighting_component.h" "include/settlement/components/camera_component.h" "include/settlement/components/physics_component.h" "include/settlement/modules/physics_module.h" "include/settlement/modules/camera_module.h" "include/settlement/systems/camera_system.h" "src/camera.cpp" "include/settlement/systems/physics_system.h" "src/physics.cpp" "include/settlement/TestScene.h" "include/settlement/systems/rendering/model_system.h" "include/settlement/modules/model_module.h" "src/rendering/model.cpp" "src/rendering/shader.cpp" "include/settlement/headers/phases.h" "src/phases.cpp" "include/settlement/headers/camera.h" "include/settlement/headers/rendering.h" "include/settlement/headers/material.h")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)

include(CMakePrintHelpers)
cmake_print_variables(flecs_LIBRARIES)

# Import libraries
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES})

# Import submodules
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

