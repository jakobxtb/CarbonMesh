cmake_minimum_required(VERSION 3.20)
project(CarbonMesh VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

# macOS: prefer Homebrew sqlite3 if present
if(APPLE AND EXISTS /opt/homebrew/opt/sqlite)
  list(APPEND CMAKE_PREFIX_PATH /opt/homebrew/opt/sqlite)
endif()

find_package(SQLite3 QUIET)
find_package(Threads REQUIRED)

add_library(carbonmesh_core
  core/src/metrics.cpp
  core/src/rolling_window.cpp
  core/src/anomaly.cpp
  core/src/events.cpp
  core/src/collector.cpp
  core/src/storage.cpp
  core/src/json_util.cpp
  core/src/api_server.cpp
  core/src/config.cpp
)
target_include_directories(carbonmesh_core PUBLIC core/include)
target_link_libraries(carbonmesh_core PUBLIC Threads::Threads)
if(SQLite3_FOUND)
  target_compile_definitions(carbonmesh_core PUBLIC CM_HAVE_SQLITE=1)
  target_link_libraries(carbonmesh_core PUBLIC SQLite::SQLite3)
else()
  message(STATUS "SQLite3 not found - storage falls back to in-memory (history disabled)")
endif()

add_executable(carbonmesh core/src/main.cpp)
target_link_libraries(carbonmesh PRIVATE carbonmesh_core)

add_executable(carbonmesh_tests tests/test_main.cpp)
target_link_libraries(carbonmesh_tests PRIVATE carbonmesh_core)

enable_testing()
add_test(NAME unit COMMAND carbonmesh_tests)
