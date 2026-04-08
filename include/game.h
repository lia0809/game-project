#ifndef GAME_H
#define GAME_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "player.h"
#include "enemy.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define MAX_ENEMIES 10
#define FPS 60

typedef struct {
    ALLEGRO_DISPLAY* display;
    ALLEGRO_EVENT_QUEUE* event_queue;
    ALLEGRO_TIMER* timer;
    ALLEGRO_FONT* font;
    ALLEGRO_FONT* large_font;
    
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    
    int game_state;  // 0:playing, 1:paused, 2:game_over, 3:menu
    int frame_count;
    int wave;
    
} GameState;

int init_game(GameState* state);
void cleanup_game(GameState* state);
void update_game(GameState* state);
void draw_game(GameState* state);
void handle_input(GameState* state, ALLEGRO_EVENT* event);
void spawn_new_wave(GameState* state);

#endif
