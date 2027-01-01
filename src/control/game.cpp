#include "control/game.h"


Game::Game(const char* name, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error("Could not initialize SDL:" + std::string(SDL_GetError()));
    }
    window = SDL_CreateWindow(name, width, height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_INPUT_FOCUS);
    if (!window) {
        throw std::runtime_error("Error creating game window:" + std::string(SDL_GetError()));
    }

    renderer.init(window, &camera);
    stc = new StrategicController(&renderer, &camera);
    state = stc;
}

Game::~Game() {
    renderer.shutdown();
    SDL_DestroyWindow(window);

    delete stc;

    SDL_Quit();
}


int Game::run() {
    SDL_Event event;
    const Uint64 frequency = SDL_GetPerformanceFrequency();
    // TODO fps 

    /* ==== Game Loop Here ==== */
    while (!stop) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                end();
                break;
            }

            state->handleEvent(event);
        }
        state->input(SDL_GetKeyboardState(NULL));
        //state->step();

        /* == Drawing == */
        renderer.draw();

        tick ++;
    }

    return 0;
}

void Game::end() {
    stop = true;
}