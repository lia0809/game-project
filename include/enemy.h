#ifndef ENEMY_H
#define ENEMY_H

struct Enemy {
    float x, y;
    float width, height;
    int hp;
    int max_hp;
    int atk;
    int def;
    int exp_reward;
    float speed;
    int ai_state;  // 0:idle, 1:chase, 2:attack
};

void init_enemy(Enemy* enemy, float x, float y, int level);
void update_enemy(Enemy* enemy);
void draw_enemy(Enemy* enemy);
int check_enemy_alive(Enemy* enemy);
void spawn_enemies(Enemy* enemies, int count);

#endif
