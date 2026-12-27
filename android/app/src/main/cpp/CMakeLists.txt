
cmake_minimum_required(VERSION 3.22.1)

project(eclipse LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML dependency paths
set(SFML_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/sfml")
set(SFML_LIB_DIR "${SFML_ROOT}/lib/${ANDROID_ABI}")

# Import precompiled SFML shared libraries
foreach(MODULE system window graphics activity)
    add_library(sfml-${MODULE} SHARED IMPORTED)

    set_target_properties(sfml-${MODULE} PROPERTIES
        IMPORTED_LOCATION
        "${SFML_LIB_DIR}/libsfml-${MODULE}.so"
    )
endforeach()

# Import SFML's Android entry-point library
add_library(sfml-main STATIC IMPORTED)

set_target_properties(sfml-main PROPERTIES
    IMPORTED_LOCATION
    "${SFML_LIB_DIR}/libsfml-main.a"
)

# Eclipse native application
add_library(eclipse SHARED
    gamedev-android.cpp
)

target_include_directories(eclipse PRIVATE
    "${SFML_ROOT}/include"
)

# Link SFML and Android system libraries
target_link_libraries(eclipse PRIVATE
    -Wl,--whole-archive
    sfml-main
    -Wl,--no-whole-archive

    sfml-graphics
    sfml-window
    sfml-system
    sfml-activity

    android
    log
    EGL
    GLESv1_CM
)
