cmake_minimum_required(VERSION 3.20)
project(CP_Workspace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_executable(cp_workspace
    src/main.cpp
    src/Common/WorkspacePaths.cpp
    src/Common/Utilities.cpp
    src/Common/WorkspaceInitializer.cpp
    src/Search/Indexes/IndexManager.cpp
    src/Pages/TemplateManagerPages.cpp
    src/Pages/DailyTrackerPages.cpp
    src/Pages/SearchPages.cpp
    src/Pages/MainMenu.cpp
)

target_include_directories(cp_workspace PRIVATE src)

if(WIN32)
    target_link_libraries(cp_workspace PRIVATE shell32 ole32)
endif()

if(MINGW)
    target_link_options(cp_workspace PRIVATE -static -static-libgcc -static-libstdc++)
endif()
