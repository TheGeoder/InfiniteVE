cmake_minimum_required(VERSION 3.20)

project(VideoEditor
    VERSION 1.0.0
    DESCRIPTION "Cross-platform Video Editor"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    src/EffectPanel.cpp
)

add_executable(VideoEditor ${SOURCES})

target_include_directories(VideoEditor PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

target_link_libraries(VideoEditor PRIVATE
    SDL2::SDL2
    SDL2_ttf::SDL2_ttf
)

target_compile_definitions(VideoEditor PRIVATE
    USE_SDL_TTF
)

if(WIN32)
    set_target_properties(VideoEditor PROPERTIES
        OUTPUT_NAME "VideoEditor"
        SUFFIX ".exe"
    )
endif()

if(APPLE)
    set_target_properties(VideoEditor PROPERTIES
        OUTPUT_NAME "VideoEditor"
    )
endif()

if(UNIX AND NOT APPLE AND NOT ANDROID)
    set_target_properties(VideoEditor PROPERTIES
        OUTPUT_NAME "VideoEditor"
        SUFFIX ".out"
    )
endif()

if(ANDROID)
    set_target_properties(VideoEditor PROPERTIES
        OUTPUT_NAME "VideoEditor"
    )
endif()

set_target_properties(VideoEditor PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output"
)
