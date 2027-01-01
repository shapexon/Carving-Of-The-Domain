#ifndef STRAT_CONTROLLER_H
#define STRAT_CONTROLLER_H
#include "models/nation.h"
#include "world-generator/map.h"
#include <vector>
#include <SDL3/SDL_events.h>
#include "control/renderer.h"
#include "world-generator/loader.h"

class Game;


class Controller {
private:
    Renderer *renderer;
public:
    virtual void draw() = 0;
    virtual void step() = 0;
    virtual void handleEvent(const SDL_Event &event) = 0;
    virtual void input(const bool *keys) = 0;
};


class StrategicController : public Controller {
private:
    std::vector<Nation> nationList;
    Map map;
    Renderer *renderer;
    Camera *camera;


public:
    StrategicController(Renderer *renderer, Camera *camera);
    void draw() override;
    void step() override;
    void handleEvent(const SDL_Event &event) override;
    void input(const bool *keys) override;
};


class CombatController : public Controller {
private:
    Renderer *renderer;

public:
    void draw() override;
    void step() override;
    void handleEvent(const SDL_Event &event) override;
    void input(const bool *keys) override;
};

class TextController : public Controller {
private:
    Renderer *renderer;

public:
    void draw() override;
    void step() override;
    void handleEvent(const SDL_Event &event) override;
    void input(const bool *keys) override;
};

#endif