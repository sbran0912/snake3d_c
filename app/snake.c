#include "snake.h"
#include <stddef.h>
#include <stdio.h>
#include "lib3d_util.h"
#include <stdlib.h>

Snake initSnake(size_t count, Vec3 start, Vec3 vel, float restlen) {
    Segment *segments = arr_create(count, sizeof(Segment));
    for (size_t i = 0; i < count; i++) {
        Vec3 pos = { start.x - i * restlen, start.y, start.z };
        segments = arr_push(segments, &(Segment){ .pos = pos, .vel = vel });
    }
    return (Snake){ .segments = segments, .len = count,
                    .restlen = restlen, .head = 0 };
}

void followTarget(Segment *segment, Segment *target, float restlen) {
    Vec3 direction = vec3_sub(target->pos, segment->pos);
    float expand = vec3_length(direction) - restlen;
    direction = vec3_normalize(direction);
    segment->vel = vec3_scale(direction, expand * 0.1);
    segment->pos = vec3_add(segment->pos, segment->vel);
}

void updateSnake(Snake *snake) {
    snake->segments[0].pos = vec3_add(snake->segments[0].pos, snake->segments[0].vel);
    for (size_t i = 1; i < snake->len; i++) {
        followTarget(&snake->segments[i], &snake->segments[i - 1], snake->restlen);
    }
}

void growSnake(Snake *snake) {
    Segment seg = snake->segments[snake->len-1];
    snake->segments = arr_push(snake->segments, &seg);
    snake->len++;
}
