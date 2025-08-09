cmake_minimum_required(VERSION 3.15)
project(Snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_library(EASYX_LIB 
    NAMES easyx libeasyx
    PATHS ${CMAKE_SOURCE_DIR}/third_party/EasyX/lib
    REQUIRED
)

add_executable(${PROJECT_NAME}
    src/common.cpp
    src/Food.cpp
    src/Snake.cpp
    src/SnakeBody.cpp
    src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party/EasyX/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${EASYX_LIB}
    kernel32
    user32
    gdi32
    winmm
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /EHsc)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/ENTRY:mainCRTStartup"
    )
endif()
