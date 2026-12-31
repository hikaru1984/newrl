#ifndef SCENE_HPP
#define SCENE_HPP

#include <SDL2/SDL_render.h>
#include <vector>
#include "SDL_stdinc.h"
#include "config.hpp"
#include "cell.hpp"
#include "object.hpp"
#include "point.hpp"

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
        void addCharacters();
        void addSurface(cell_t& cell, int index, SDL_Color c);
        void drawFill(const cell_t& cell);
        void drawSurface(const surface_t& s);
        void drawBoundary(const surface_t& s);
        void drawBoundary(const cell_t& cell);
        void drawEdges(const SDL_FPoint a[NO_EDGES], const SDL_FPoint b[NO_EDGES], SDL_Color c, line_style_t line, opacity_t opacity);
    public:
        Scene(int screen_w, int screen_h);
        object_t* characters[NO_CHARACTERS];
        cell_t* at(const point_t p);
        bool inside(const point_t p);
        Uint8 setWallColor(point_t p, int index, SDL_Color c);
        Uint8 setFloorColor(point_t p, SDL_Color c);
        Uint8 setBoundary(point_t p, line_style_t line, opacity_t opacity);
        Uint8 setCellBoundary(point_t p, line_style_t line, opacity_t line_opacity);
        Uint8 setCellFillColor(point_t p, SDL_Color c);
        Uint8 setCellFillColor(point_t p, SDL_Color c, opacity_t opacity);
        Uint8 move(object_t* object, const point_t dest);
        void draw();
    };

}

#endif
