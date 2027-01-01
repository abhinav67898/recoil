cmake_minimum_required(VERSION 3.25)

project(
    Recoil
    VERSION 0.3.0
    LANGUAGES C CXX
)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(BUILD_EXAMPLES OFF)
set(BUILD_SHARED_LIBS OFF)

include(FetchContent) 
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git 
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(Recoil src/main.cpp src/Arena.cpp src/Player.cpp src/Bullet.cpp src/Virus.cpp src/HUD.cpp src/Game.cpp src/Textures.cpp)
target_link_libraries(Recoil PRIVATE raylib)
target_include_directories(Recoil PRIVATE include/)
if(EMSCRIPTEN) 
    set_target_properties(Recoil PROPERTIES SUFFIX ".html" OUTPUT_NAME "index")
    target_link_options(Recoil PRIVATE --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets)
endif()