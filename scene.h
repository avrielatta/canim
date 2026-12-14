#ifndef CANIM_SCENE_H
#define CANIM_SCENE_H

#define MAX_SCENES 256
#define MAX_SHAPES 256

typedef struct canim_Scene {
    int index;
    int shape_count;
    void* shapes[MAX_SHAPES];
} Scene;

typedef struct canim_SceneManager {
    int cur_index; // current scene index
    int scene_count;
    Scene scenes[MAX_SCENES];
} SceneManager;

#endif //CANIM_SCENE_H