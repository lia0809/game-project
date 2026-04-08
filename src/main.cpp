#include <allegro5/allegro.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <stdio.h>
#include "game.h"

int main(int argc, char** argv) {
    if (!al_init()) {
        fprintf(stderr, "Failed to initialize Allegro\n");
        return 1;
    }
    
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_primitives_addon();
    al_init_acodec_addon();
    
    if (!al_install_keyboard()) {
        fprintf(stderr, "Failed to install keyboard\n");
        return 1;
    }
    
    GameState state;
    
    if (!init_game(&state)) {
        fprintf(stderr, "Failed to initialize game\n");
        return 1;
    }
    
    bool done = false;
    
    // 主游戏循环
    while (!done) {
        ALLEGRO_EVENT event;
        
        while (al_get_next_event(state.event_queue, &event)) {
            switch (event.type) {
                case ALLEGRO_EVENT_DISPLAY_CLOSE:
                    done = true;
                    break;
                    
                case ALLEGRO_EVENT_KEY_DOWN:
                    if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                        done = true;
                    } else {
                        handle_input(&state, &event);
                    }
                    break;
                    
                case ALLEGRO_EVENT_TIMER:
                    update_game(&state);
                    draw_game(&state);
                    break;
            }
        }
    }
    
    cleanup_game(&state);
    return 0;
}
