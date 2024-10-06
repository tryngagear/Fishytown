# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement)

find_package (SDL2 CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)
find_package (bgfx CONFIG REQUIRED)
find_package (cglm CONFIG REQUIRED)
find_package (VulkanHeaders CONFIG REQUIRED)
find_package (VulkanLoader CONFIG REQUIRED)
find_package (spirv-cross CONFIG REQUIRED)
find_package (spirv-tools CONFIG REQUIRED)
find_package (glslang CONFIG REQUIRED)
find_package (tinyobjloader CONFIG REQUIRED)
find_package (fastgltf CONFIG REQUIRED)
#find_package (VulkanMemoryAllocator CONFIG REQUIRED)
# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement/ecs/window.h" "include/settlement/Game.h" "src/Game.cpp" "include/settlement/components/debug_component.h" "include/settlement/modules/render_module.h" "src/modules/render_module.cpp" "include/settlement/common.h" "include/settlement/defines.h" "include/settlement/modules/window_module.h" "src/modules/window_module.cpp" "src/window_system.cpp" "include/settlement/World.h" "include/settlement/math_common.h" "include/settlement/geometry_common.h" "include/settlement/event.h" "include/settlement/ecs/input.h" "src/input_system.cpp" "include/settlement/ecs/render.h" "include/settlement/ecs/3D.h" "src/render_system.cpp" "src/window.cpp" "src/render.cpp" "include/settlement/rendering/settlement_bgfx.h" "include/settlement/ecs/render.h" "include/settlement/headers/_render.h" "include/settlement/ecs/phases.h" "src/phases.cpp"  "src/modules/physics_module.cpp" "include/settlement/headers/_window.h" "include/settlement/headers/_shader.h" "include/settlement/rendering/settlement_ogl.h" "src/modules/material_module.cpp" "src/material_system.cpp" "src/material.cpp" "src/shader.cpp"  "src/rendering/settlement_bgfx.cpp" "src/rendering/settlement_ogl.cpp" "src/modules/mesh_module.cpp" "src/mesh.cpp" "include/settlement/ecs/camera.h" "include/settlement/modules/camera_module.h" "src/camera.cpp" "src/modules/camera_module.cpp" "src/camera_system.cpp" "include/settlement/ecs/mesh.h" "include/settlement/rendering/Vulkan/settlement_vk.h" "src/rendering/settlement_vk.cpp" "include/settlement/RenderTest.h" "src/RenderTest.cpp" "include/settlement/rendering/Vulkan/settlement_vk_render_pipeline.h" "src/rendering/settlement_vk_pipeline.cpp" "include/settlement/rendering/Vulkan/settlement_vk_shader_compiler.h" "src/rendering/settlement_vk_shader.cpp" "include/settlement/scene.h" "src/scene.cpp" "include/settlement/headers/_vertex.h" "include/settlement/rendering/Vulkan/settlement_vk_types.h" "include/settlement/rendering/Vulkan/settlement_vk_mesh.h" "include/settlement/files/mesh_loader.h" "src/mesh_loader.cpp")

#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)

# Import libraries
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} ${flecs_LIBRARIES} ${bgfx_LIBRARIES} ${cglm_LIBRARIES} ${VulkanHeaders_LIBRARIES} ${VulkanLoader_LIBRARIES} ${glslang_LIBRARIES} ${tinyobjloader_LIBRARIES})


# Import submodules
target_link_libraries(${PROJECT_NAME} PRIVATE settlement_core)

target_link_libraries(${PROJECT_NAME} PRIVATE VulkanMemoryAllocator)

