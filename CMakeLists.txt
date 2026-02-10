cmake_minimum_required(VERSION 3.20)
project(pulse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PULSE_BUILD_TESTS "Build tests" ON)

add_library(pulse
  src/net/acceptor.cpp
  src/net/event_loop.cpp
  src/net/poller_kqueue.cpp
  src/net/poller_factory.cpp
)

target_include_directories(pulse PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (APPLE)
  target_compile_definitions(pulse PRIVATE PULSE_PLATFORM_MACOS=1)
endif()

add_executable(pulse_server apps/pulse_server.cpp)
target_link_libraries(pulse_server PRIVATE pulse)

if (PULSE_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
