# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("fishytown")

set (CMAKE_CXX_STANDARD 17)
set (VCPKG_MANIFEST_MODE ON CACHE STRING "")
set (VCPKG_HOST_TRIPLET x64-windows CACHE STRING "")
set (VCPKG_TARGET_TRIPLET x64-windows CACHE STRING "")

set (SDL2_DIR "${CMAKE_SOURCE_DIR}/vcpkg_installed/x64-windows-static/share/sdl2")

# Include vcpkg packages
find_package (SDL2 CONFIG REQUIRED)

# Include sub-projects.
add_subdirectory ("settlement")
add_subdirectory ("game")
