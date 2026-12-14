cmake_minimum_required(VERSION 3.20)
project(key2xinput C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 17)

add_library(ViGEmClient STATIC
    external/ViGEmClient/src/ViGEmClient.cpp
)
target_include_directories(ViGEmClient PUBLIC
    external/ViGEmClient/include
)
target_link_libraries(ViGEmClient PUBLIC
    setupapi
    winmm
)

add_executable(key2xinput
    src/main.c
    src/vigem_out.c
)

target_link_libraries(key2xinput PRIVATE
    ViGEmClient
    user32
)

if(MINGW)
    target_link_options(key2xinput PRIVATE -static-libgcc -static-libstdc++ -static)
endif()
