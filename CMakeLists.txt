cmake_minimum_required(VERSION 3.10)

project(weektracer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)
find_package(SDL2 CONFIG REQUIRED)

add_executable(weektracer src/main.cpp)

if(OpenMP_CXX_FOUND)
    target_link_libraries(
        weektracer
        PRIVATE
        OpenMP::OpenMP_CXX
    )
endif()

target_link_libraries(
    weektracer
    PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
)