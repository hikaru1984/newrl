#ifndef SCENE_HPP
#define SCENE_HPP

#include <SDL2/SDL_render.h>
#include <vector>
#include "cell.hpp"

namespace newrl {

    /* Draws 12x12x4 empty room */
    class Scene {
    public:
        static const int size_x = 12;
        static const int size_y = 12;
        static const int size_z = 3;
        inline static SDL_Renderer* ren = nullptr;
    private:
        std::vector<cell_t> cells;
        SDL_FPoint screen_origin = {};
        void addSurface(cell_t& cell, int index, SDL_Color c);
        void drawSurface(const surface_t& s);
        void drawBoundary(const surface_t& s);
        void drawBoundary(const cell_t& cell);
        void drawEdges(const SDL_FPoint a[4], const SDL_FPoint b[4], SDL_Color c, line_style_t line, opacity_t opacity);
    public:
        Scene(int screen_w, int screen_h);
        cell_t* at(int x, int y, int z);
        bool setFloorColor(int x, int y, int z, SDL_Color c);
        bool setBoundary(int x, int y, int z, line_style_t line, opacity_t opacity);
        bool setCellBoundary(int x, int y, int z, line_style_t line, opacity_t opacity);
        void draw();
    };

}

#endif
