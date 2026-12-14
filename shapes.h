#ifndef CANIM_SHAPES_H
#define CANIM_SHAPES_H

#include <raylib.h>

typedef enum canim_eShape {
    TRI,
    QUAD,
    CIRCLE
} eShape;

typedef struct canim_Shape { eShape shape; } Shape;

typedef struct canim_Tri {
    eShape shape;
    Vector2 v1, v2, v3;
    Color color;
} Tri;

typedef struct canim_Quad {
    eShape shape;
    Rectangle rect;
    Color color;
} Quad;

typedef struct canim_Circle {
    eShape shape;
    Vector2 center;
    float radius;
    Color color;
} Circle;

#endif //CANIM_SHAPES_H