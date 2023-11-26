# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)

# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement/components/window_component.h" "include/settlement/Game.h" "src/Game.cpp" "include/settlement/components/debug_component.h" "include/settlement/components/rendering_component.h" "include/settlement/modules/rendering_module.h" "src/rendering_module.cpp" "include/settlement/common.h" "include/settlement/defines.h" "include/settlement/modules/window_module.h" "src/window_module.cpp"  "include/settlement/components/camera_component.h"  "include/settlement/systems/windowing_system.h" "src/windowing_system.cpp" "include/settlement/World.h" "include/settlement/components/shader_component.h" "include/settlement/math_common.h" "src/window_component.cpp" "include/settlement/geometry_common.h" "include/settlement/ShaderCompile.h" "src/ShaderCompile.cpp" "include/settlement/modules/shader_module.h" "src/shader_module.cpp" "src/window_component.cpp"  "include/settlement/event.h")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)

include(CMakePrintHelpers)
cmake_print_variables(flecs_LIBRARIES)

# Import libraries
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES})

# Import submodules
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

