#include "game.h"
#include "utils.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int init_game(GameState* state) {
    state->display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!state->display) {
        fprintf(stderr, "Failed to create display\n");
        return 0;
    }
    
    al_set_window_title(state->display, "RPG Adventure Game");
    
    state->event_queue = al_create_event_queue();
    if (!state->event_queue) {
        fprintf(stderr, "Failed to create event queue\n");
        return 0;
    }
    
    state->timer = al_create_timer(1.0 / FPS);
    if (!state->timer) {
        fprintf(stderr, "Failed to create timer\n");
        return 0;
    }
    
    // 加载字体
    state->font = al_load_ttf_font("/System/Library/Fonts/Arial.ttf", 18, 0);
    state->large_font = al_load_ttf_font("/System/Library/Fonts/Arial.ttf", 36, 0);
    
    if (!state->font || !state->large_font) {
        fprintf(stderr, "Warning: Font loading failed, using default font\n");
        state->font = al_create_builtin_font();
        state->large_font = state->font;
    }
    
    al_register_event_source(state->event_queue, al_get_display_event_source(state->display));
    al_register_event_source(state->event_queue, al_get_keyboard_event_source());
    al_register_event_source(state->event_queue, al_get_timer_event_source(state->timer));
    
    // 初始化游戏
    init_player(&state->player);
    spawn_new_wave(state);
    
    state->game_state = 0;  // playing
    state->frame_count = 0;
    state->wave = 1;
    
    al_start_timer(state->timer);
    
    return 1;
}

void cleanup_game(GameState* state) {
    if (state->timer) al_destroy_timer(state->timer);
    if (state->event_queue) al_destroy_event_queue(state->event_queue);
    if (state->display) al_destroy_display(state->display);
    if (state->font && state->font != al_create_builtin_font()) 
        al_destroy_font(state->font);
}

void update_game(GameState* state) {
    state->frame_count++;
    
    // 更新敌人
    for (int i = 0; i < state->enemy_count; i++) {
        if (!check_enemy_alive(&state->enemies[i])) {
            state->player.exp += state->enemies[i].exp_reward;
            if (state->player.exp >= 200) {
                level_up(&state->player);
            }
            continue;
        }
        
        // 简单的敌人追踪AI
        float dist = distance(state->enemies[i].x, state->enemies[i].y,
                            state->player.x, state->player.y);
        
        if (dist < 300) {  // 追踪范围
            state->enemies[i].ai_state = 1;  // chase
            struct Vec2 dir = normalize(
                state->player.x - state->enemies[i].x,
                state->player.y - state->enemies[i].y
            );
            state->enemies[i].x += dir.x * state->enemies[i].speed;
            state->enemies[i].y += dir.y * state->enemies[i].speed;
        } else {
            state->enemies[i].ai_state = 0;  // idle
        }
        
        // 碰撞检测 - 战斗
        if (check_collision(state->player.x, state->player.y,
                           state->player.width, state->player.height,
                           state->enemies[i].x, state->enemies[i].y,
                           state->enemies[i].width, state->enemies[i].height)) {
            
            if (state->frame_count % 30 == 0) {  // 每0.5秒造成一次伤害
                take_damage(&state->player, state->enemies[i].atk);
                state->enemies[i].hp -= state->player.atk;
            }
        }
    }
    
    // 检查游戏结束
    if (state->player.hp <= 0) {
        state->game_state = 2;  // game over
    }
    
    // 检查是否所有敌人都被击败
    int alive_enemies = 0;
    for (int i = 0; i < state->enemy_count; i++) {
        if (check_enemy_alive(&state->enemies[i])) {
            alive_enemies++;
        }
    }
    
    if (alive_enemies == 0 && state->game_state == 0) {
        state->wave++;
        spawn_new_wave(state);
    }
    
    update_player(&state->player);
}

void draw_game(GameState* state) {
    al_clear_to_color(al_map_rgb(50, 50, 50));
    
    // 画顶部信息栏
    al_draw_rectangle(0, 0, SCREEN_WIDTH, 50, al_map_rgb(100, 100, 100), 2);
    
    char buffer[256];
    sprintf(buffer, "Level: %d | HP: %d/%d | EXP: %d | Wave: %d",
            state->player.level, state->player.hp, state->player.max_hp,
            state->player.exp, state->wave);
    
    if (state->font) {
        al_draw_text(state->font, al_map_rgb(255, 255, 255), 10, 10, 0, buffer);
    }
    
    // 画玩家
    draw_player(&state->player);
    
    // 画敌人
    for (int i = 0; i < state->enemy_count; i++) {
        if (check_enemy_alive(&state->enemies[i])) {
            draw_enemy(&state->enemies[i]);
        }
    }
    
    // 游戏结束界面
    if (state->game_state == 2) {
        al_draw_filled_rectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
                                al_map_rgba(0, 0, 0, 200));
        if (state->large_font) {
            al_draw_text(state->large_font, al_map_rgb(255, 0, 0),
                        SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - 50, 
                        ALLEGRO_ALIGN_CENTER, "GAME OVER");
            
            sprintf(buffer, "Final Level: %d", state->player.level);
            al_draw_text(state->font, al_map_rgb(255, 255, 255),
                        SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + 20,
                        ALLEGRO_ALIGN_CENTER, buffer);
        }
    }
    
    al_flip_display();
}

void handle_input(GameState* state, ALLEGRO_EVENT* event) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        switch (event->keyboard.keycode) {
            case ALLEGRO_KEY_UP:
            case ALLEGRO_KEY_W:
                move_player(&state->player, 0, -1);
                state->player.direction = 0;
                break;
            case ALLEGRO_KEY_DOWN:
            case ALLEGRO_KEY_S:
                move_player(&state->player, 0, 1);
                state->player.direction = 1;
                break;
            case ALLEGRO_KEY_LEFT:
            case ALLEGRO_KEY_A:
                move_player(&state->player, -1, 0);
                state->player.direction = 2;
                break;
            case ALLEGRO_KEY_RIGHT:
            case ALLEGRO_KEY_D:
                move_player(&state->player, 1, 0);
                state->player.direction = 3;
                break;
            case ALLEGRO_KEY_P:
                if (state->game_state == 0) {
                    state->game_state = 1;  // pause
                } else if (state->game_state == 1) {
                    state->game_state = 0;  // resume
                }
                break;
        }
    }
}

void spawn_new_wave(GameState* state) {
    int enemy_count = 3 + state->wave * 2;
    if (enemy_count > MAX_ENEMIES) enemy_count = MAX_ENEMIES;
    
    state->enemy_count = enemy_count;
    srand((unsigned)time(NULL));
    
    for (int i = 0; i < enemy_count; i++) {
        float x = 100 + rand() % 1000;
        float y = 100 + rand() % 600;
        init_enemy(&state->enemies[i], x, y, state->wave);
    }
}
