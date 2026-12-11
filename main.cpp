#include "cell.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_scancode.h>
#include <SDL2/SDL_video.h>
#include <map>
#include <string>
#ifdef DEBUG
#include "debug.hpp"
#endif
#include "config.hpp"
#include "scene.hpp"

namespace newrl {

typedef enum Parameter {
    debug
} parameter_t;

typedef std::map<newrl::parameter_t, std::string> parameter_map_t;

int parseArguments(int argc, char** argv, newrl::parameter_map_t &parameters) {
    int array_size = 0;
    if(argc > 1) {
        for(int i = 0; i < argc; i++) {
            if(std::string_view(argv[i]) == "-d") {
                parameters.insert({debug, ""});
                ++array_size;
            }
        }
    }
    return array_size;
}

}

int main(int argc, char** argv) {
    newrl::parameter_map_t parameters;
    (void) parseArguments(argc, argv, parameters);

    if(SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return -1;
    }

    SDL_Window* win = SDL_CreateWindow(NEWRL_NAME, 
                                       SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED,
                                       SCREEN_W, SCREEN_H,
                                       SDL_WINDOW_OPENGL | SDL_WINDOW_BORDERLESS);
    if(!win) {
        std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    newrl::Scene::ren = SDL_CreateRenderer(win, -1,
            SDL_RENDERER_SOFTWARE | SDL_RENDERER_PRESENTVSYNC);
    if(!newrl::Scene::ren) {
        std::fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return -1;
    }
    SDL_SetRenderDrawBlendMode(newrl::Scene::ren, SDL_BLENDMODE_BLEND);

    int win_w = 0, win_h = 0;
    SDL_GetWindowSize(win, &win_w, &win_h);
    newrl::Scene scene(win_w, win_h);
    point_t current_pos = {newrl::Scene::size_x / 2, newrl::Scene::size_y / 2, 0};
    scene.setFloorColor(current_pos, newrl::COLOR_CELCRI);
    scene.setCellFillColor(current_pos, newrl::COLOR_MALACHITE, newrl::OPACITY_HALF);
    scene.setCellBoundary(current_pos, newrl::LINE_SOLID, newrl::OPACITY_FULL);

    SDL_Event e;

    bool run = true;
    while(run) {
        while(SDL_PollEvent(&e)) {
            switch(e.type) {
                case SDL_QUIT:
                    run = false;
                    break;
                case SDL_KEYDOWN: {
                    point_t new_pos = current_pos;
                    switch(e.key.keysym.scancode) {
                        case SDL_SCANCODE_Q:
                            run = false;
                            break;
                        case SDL_SCANCODE_W:
                        case SDL_SCANCODE_UP:
                            --new_pos.x;
                            break;
                        case SDL_SCANCODE_S:
                        case SDL_SCANCODE_DOWN:
                            ++new_pos.x;
                            break;
                        case SDL_SCANCODE_A:
                        case SDL_SCANCODE_LEFT:
                            --new_pos.y;
                            break;
                        case SDL_SCANCODE_D:
                        case SDL_SCANCODE_RIGHT:
                            ++new_pos.y;
                            break;
                        default:
                            break;
                    }
                    if(current_pos != new_pos && scene.setFloorColor(new_pos, newrl::COLOR_CELCRI)) {
                        scene.setCellFillColor(current_pos, newrl::COLOR_DEFAULT_NONE);
                        //scene.setFloorColor(current_pos, newrl::COLOR_DEFAULT_FLOOR);
                        scene.setCellFillColor(new_pos, newrl::COLOR_MALACHITE, newrl::OPACITY_HALF);
                        scene.setCellBoundary(new_pos, newrl::LINE_SOLID, newrl::OPACITY_FULL);
                        scene.setCellBoundary(current_pos, newrl::LINE_NONE, newrl::OPACITY_NONE);
                        current_pos = new_pos;
                    }
                    break;
                }
                default:
                    break;
            }
        }
        SDL_SetRenderDrawColor(newrl::Scene::ren, newrl::COLOR_DEFAULT_NONE.r,
                               newrl::COLOR_DEFAULT_NONE.g, newrl::COLOR_DEFAULT_NONE.b,
                               newrl::COLOR_DEFAULT_NONE.a);
        SDL_RenderClear(newrl::Scene::ren);
        scene.draw();
        SDL_RenderPresent(newrl::Scene::ren);
    }

    SDL_DestroyRenderer(newrl::Scene::ren);
    newrl::Scene::ren = nullptr;
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
