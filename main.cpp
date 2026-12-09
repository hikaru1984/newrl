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

    SDL_Window* win = SDL_CreateWindow("newrl", 
                                       SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED,
                                       newrl::SCREEN_W, newrl::SCREEN_H,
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
    int cx = newrl::Scene::size_x / 2, cy = newrl::Scene::size_y / 2;
    scene.setFloorColor(cx, cy, 0, newrl::COLOR_CELCRI);
    scene.setCellBoundary(cx, cy, 0, newrl::LINE_DOTTED, newrl::OPACITY_HALF);

    SDL_Event e;

    bool run = true;
    while(run) {
        while(SDL_PollEvent(&e)) {
            switch(e.type) {
                case SDL_QUIT:
                    run = false;
                    break;
                case SDL_KEYDOWN: {
                    int nx = cx, ny = cy;
                    switch(e.key.keysym.scancode) {
                        case SDL_SCANCODE_Q:
                            run = false;
                            break;
                        case SDL_SCANCODE_W:
                        case SDL_SCANCODE_UP:
                            --nx;
                            break;
                        case SDL_SCANCODE_S:
                        case SDL_SCANCODE_DOWN:
                            ++nx;
                            break;
                        case SDL_SCANCODE_A:
                        case SDL_SCANCODE_LEFT:
                            --ny;
                            break;
                        case SDL_SCANCODE_D:
                        case SDL_SCANCODE_RIGHT:
                            ++ny;
                            break;
                        default:
                            break;
                    }
                    if((nx != cx || ny != cy) && scene.setFloorColor(nx, ny, 0, newrl::COLOR_CELCRI)) {
                        scene.setFloorColor(cx, cy, 0, newrl::COLOR_DEFAULT_FLOOR);
                        scene.setCellBoundary(nx, ny, 0, newrl::LINE_DOTTED, newrl::OPACITY_HALF);
                        scene.setCellBoundary(cx, cy, 0, newrl::LINE_NONE, newrl::OPACITY_FULL);
                        cx = nx;
                        cy = ny;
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
