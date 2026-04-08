#ifndef PLAYER_H
#define PLAYER_H

struct Player {
    float x, y;
    float width, height;
    int hp;
    int max_hp;
    int level;
    int exp;
    int atk;  // 攻击力
    int def;  // 防御力
    float speed;
    bool moving;
    int direction;  // 0:up, 1:down, 2:left, 3:right
};

void init_player(Player* player);
void update_player(Player* player);
void draw_player(Player* player);
void move_player(Player* player, int dx, int dy);
void level_up(Player* player);
void take_damage(Player* player, int damage);
void heal(Player* player, int amount);

#endif
