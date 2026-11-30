
cmake_minimum_required(VERSION 3.20)

project(CP_Workspace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cp_workspace
    src/main.cpp
)

if(MSVC)
    target_compile_options(cp_workspace PRIVATE /W4 /permissive-)
else()
    target_compile_options(cp_workspace PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(WIN32)
    target_link_libraries(cp_workspace PRIVATE shell32 ole32)
endif()