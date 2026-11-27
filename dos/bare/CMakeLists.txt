cmake_minimum_required(VERSION 4.0)

project(test1 LANGUAGES C)

add_executable(test1 main.c)
if (MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4)
endif()
