cmake_minimum_required(VERSION 3.10)
project(cpadrol C)

set(CMAKE_C_STANDARD 11)

# --- SDL2 local folder (Windows, libs incluses dans ton repo) ---
# On ajoute juste le dossier include/ et le dossier lib/
include_directories(final/SDL2/include)

# Si tu as des .dll + .lib dans final/SDL2/lib
link_directories(final)
link_directories(final/SDL2)

# --- Sources du projet ---
set(SOURCES
        final/functions2.c
        final/menu.c
        final/Puissance4réseauC.c
        final/Puissance4réseauS.c
        final/replayer.c
        final/headers/include.h
        final/headers/consts.h
        final/headers/audio.h
        final/headers/files.h
        final/utils.h
        final/headers/graphics.h
        final/headers/menu.h
        final/headers/controller.h
        final/headers/network.h
        final/headers/replay.h
        final/headers/game.h
        final/headers/global_state.h
)

add_executable(cpadrol ${SOURCES})

# --- Linking des libs SDL2 ---
target_link_libraries(cpadrol
        SDL2
        SDL2main
        SDL2_image
        SDL2_mixer
        SDL2_ttf
        SDL2_net
)
