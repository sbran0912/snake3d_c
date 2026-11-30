#ifndef SNAKE_H
#define SNAKE_H
#include "lib3d_util.h"
#include <stddef.h>

typedef struct Snake {
    Vec3 pos;
    Vec3 vel;
    float restlen;
} Snake;

Snake *init_snake (size_t count, Vec3 start, Vec3 vel, float restlen);
void follow_target(Snake *segment, Snake *target);
void update_snake(Snake *snake, size_t count);

#endif  //SNAKE_H
