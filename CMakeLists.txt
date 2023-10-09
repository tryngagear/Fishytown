# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project (fishytown)

set (CMAKE_CXX_STANDARD 17)
set (VCPKG_MANIFEST_MODE ON CACHE STRING "")
set (VCPKG_HOST_TRIPLET x64-windows CACHE STRING "")
set (VCPKG_TARGET_TRIPLET x64-windows CACHE STRING "")

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MTd")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MT")

# Setup package dependencies
set (miniz_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/miniz")
set (unofficial-libsquish_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/unofficial-libsquish")
set (tinyexr_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/tinyexr")
set (fmt_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/fmt")


set (SDL2_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/sdl2")
set (bgfx_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/bgfx")
set (spdlog_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/spdlog")
set (imgui_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/imgui")
set (flecs_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/flecs")
set (yaml-cpp_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/yaml-cpp")

# Include vcpkg packages
find_package (SDL2 CONFIG REQUIRED)
find_package (bgfx CONFIG REQUIRED)
find_package (spdlog CONFIG REQUIRED)
find_package (imgui CONFIG REQUIRED)
find_package (flecs CONFIG REQUIRED)
find_package (yaml-cpp CONFIG REQUIRED)

# Include sub-projects.
add_subdirectory ("settlement_resources")
add_subdirectory ("settlement_core")
add_subdirectory ("settlement")
add_subdirectory ("game")

# Test projects
add_subdirectory ("tests/viewer")