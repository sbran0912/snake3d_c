#include "snake.h"
#include <stddef.h>
#include <stdio.h>
#include "lib3d.h"
#include "lib3d_util.h"
#include <stdlib.h>

Snake initSnake(size_t count, Vec3 start, Vec3 vel, float restlen) {
    Segment *segments = arr_create(count, sizeof(Segment));
    Spring *springs = arr_create(count - 1, sizeof(Spring));

    for (size_t i = 0; i < count; i++) {
        Segment segment = {
            .pos = {
                start.x - (float)i * restlen,
                start.y,
                start.z
            },
            .vel = vel,
            .mass = (i==0 ? 100000 : 100)
        };
        segments = arr_push(segments, &segment);

        if (i > 0) {
            Spring spring = {
                .k = 5.0f,
                .d = 5.0f,
                .idx_a = i - 1,
                .idx_b = i,
            };
            springs = arr_push(springs, &spring);
        }
    }

    return (Snake){
        .segments = segments,
        .springs = springs,
        .len = count,
        .restlen = restlen
    };
}

SpringForces calcForces(Spring spring, const Segment *segments, float restlen) {

    Vec3 connect = vec3_sub(segments[spring.idx_b].pos, segments[spring.idx_a].pos);
    float expand = (float)vec3_length(connect) - restlen;
    connect = vec3_normalize(connect);
    Vec3 fs = vec3_scale(connect, -spring.k * expand);

    Vec3 vel_total = vec3_sub(segments[spring.idx_b].vel, segments[spring.idx_a].vel);
    double vel_connect_mag = vec3_dot(connect, vel_total);
    Vec3 fd = vec3_scale(connect, vel_connect_mag * -spring.d);

    Vec3 ft = vec3_add(fd, fs);
    Vec3 f_a = vec3_scale(ft, -1);
    Vec3 f_b = ft;
    return (SpringForces){ .force_a = f_a, .force_b = f_b};
}

void updateSnake(Snake *snake) {

    size_t countSprings = snake->len - 1;
    SpringForces *forces = arr_create(countSprings, sizeof(*forces));

    // Zuerst alle Kräfte berechnen.
    for (size_t i = 0; i < countSprings; i++) {
        SpringForces sf = calcForces(snake->springs[i], snake->segments, snake->restlen);
        forces = arr_push(forces, &sf);
    }

    // Anschließend die Geschwindigkeiten aktualisieren.
    for (size_t i = 0; i < countSprings; i++) {
        Spring spring = snake->springs[i];

        Segment *a = &snake->segments[spring.idx_a];
        Segment *b = &snake->segments[spring.idx_b];
        Vec3 acc_a = vec3_scale(forces[i].force_a, 1.0f / a->mass);
        Vec3 acc_b = vec3_scale(forces[i].force_b, 1.0f / b->mass);

        a->vel = vec3_add(a->vel, acc_a);
        b->vel = vec3_add(b->vel, acc_b);
    }

    arr_free(forces);

    // Zum Schluss die Positionen aktualisieren.
    for (size_t i = 0; i < snake->len; i++) {
        Segment *seg = &snake->segments[i];
        seg->pos = vec3_add(seg->pos, seg->vel);
    }
}

void steerSnake(Snake *snake) {
    if (l3d_key_pressed(KEY_UP)){
        snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = 0.0f, .y = 0.0f, .z = -0.02f});
    }
    if (l3d_key_pressed(KEY_RIGHT)){
        snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = 0.02f, .y = 0.0f, .z = 0.0f});
    }
    if (l3d_key_pressed(KEY_DOWN)){
        snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = 0.0f, .y = 0.0f, .z = 0.02f});
    }
    if (l3d_key_pressed(KEY_LEFT)){
        snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = -0.02f, .y = 0.0f, .z = 0.0f});
    }

    if(l3d_key_pressed(KEY_S)) {
          snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = 0.0f, .y = 0.02f, .z = 0.0f});
    }

    if(l3d_key_pressed(KEY_D)) {
          snake->segments[0].vel = vec3_add(snake->segments[0].vel, (Vec3){.x = 0.0f, .y = -0.02f, .z = 0.0f});
    }

}

void growSnake(Snake *snake) {
    size_t last = snake->len - 1;
    Segment seg = snake->segments[last];


    Vec3 delta = vec3_sub(snake->segments[last].pos, snake->segments[last - 1].pos);
    Vec3 direction = vec3_normalize(delta);

    seg.pos = vec3_add(
        seg.pos,
        vec3_scale(direction, snake->restlen)
    );

    Spring spring = {
        .k = 0.1f,
        .d = 0.1f,
        .idx_a = last,
        .idx_b = snake->len
    };

    snake->segments = arr_push(snake->segments, &seg);
    snake->springs = arr_push(snake->springs, &spring);
    snake->len++;
}
