cmake_minimum_required(VERSION 4.1)
project(Super_Bulle C)

set(CMAKE_C_STANDARD 11)

add_executable(Super_Bulle main.c
        game.c
        game.h
        player.c
        player.h
        bubble.c
        bubble.h
        projectile.c
        projectile.h
        powerup.c
        powerup.h
        boss.c
        boss.h
        laser.c
        laser.h
        effects.c
        effects.h
        collision.c
        collision.h
        level.c
        level.h
        render.c
        render.h
        audio.c
        audio.h
        input.c
        input.h
        utils.c
        utils.h
        config.h)

file(COPY
        ${CMAKE_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_BINARY_DIR})

add_custom_command(TARGET Super_Bulle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Super_Bulle>/assets)

target_link_libraries(${PROJECT_NAME} mingw32 alleg44)
