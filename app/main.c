#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "lib3d.h"
#include "lib3d_util.h"
#include "snake.h"

#define EDGE_CELLS  50
#define EDGE_LENGTH (EDGE_CELLS * CELL_SIZE)   // Felder pro Achse
#define CELL_SIZE   1                          // Kantenlaenge eines Feldes
#define CUBE_SIZE   2.0                        // Kantenlaenge des Wuerfels
#define SNAKE_LEN   5
#define RESTLEN 3

// --- Globale Szenen-/Loop-Daten ---
static Scene scene;
static Mesh gridMesh;
static Mesh cubeMesh;
static ShapeStyle gridStyle = {
    .stroke = { .set = 1, .color = { .r = 0.5, .g = 0.5, .b = 0.5, .a = 1 } },
    .lineWidth = 1,
    .mode = STYLE_STROKE
};
static ShapeStyle cubeStyle = {
    .stroke = { .set = 1, .color = { .r = 1.0, .g = 0.0, .b = 0.0, .a = 1 } },
    .fill = { .set = 1, .color = { .r = 1.0, .g = 0.0, .b = 0.0, .a = 1 } },
    .lineWidth = 1,
    .mode = STYLE_BOTH
};
static Mat4x4 *cubeModel;
static Snake snake;


void draw(void) {
    // Schlange bewegen
    if (l3d_key_pressed(KEY_UP)){
        snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = 0.0f, .y = 0.0f, .z = 0.02f});
    }
    if (l3d_key_pressed(KEY_RIGHT)){
        snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = -0.02f, .y = 0.0f, .z = 0.0f});
    }
    if (l3d_key_pressed(KEY_DOWN)){
        snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = 0.0f, .y = 0.0f, .z = -0.02f});
    }
    if (l3d_key_pressed(KEY_LEFT)){
        snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = 0.02f, .y = 0.0f, .z = 0.0f});
    }

    if(l3d_key_pressed(KEY_S)) {
          snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = 0.0f, .y = 0.02f, .z = 0.0f});
    }

    if(l3d_key_pressed(KEY_D)) {
          snake.segments[0].vel = vec3_add(snake.segments[0].vel, (Vec3){.x = 0.0f, .y = -0.02f, .z = 0.0f});
    }


    if(l3d_key_pressed(KEY_SPACE)){
        growSnake(&snake);
    }

    updateSnake(&snake);

    // DRAWING
    // -------
    l3d_begin_scene(scene);
    // Bodengitter zeichen
    l3d_draw_mesh(gridMesh, gridStyle, NULL);
    // Schlange zeichnen
    arr_delete(cubeModel);
    size_t n = snake.len;
    for (size_t i = 0; i < n; i++)
    {
        Mat4x4 m = mat4_translate(snake.segments[i].pos.x, snake.segments[i].pos.y, snake.segments[i].pos.z);
        cubeModel = arr_push(cubeModel, &m);
        l3d_draw_mesh(cubeMesh, cubeStyle, &cubeModel[i]);
    }

}

int main(void) {
    snake = initSnake(SNAKE_LEN, (Vec3){ .x = -20, .y = 1, .z = 0 },(Vec3){ .x = 0, .y = 0, .z = 0 }, RESTLEN);
    snake.segments[0].vel = (Vec3){.x = 0.05f, .y = 0.0f, .z = 0.0f};

    cubeModel = arr_create(SNAKE_LEN, sizeof(Mat4x4));
    scene = scene_new();

    // Meshes EINMAL erzeugen und wiederverwenden.
    gridMesh = make_grid_mesh(EDGE_LENGTH, EDGE_CELLS);
    cubeMesh = make_cube_mesh(CUBE_SIZE, CUBE_SIZE, CUBE_SIZE);

    int ok = l3d_init();
    if (!ok) {
        fprintf(stderr, "snake3d: Initialisierung fehlgeschlagen\n");
        return 1;
    }

    l3d_set_batch_sort(1);

    // Loop für Animation
    l3d_start_animation(draw);

    // Aufraeumen (nach dem Schliessen des Fensters).
    mesh_free(&gridMesh);
    mesh_free(&cubeMesh);
    arr_free(snake.segments);
    arr_free(cubeModel);

    return 0;
}
