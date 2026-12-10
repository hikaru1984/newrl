#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <SDL2/SDL_pixels.h>

namespace newrl {

    enum Result : Uint8 {
        RESULT_ERR = 0,
        RESULT_OK = 255
    };

    const int SCREEN_H = 960;
    const int SCREEN_W = 1280;
    const int SCREEN_MARGIN_V = 160;

    const int CELL_DEFAULT_W = 40;
    const int CELL_DEFAULT_H = 80;
    const int CELL_MAX_OBJECTS = 512;

    const int LINE_DASH_PARTS = 7;
    const int LINE_DOT_PARTS = 8;

    static const int DRAW_ORDER[6] = {0, 1, 2, 4, 5, 3};

    const SDL_Color COLOR_DEFAULT_NONE = {0, 0, 0, 0};
    const SDL_Color COLOR_DEFAULT_GREY = {128, 128, 135, 255};
    const SDL_Color COLOR_DEFAULT_FLOOR = {108, 108, 114, 255};
    const SDL_Color COLOR_DEFAULT_WALL_L = {95, 95, 100, 255};
    const SDL_Color COLOR_DEFAULT_WALL_R = {102, 102, 107, 255};
    const SDL_Color COLOR_CELCRI = {0, 6, 77, 255};
    const SDL_Color COLOR_ANTHRACITE = {41, 49, 51, 255};
    const SDL_Color COLOR_BRANDYWINE = {77, 0, 6, 255};
    const SDL_Color COLOR_MALACHITE = {6, 77, 0, 255};
    const SDL_Color COLOR_BRONZE = {77, 71, 0, 255};
    const SDL_Color COLOR_DARK_SANCTUARY = {77, 0, 44, 255};

}

#endif
