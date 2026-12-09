#include "SDL2/SDL_pixels.h"
#include "config.hpp"
#include "debug.hpp"
#include "cell.hpp"

namespace newrl {

    Surface::Surface(int x, int y, int z, orientation_t orientation) :
        origin({x, y, z}),
        orientation(orientation),
        c(COLOR_DEFAULT_NONE),
        material(MATERIAL_DEFAULT_NONE),
        line(LINE_SOLID),
        opacity(OPACITY_FULL) {
            if(orientation == ORIENTATION_HORIZONTAL) {
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_W;
            } else { 
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_H;
            }
        };

    Cell::Cell(int x, int y, int z) :
        w(CELL_DEFAULT_W), h(CELL_DEFAULT_H),
        origin({x, y, z}),
        floor_color(COLOR_DEFAULT_FLOOR),
        objects{},
        object_count(0),
        line(LINE_NONE),
        opacity(OPACITY_FULL) {};

}
