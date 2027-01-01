#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <iostream>
#include "control/controller.h"
#include "control/renderer.h"


class Game {
public:
    Game(const char* name, int width, int height);
    ~Game();
    void draw();
    int run();
    void end();
private:
    SDL_Window *window = NULL;

    Renderer renderer;
    Camera camera;
    Controller *state = NULL;
    StrategicController *stc = NULL;
    TextController *txc = NULL;
    CombatController *cbt = NULL;
    bool stop = false;
    Uint64 tick = 0;

};

#endif