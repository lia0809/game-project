#ifndef UTILS_H
#define UTILS_H

#include <math.h>

struct Vec2 {
    float x, y;
};

float distance(float x1, float y1, float x2, float y2);
struct Vec2 normalize(float x, float y);
int check_collision(float x1, float y1, float w1, float h1,
                   float x2, float y2, float w2, float h2);

#endif
