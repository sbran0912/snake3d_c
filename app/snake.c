#include "snake.h"
#include <stddef.h>
#include <stdio.h>
#include "lib3d_util.h"

Snake *init_snake (size_t count, Vec3 start, Vec3 vel, float restlen) {
    if (count <= 0)
        return NULL;

    Snake *snake = arr_create((size_t)count, sizeof(Snake));
    if (snake == NULL)
        return NULL;

    for (size_t i = 0; i < count; i++) {
        Vec3 pos = { start.x - i * restlen, start.y, start.z };
        snake = arr_push(snake, &(Snake){ .pos = pos, .vel = vel, .restlen = restlen});
    }

    return snake;
}

void follow_target(Snake *segment, Snake *target) {
    Vec3 direction = vec3_sub(target->pos, segment->pos);
    float expand = vec3_length(direction) - segment->restlen;
    direction = vec3_normalize(direction);
    segment->vel = vec3_scale(direction, expand * 0.1);
    segment->pos = vec3_add(segment->pos, segment->vel);
}

void update_snake(Snake *snake, size_t count) {
    for (size_t i = 1; i < count; i++) {
        follow_target(&snake[i], &snake[i - 1]);
    }
}
