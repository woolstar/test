cmake_minimum_required( VERSION 4.0 )

add_library( ser
             serialib.cpp
           )

target_sources( ser
    PUBLIC
        FILE_SET HEADERS
        FILES serialib.h
)

target_include_directories( ser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} )
