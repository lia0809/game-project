#include "player.h"
#include <allegro5/allegro_primitives.h>
#include <stdio.h>

void init_player(Player* player) {
    player->x = 600;
    player->y = 400;
    player->width = 30;
    player->height = 40;
    player->hp = 100;
    player->max_hp = 100;
    player->level = 1;
    player->exp = 0;
    player->atk = 10;
    player->def = 5;
    player->speed = 5.0f;
    player->moving = false;
    player->direction = 1;  // 默认向下
}

void update_player(Player* player) {
    // 更新玩家逻辑
}

void draw_player(Player* player) {
    // 画玩家矩形
    al_draw_filled_rectangle(
        player->x - player->width/2,
        player->y - player->height/2,
        player->x + player->width/2,
        player->y + player->height/2,
        al_map_rgb(0, 150, 255)
    );
    // 画生命值条
    al_draw_rectangle(
        player->x - player->width/2 - 2,
        player->y - player->height/2 - 20,
        player->x + player->width/2 + 2,
        player->y - player->height/2 - 10,
        al_map_rgb(255, 255, 255), 1
    );
    float hp_ratio = (float)player->hp / player->max_hp;
    al_draw_filled_rectangle(
        player->x - player->width/2,
        player->y - player->height/2 - 18,
        player->x - player->width/2 + (player->width * hp_ratio),
        player->y - player->height/2 - 12,
        al_map_rgb(255, 0, 0)
    );
}

void move_player(Player* player, int dx, int dy) {
    player->x += dx * player->speed;
    player->y += dy * player->speed;
    
    // 边界检查
    if (player->x - player->width/2 < 0) player->x = player->width/2;
    if (player->x + player->width/2 > 1200) player->x = 1200 - player->width/2;
    if (player->y - player->height/2 < 0) player->y = player->height/2;
    if (player->y + player->height/2 > 800) player->y = 800 - player->height/2;
}

void level_up(Player* player) {
    player->level++;
    player->exp = 0;
    player->max_hp += 20;
    player->hp = player->max_hp;
    player->atk += 5;
    player->def += 2;
}

void take_damage(Player* player, int damage) {
    int reduced_damage = damage - player->def / 2;
    if (reduced_damage < 1) reduced_damage = 1;
    player->hp -= reduced_damage;
    if (player->hp < 0) player->hp = 0;
}

void heal(Player* player, int amount) {
    player->hp += amount;
    if (player->hp > player->max_hp) player->hp = player->max_hp;
}
