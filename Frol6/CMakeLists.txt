cmake_minimum_required(VERSION 3.28)
project(SerFrol LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9b
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(imgui)
set(IMGUI_DIR "${imgui_SOURCE_DIR}")

set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)
FetchContent_Declare(imgui_sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG v3.0
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(imgui_sfml)

add_executable(SerFrol
    src/Source.cpp
    "src/Characters/NPC.cpp"
    src/Player.cpp
    "src/Characters/CharacterFactory.cpp"
    src/Warrior.cpp
    src/Wizard.cpp
    src/Paladin.cpp
)

target_compile_features(SerFrol PRIVATE cxx_std_17)
target_link_libraries(SerFrol PRIVATE ImGui-SFML::ImGui-SFML)

if(MSVC)
    target_compile_options(SerFrol PRIVATE /utf-8)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT SerFrol)

add_executable(SceneEditor
    scene_editor/src/main.cpp
    scene_editor/src/Circle.cpp
)

target_compile_features(SceneEditor PRIVATE cxx_std_17)
target_link_libraries(SceneEditor PRIVATE ImGui-SFML::ImGui-SFML)

if(MSVC)
    target_compile_options(SceneEditor PRIVATE /utf-8)
endif()
