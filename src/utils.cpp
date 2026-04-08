#include "utils.h"

float distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx*dx + dy*dy);
}

struct Vec2 normalize(float x, float y) {
    struct Vec2 result;
    float len = sqrt(x*x + y*y);
    if (len > 0) {
        result.x = x / len;
        result.y = y / len;
    } else {
        result.x = 0;
        result.y = 0;
    }
    return result;
}

int check_collision(float x1, float y1, float w1, float h1,
                   float x2, float y2, float w2, float h2) {
    return !(x1 + w1/2 < x2 - w2/2 ||
             x1 - w1/2 > x2 + w2/2 ||
             y1 + h1/2 < y2 - h2/2 ||
             y1 - h1/2 > y2 + h2/2);
}
