cmake_minimum_required(VERSION 3.10)
project(cpadrol C)

set(CMAKE_C_STANDARD 11)

# --- SDL2: includes + libs localisés dans final/SDL2 ---
include_directories(final/SDL2/include)
link_directories(final/SDL2/lib)

# --- Sources du projet ---
set(SOURCES
        final/menu.c         # contient main()
        final/functions2.c
        final/consts.c
)

add_executable(cpadrol ${SOURCES})
file(GLOB SDL_DLLS "${CMAKE_SOURCE_DIR}/final/SDL2/bin/*.dll")

foreach(dll ${SDL_DLLS})
    add_custom_command(TARGET cpadrol POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${dll}"
            $<TARGET_FILE_DIR:cpadrol>
    )
endforeach()

# --- Linking des libs SDL2 ---
target_link_libraries(cpadrol
        SDL2main
        SDL2
        SDL2_image
        SDL2_mixer
        SDL2_ttf
        SDL2_net
        ws2_32
)
add_definitions(-DSDL_MAIN_HANDLED)
