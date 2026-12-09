#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <map>
#include <string>
#ifdef DEBUG
#include <iostream>
#endif

namespace newrl_debug {
    void print(const std::string d) {
#ifdef DEBUG
        std::cout <<  __FILE__ << ": " << __LINE__ << " " << __func__ << "(): " << d << std::endl;
#else
        (void) d;
#endif
    }
}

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
                                       1280, 960,
                                       SDL_WINDOW_OPENGL | SDL_WINDOW_BORDERLESS);
    if(!win) {
        newrl_debug::print("SDL Error: " + std::string(SDL_GetError()));
        return -1;
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1,
            SDL_RENDERER_SOFTWARE | SDL_RENDERER_PRESENTVSYNC);

    SDL_Event e;

    bool run = true;
    while(run) {
        SDL_PollEvent(&e);
        switch(e.type) {
            case SDL_QUIT:
                run = false;
                break;
            case SDL_KEYDOWN:
                if(e.key.keysym.scancode == SDL_SCANCODE_Q) {
                    run = false;
                }
                break;
            default:
                break;
        }
        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
