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
        ${CMAKE_SOURCE_DIR}/vaisseau.bmp
        ${CMAKE_SOURCE_DIR}/fond.bmp
        ${CMAKE_SOURCE_DIR}/fond1.bmp
        ${CMAKE_SOURCE_DIR}/fond2.bmp
        ${CMAKE_SOURCE_DIR}/fond3.bmp
        ${CMAKE_SOURCE_DIR}/fond4.bmp
        ${CMAKE_SOURCE_DIR}/fond5.bmp
        DESTINATION ${CMAKE_BINARY_DIR})

file(COPY
        ${CMAKE_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(${PROJECT_NAME} mingw32 alleg44)
