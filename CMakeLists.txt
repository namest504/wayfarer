cmake_minimum_required(VERSION 3.16)
project(wayfarer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Pull raylib at configure time — no engine install, fully reproducible (works in CI too).
include(FetchContent)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW ON
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)   # build X11 backend only (deps installed)
set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(wayfarer ${SOURCES})
target_link_libraries(wayfarer PRIVATE raylib)

# raylib needs these system libs on Linux desktop (provided via apt).
if(UNIX AND NOT APPLE)
  target_link_libraries(wayfarer PRIVATE m pthread dl)
endif()
