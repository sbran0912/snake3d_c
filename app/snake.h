#ifndef SNAKE_H
#define SNAKE_H
#include "lib3d_util.h"
#include <stddef.h>

typedef struct Segment {
    Vec3 pos;
    Vec3 vel;
} Segment;

typedef struct Snake {
    Segment *segments;
    float head;
    size_t len;
    float restlen;

} Snake;

Snake initSnake(size_t count, Vec3 start, Vec3 vel, float restlen);
void followTarget(Segment *segment, Segment *target, float restlen);
void updateSnake(Snake *snake);
void growSnake(Snake *snake);

#endif  //SNAKE_H
