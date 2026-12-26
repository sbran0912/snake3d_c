#ifndef SNAKE_H
#define SNAKE_H
#include "lib3d_util.h"
#include <stddef.h>

typedef struct {
    Vec3 pos;
    Vec3 vel;
    float mass;
} Segment;

typedef struct {
    float k;        // Federstärke
    float d;        // Dämpfung
    size_t idx_a;       // Index des ersten Segments
    size_t idx_b;       // Index des zweiten Segments
} Spring;

typedef struct {
    Segment *segments;
    Spring *springs;
    size_t len;     // Anzahl der Segmente
    float restlen;  // Ruhelänge
    size_t head;    // Index des Kopfsegments
} Snake;

typedef struct {
    Vec3 force_a;
    Vec3 force_b;
} SpringForces;

SpringForces calcForces(Spring spring, const Segment *segments, float restlen);
Snake initSnake(size_t count, Vec3 start, Vec3 vel, float restlen);
void steerSnake(Snake *snake);
void updateSnake(Snake *snake);
void growSnake(Snake *snake);



#endif  //SNAKE_H
