cmake_minimum_required(VERSION 3.16)
project(SDL_Maze LANGUAGES CXX)

find_package(SDL2 CONFIG REQUIRED)

add_executable(SDL_Maze
    main.cpp
    src/GameManage.cpp
    include/GameManage.h
    src/MazeSolver.cpp
    include/MazeSolver.h
)

target_compile_features(SDL_Maze PRIVATE cxx_std_11)
target_include_directories(SDL_Maze PRIVATE include)

if(TARGET SDL2::SDL2main)
    target_link_libraries(SDL_Maze PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(SDL_Maze PRIVATE SDL2::SDL2)

foreach(bitmap IN ITEMS map.bmp man.bmp win.bmp)
    configure_file("${bitmap}" "${bitmap}" COPYONLY)
endforeach()
