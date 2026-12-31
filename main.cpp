#include "SDL_stdinc.h"
#include "cell.hpp"
#include "object.hpp"
#include "point.hpp"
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

    /* TODO: use Scene::move function to change the characters position */
    for(int i = 0; i < NO_CHARACTERS; i++) {
        debug_print(scene.characters[i]->name);
        scene.setFloorColor(scene.characters[i]->current_position, scene.characters[i]->c);
        scene.setCellFillColor(scene.characters[i]->current_position, scene.characters[i]->c, newrl::OPACITY_HIGH);
        scene.setCellBoundary(scene.characters[i]->current_position, newrl::LINE_DASHED, newrl::OPACITY_HIGH);
    }
    static int character_index = 0;
    auto selected_character = scene.characters[0];

    SDL_Event e;

    bool run = true;
    while(run) {
        while(SDL_PollEvent(&e)) {
            switch(e.type) {
                case SDL_QUIT:
                    run = false;
                    break;
                case SDL_KEYDOWN: {
                    switch(e.key.keysym.scancode) {
                        case SDL_SCANCODE_Q:
                            run = false;
                            break;
                        case SDL_SCANCODE_TAB:
                            if(character_index >= 4) character_index = 0;
                            if(character_index < 0)
                                debug_print("something wrong with character index");
                            selected_character = scene.characters[character_index++];
                            break;
                        case SDL_SCANCODE_W:
                        case SDL_SCANCODE_UP:
                            static const point_t new_pos_up =
                                {selected_character->current_position.x - 1,
                                 selected_character->current_position.y,
                                 selected_character->current_position.z};
                            if(scene.inside(new_pos_up))
                                scene.move(selected_character, new_pos_up);
                            break;
                        case SDL_SCANCODE_S:
                        case SDL_SCANCODE_DOWN:
                            static const point_t new_pos_down =
                                {selected_character->current_position.x + 1,
                                 selected_character->current_position.y,
                                 selected_character->current_position.z};
                            if(scene.inside(new_pos_down))
                                scene.move(selected_character, new_pos_down);
                            break;
                        case SDL_SCANCODE_A:
                        case SDL_SCANCODE_LEFT:
                            static const point_t new_pos_left =
                                {selected_character->current_position.x,
                                 selected_character->current_position.y - 1,
                                 selected_character->current_position.z};
                            if(scene.inside(new_pos_left))
                                scene.move(selected_character, new_pos_left);
                            break;
                        case SDL_SCANCODE_D:
                        case SDL_SCANCODE_RIGHT:
                            static const point_t new_pos_right =
                                {selected_character->current_position.x,
                                 selected_character->current_position.y + 1,
                                 selected_character->current_position.z};
                            if(scene.inside(new_pos_right))
                                scene.move(selected_character, new_pos_right);
                            break;
                        default:
                            break;
                    }
                }
                default:
                    break;
            }
        }
        for(int i = 0; i < NO_CHARACTERS; i++) {
            newrl::object_t* character;
            character = scene.characters[i];
            if(character->previous_position != character->current_position) {
                if(scene.setFloorColor(character->current_position, character->c)) {
                    scene.setCellFillColor(character->current_position, character->c);
                    scene.setCellFillColor(character->current_position, character->c, newrl::OPACITY_HIGH);
                    scene.setCellBoundary(character->current_position, newrl::LINE_DASHED, newrl::OPACITY_HIGH);
                    scene.setFloorColor(character->previous_position, newrl::COLOR_DEFAULT_FLOOR);
                    scene.setCellFillColor(character->previous_position, newrl::COLOR_DEFAULT_NONE, newrl::OPACITY_NONE);
                    scene.setCellBoundary(character->previous_position, newrl::LINE_NONE, newrl::OPACITY_NONE);
                }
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
