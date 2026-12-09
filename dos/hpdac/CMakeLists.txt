cmake_minimum_required(VERSION 4.0)

project(hpdac LANGUAGES CXX)

add_subdirectory( serial )

add_executable(hpdac hpdac.cpp)
target_link_libraries( hpdac PUBLIC ser )

if (MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4)
endif()
