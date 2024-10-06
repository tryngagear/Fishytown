# CMakeList.txt : CMake project for settlement, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.26)

project (settlement_core)

find_package (CGLM REQUIRED)
find_package (SDL2 CONFIG REQUIRED)
find_package (GLEW REQUIRED)
find_package (VulkanHeaders REQUIRED)
find_package (glm CONFIG REQUIRED)
find_package (fastgltf CONFIG REQUIRED)
# Add source to this project's executable.
add_library (${PROJECT_NAME} STATIC "include/settlement_core/window.h" "src/shader_loader.cpp" "src/window.cpp" "include/settlement_core/Application.h" "src/Application.cpp" "include/settlement_core/types.h" "include/settlement_core/logger.h" "include/settlement_core/Array.h" "include/settlement_core/math/constants.h" "include/settlement_core/math/Vec.hpp" "include/settlement_core/math/geometry.h" "include/settlement_core/math/geometry_primitives.h" "include/settlement_core/math/graphics_math.h" "include/settlement_core/assetloading/shader_loader.h" "include/settlement_core/configs.h" "include/settlement_core/math/geometry_primitives.h" "include/settlement_core/math/geometry.h" "include/settlement_core/Editor.h" "include/settlement_core/filesystem/vfs.h" "src/filesystem/vfs.cpp" "include/settlement_core/filesystem/directory.h" "src/filesystem/directory.cpp" "include/settlement_core/filesystem/file.h" "src/filesystem/file.cpp" "include/settlement_core/filesystem.h")


#Add include folder to project
include_directories(${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)


# Import libraries
target_link_libraries(${PROJECT_NAME} PUBLIC ${SDL2_LIBRARIES} ${glew_LIBRARIES} ${cglm_LIBRARIES} ${fastgltf_LIBRARIES} ${glm_LIBRARIES})

# Import submodules
target_link_libraries(${PROJECT_NAME} PRIVATE physfs-static)
