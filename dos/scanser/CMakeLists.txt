cmake_minimum_required(VERSION 4.0)

project(scanser LANGUAGES CXX)

add_executable(scanser scanser.cpp)
target_link_libraries( scanser PUBLIC OneCore )

if (MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4)
endif()
