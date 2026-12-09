#include "cell.hpp"
#include "SDL2/SDL_pixels.h"
#include <vector>
#include <memory>

namespace newrl {

    Surface::Surface(int x, int y, int z, orientation_t orientation) :
        origin({x, y, z}),
        orientation(orientation),
        material(MATERIAL_DEFAULT_NONE),
        c(COLOR_DEFAULT_NONE) {
            if(orientation == ORIENTATION_HORIZONTAL) {
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_W;
            } else { 
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_H;
            }
        };

    Cell::Cell(int x, int y, int z) :
        origin({x, y, z}),
        w(CELL_DEFAULT_W), h(CELL_DEFAULT_H) {
        walls.push_back(std::make_shared<surface_t>(origin.x, origin.y, origin.z, ORIENTATION_HORIZONTAL));
        walls.push_back(std::make_shared<surface_t>(origin.x + CELL_DEFAULT_W, origin.y, origin.z, ORIENTATION_VERTICAL_Y));
        walls.push_back(std::make_shared<surface_t>(origin.x, origin.y, origin.z + CELL_DEFAULT_H, ORIENTATION_HORIZONTAL));
        walls.push_back(std::make_shared<surface_t>(origin.x, origin.y + CELL_DEFAULT_W, origin.z, ORIENTATION_VERTICAL_X));
        walls.push_back(std::make_shared<surface_t>(origin.x, origin.y, origin.z, ORIENTATION_VERTICAL_X));
        walls.push_back(std::make_shared<surface_t>(origin.x, origin.y, origin.z, ORIENTATION_VERTICAL_Y));
    };
}
