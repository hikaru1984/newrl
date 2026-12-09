#include "SDL2/SDL_pixels.h"
#include "config.hpp"
#include <memory>
#include <vector>
#include "cell.hpp"

namespace newrl {

    Surface::Surface(int x, int y, int z, orientation_t orientation) :
        origin({x, y, z}),
        orientation(orientation),
        c(COLOR_DEFAULT_NONE),
        material(MATERIAL_DEFAULT_NONE) {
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
        origin({x, y, z}) {
        walls = std::vector<std::unique_ptr<surface_t>>(6);
        };

}
