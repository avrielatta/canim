#include "app.h"

#include <raylib.h>
#include <stdlib.h>

#include "shapes.h"

App* AppInit(void) {
    App* app = malloc(sizeof(App));
    *app = (App){ 1920, 1080, "canim" };

    InitWindow(1920, 1080, "canim");
    SetTargetFPS(60);

    // ReSharper disable CppDFAMemoryLeak
    Quad*   scene0_quad_blue    = malloc(sizeof(Quad));
    Quad*   scene0_quad_red     = malloc(sizeof(Quad));

    Quad*   scene1_quad_blue    = malloc(sizeof(Quad));
    Tri*    scene1_tri_red      = malloc(sizeof(Tri));

    Circle* scene2_circle_blue  = malloc(sizeof(Circle));
    Tri*    scene2_tri_red      = malloc(sizeof(Tri));

    *scene0_quad_blue   = (Quad){ QUAD, 300, 300, 150, 150, BLUE };
    *scene0_quad_red    = (Quad){  QUAD, 600, 600, 150, 150, RED };

    *scene1_quad_blue   = (Quad){  QUAD, 600, 600, 150, 150, BLUE };
    *scene1_tri_red     = (Tri){  TRI, 375, 300, 300, 450, 450, 450, RED };

    *scene2_circle_blue = (Circle){ CIRCLE, 675, 675, 75.0f, BLUE };
    *scene2_tri_red     = (Tri){  TRI, 375, 300, 300, 450, 450, 450, RED };

    SceneManager sm = { 0, 3 };
    sm.scenes[0] = (Scene){
        0,
        2,
        {
            scene0_quad_blue,
            scene0_quad_red,
        }
    };
    sm.scenes[1] = (Scene){
        1,
        2,
        {
            scene1_quad_blue,
            scene1_tri_red,
        }
    };
    sm.scenes[2] = (Scene){
        2,
        2,
        {
            scene2_circle_blue,
            scene2_tri_red,
        }
    };
    app->scene_manager = sm;

    return app;
}

void AppLoop(App* app) {
    while (!WindowShouldClose()) {
        AppLoopUpdate(app);
        AppLoopDraw(app);
    }
}

void AppLoopUpdate(App* app) {
    // update
    if (IsKeyPressed(KEY_SPACE)) {
        app->scene_manager.cur_index++;
    }
}


void AppLoopDraw(App* app) {
    // pre-draw
    const Scene s = app->scene_manager.scenes[app->scene_manager.cur_index];

    // draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (int i = 0; i < s.shape_count; i++) {
        const Shape* shape = s.shapes[i];

// macros for readability (lots of nested casting bc C lmao)
#define CAST(T) ((T)(shape))
#define C_TRI   CAST(Tri*)
#define C_QUAD  CAST(Quad*)
#define C_CIRC  CAST(Circle*)

        switch (shape->shape) {
            case TRI:
                DrawTriangle(C_TRI->v1, C_TRI->v2, C_TRI->v3, C_TRI->color);
                break;
            case QUAD:
                DrawRectangleRec(C_QUAD->rect, C_QUAD->color);
                break;
            case CIRCLE:
                DrawCircleV(C_CIRC->center, C_CIRC->radius, C_CIRC->color);
                break;
        }
    }

    DrawText(TextFormat("%d", app->scene_manager.cur_index), 0, 0, 48, RED);
    EndDrawing();
}

void AppClose(const App* app) {
    // free all shapes
    for (int i = 0; i < app->scene_manager.scene_count; i++) {
        for (int j = 0; j < app->scene_manager.scenes[i].shape_count; j++) {
            free(app->scene_manager.scenes[i].shapes[j]);
        }
    }

    CloseWindow();
}
