#ifndef SCENE_HPP
#define SCENE_HPP

#include <SDL2/SDL_render.h>
#include <vector>
#include "cell.hpp"

namespace newrl {

    /* Draws 12x12x4 empty room */
    class Scene {
    public:
        static constexpr int size_x = 12;
        static constexpr int size_y = 12;
        static constexpr int size_z = 3;
        inline static SDL_Renderer* ren = nullptr;
    private:
        std::vector<cell_t> cells;
        SDL_FPoint screen_origin = {};
        void addSurface(cell_t& cell, int index, SDL_Color c);
        void drawSurface(const surface_t& s) const;
    public:
        Scene(int screen_w, int screen_h);
        cell_t* at(int x, int y, int z);
        const cell_t* at(int x, int y, int z) const;
        bool setFloorColor(int x, int y, int z, SDL_Color c);
        void draw() const;
    };

}

#endif
