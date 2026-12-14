#ifndef CANIM_APP_H
#define CANIM_APP_H
#include "scene.h"

typedef struct canim_App {
    int scr_width, scr_height;
    const char* title;
    SceneManager scene_manager;
} App;

App* AppInit(void);
void AppLoop(App* app);
void AppLoopUpdate(App* app);
void AppLoopDraw(App* app);
void AppClose(const App* app);

#endif //CANIM_APP_H