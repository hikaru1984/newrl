#include "SDL2/SDL_pixels.h"
#include "config.hpp"
#include "debug.hpp"
#include "object.hpp"
#include "cell.hpp"

namespace newrl {

    Surface::Surface(int x, int y, int z, orientation_t orientation) :
        Material(MATERIAL_DEFAULT_NONE),
        origin({x, y, z}),
        orientation(orientation),
        color(COLOR_DEFAULT_NONE),
        line(LINE_SOLID),
        line_opacity(OPACITY_FULL) {
            if(orientation == ORIENTATION_HORIZONTAL) {
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_W;
            } else {
                l1 = CELL_DEFAULT_W;
                l2 = CELL_DEFAULT_H;
            }
        };

    /* if successful, returns pointer to the added object,
     * if not, returns nullptr */
    object_t* Cell::addObject(object_t &object) {
        if(object_idx >= CELL_MAX_OBJECTS) {
            debug_print("maximum number of objects in the cell");
            return nullptr;
        }
        objects[object_idx] = &object;
        ++object_idx;
        return &object;
    }

    /* if successful, returns pointer to the last object on the list,
     * if not, returns nullptr */
    object_t* Cell::removeObject(object_t &object) {
        if(object_counter <= 0) {
            debug_print("no objects in the cell");
            return nullptr;
        }
        bool object_found = false;
        int del_idx = 0;
        for(int i = 0; i < object_idx; i++){
            if(objects[i] == &object) {
                del_idx = i;
                object_found = true;
            }
        }
        if(!object_found)  {
            debug_print("object not on the list");
            return nullptr;
        }
        //rework this
        while(objects[del_idx+1] != nullptr) {
            if(del_idx+1 <= CELL_MAX_OBJECTS)
                objects[del_idx] = objects[del_idx+1];
            else
                objects[del_idx] = nullptr;
            ++del_idx;
        }
        for(int i = del_idx; i < object_idx; i++){
        }
        --object_counter;
        return objects[del_idx];
    }

    Cell::Cell(int x, int y, int z) :
        Material(MATERIAL_DEFAULT_NONE),
        object_idx(0),
        object_counter(0),
        w(CELL_DEFAULT_W), h(CELL_DEFAULT_H),
        origin({x, y, z}),
        floor_color(COLOR_DEFAULT_FLOOR),
        objects{},
        line(LINE_NONE),
        line_opacity(OPACITY_FULL),
        fill_color(COLOR_DEFAULT_NONE) {};

}
