#include "enemy.h"
#include "utils.h"
#include <allegro5/allegro_primitives.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

void init_enemy(Enemy* enemy, float x, float y, int level) {
    enemy->x = x;
    enemy->y = y;
    enemy->width = 25;
    enemy->height = 25;
    enemy->max_hp = 30 + level * 10;
    enemy->hp = enemy->max_hp;
    enemy->atk = 5 + level * 2;
    enemy->def = 2 + level;
    enemy->exp_reward = 50 * level;
    enemy->speed = 2.0f + level * 0.5f;
    enemy->ai_state = 0;  // idle
}

void update_enemy(Enemy* enemy) {
    // AI 逻辑可在这里添加
}

void draw_enemy(Enemy* enemy) {
    // 画敌人矩形（红色）
    al_draw_filled_rectangle(
        enemy->x - enemy->width/2,
        enemy->y - enemy->height/2,
        enemy->x + enemy->width/2,
        enemy->y + enemy->height/2,
        al_map_rgb(255, 0, 0)
    );
    // 画生命值条
    al_draw_rectangle(
        enemy->x - enemy->width/2 - 2,
        enemy->y - enemy->height/2 - 15,
        enemy->x + enemy->width/2 + 2,
        enemy->y - enemy->height/2 - 5,
        al_map_rgb(255, 255, 255), 1
    );
    float hp_ratio = (float)enemy->hp / enemy->max_hp;
    al_draw_filled_rectangle(
        enemy->x - enemy->width/2,
        enemy->y - enemy->height/2 - 13,
        enemy->x - enemy->width/2 + (enemy->width * hp_ratio),
        enemy->y - enemy->height/2 - 7,
        al_map_rgb(0, 255, 0)
    );
}

int check_enemy_alive(Enemy* enemy) {
    return enemy->hp > 0;
}

void spawn_enemies(Enemy* enemies, int count) {
    srand((unsigned)time(NULL));
    for (int i = 0; i < count; i++) {
        float x = 100 + rand() % 1000;
        float y = 100 + rand() % 600;
        init_enemy(&enemies[i], x, y, 1);
    }
}
