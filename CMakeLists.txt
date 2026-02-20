# CMakeList.txt : CMake project for SnakeGame, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.21)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("SnakeGame")

# SFML
find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio)


# Add source to this project's executable.
add_executable (SnakeGame "src/main.cpp" "src/core/Game.cpp" "src/core/Game.h" "src/utils/ResourceManager.cpp" "src/utils/ResourceManager.h" "src/states/IGameState.h" "src/states/MenuState.cpp" "src/states/MenuState.h"  "src/core/IGameContext.h" "src/states/PlayState.h" "src/states/PlayState.cpp" "src/states/GameOverState.h" "src/states/GameOverState.cpp" "src/entities/Snake.h" "src/entities/Snake.cpp" "src/entities/Food.h" "src/entities/Food.cpp")

# Copy the "assets" directory from source to the build directory after building "SnakeGame"
add_custom_command(
    TARGET SnakeGame
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:SnakeGame>/assets"
    COMMENT "Copying assets to the build directory for SnakeGame"
)


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SnakeGame PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

target_link_libraries(SnakeGame PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)