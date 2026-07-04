cmake_minimum_required(VERSION 3.31)

project(Graphics)
set(CMAKE_TOOLCHAIN_FILE "$ENV{HOME}/scripts/buildsystems/vcpkg.cmake")

add_executable(Graphics 
    graphics.cpp
    scripts/engine/Engine.cpp
    scripts/components/SpriteRenderer.cpp
    scripts/graphics/WindowManager.cpp
    scripts/components/Animator.cpp
    scripts/gameplay/rooms/RoomManager.cpp
    scripts/utils/Node.cpp
    scripts/graphics/SceneManager.cpp
    scripts/components/MouseInteractuable.cpp
    scripts/engine/Input.cpp
    scripts/graphics/Cursor.cpp
    scripts/gameplay/rooms/RoomTransitioner.cpp
    scripts/components/AudioSource.cpp
    scripts/components/ShapeRenderer.cpp
    scripts/gameplay/EntityManager.cpp
    scripts/gameplay/player/PlayerEntity.cpp
    scripts/gameplay/rooms/RoomsConstructor.cpp
    scripts/gameplay/PatrolEntity.cpp
)

target_include_directories(Graphics PRIVATE ${CMAKE_SOURCE_DIR}/scripts)

find_package(SFML COMPONENTS Network Graphics Window Audio System CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(ImGui-SFML CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_custom_command(TARGET Graphics POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/textures
    $<TARGET_FILE_DIR:Graphics>/textures
)
add_custom_command(TARGET Graphics POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/rooms
    $<TARGET_FILE_DIR:Graphics>/rooms
)

add_custom_command(TARGET Graphics POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/sounds
    $<TARGET_FILE_DIR:Graphics>/sounds
)

add_custom_command(TARGET Graphics POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    $<TARGET_FILE_DIR:Graphics>/shaders
)

target_compile_options(Graphics PRIVATE -fsanitize=address -g)
target_link_options(Graphics PRIVATE -fsanitize=address)

target_link_libraries(Graphics PRIVATE
    SFML::Network 
    SFML::Graphics 
    SFML::Window 
    SFML::Audio 
    SFML::System
    ImGui-SFML::ImGui-SFML
    fmt::fmt
    nlohmann_json::nlohmann_json
)
