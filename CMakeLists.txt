cmake_minimum_required(VERSION 3.20)
project(LostDefendTheCamp LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(LOST_BUILD_GAME "Build the OpenGL game" ON)
include(CTest)
if(LOST_BUILD_GAME)
    find_package(glfw3 CONFIG REQUIRED)
    find_package(glm CONFIG REQUIRED)
    add_executable(lost_game
        src/main.cpp src/audio.cpp src/characters.cpp src/combat.cpp
        src/controls.cpp src/cutscene.cpp src/drawing.cpp src/game.cpp
        src/playfield.cpp src/scenery.cpp src/screens.cpp src/glad.c)
    target_include_directories(lost_game PRIVATE include src)
    target_compile_definitions(lost_game PRIVATE GLFW_INCLUDE_NONE LOST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(lost_game PRIVATE glfw glm::glm)
    if(APPLE)
        find_library(COREAUDIO_FRAMEWORK CoreAudio REQUIRED)
        find_library(AUDIOTOOLBOX_FRAMEWORK AudioToolbox REQUIRED)
        find_library(COREFOUNDATION_FRAMEWORK CoreFoundation REQUIRED)
        find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)
        target_link_libraries(lost_game PRIVATE ${COREAUDIO_FRAMEWORK}
            ${AUDIOTOOLBOX_FRAMEWORK} ${COREFOUNDATION_FRAMEWORK} ${OPENGL_FRAMEWORK})
    elseif(WIN32)
        target_link_libraries(lost_game PRIVATE ole32 winmm)
    elseif(UNIX)
        find_package(Threads REQUIRED)
        target_link_libraries(lost_game PRIVATE Threads::Threads ${CMAKE_DL_LIBS} m)
    endif()
    # Copy optional local assets beside the executable for portable local builds.
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio")
    add_custom_command(TARGET lost_game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio"
            "$<TARGET_FILE_DIR:lost_game>/assets/audio"
        VERBATIM
    )
endif()
    set_property(TARGET lost_game PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
if(BUILD_TESTING)
    add_executable(core_tests tests/core_tests.cpp src/game.cpp src/combat.cpp src/drawing.cpp)
    target_include_directories(core_tests PRIVATE src)
    add_test(NAME core_tests COMMAND core_tests)
endif()
