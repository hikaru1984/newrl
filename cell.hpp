#ifndef CELL_HPP
#define CELL_HPP

#include <vector>
#include <memory>
#include <SDL2/SDL_pixels.h>
#include "config.hpp"
#include "point.hpp"
#include "object.hpp"

namespace newrl {

    typedef struct Material {
        SDL_Color c;
    } material_t;

    const material_t MATERIAL_DEFAULT_NONE = {COLOR_DEFAULT_NONE};
    const material_t MATERIAL_AIR = {COLOR_DEFAULT_NONE};

    typedef enum Orientation {
        ORIENTATION_NONE,
        ORIENTATION_HORIZONTAL,
        ORIENTATION_VERTICAL_X,
        ORIENTATION_VERTICAL_Y,
        ORIENTATION_DEFAULT = 255,
    } orientation_t;

    typedef enum LineStyle {
        LINE_NONE,
        LINE_SOLID,
        LINE_DASHED,
        LINE_DOTTED,
    } line_style_t;

    typedef enum Opacity : Uint8 {
        OPACITY_FULL = 255,
        OPACITY_HIGH = 204,
        OPACITY_HALF = 128,
    } opacity_t;

/*
 * The shape of a cell:
 *
 *                 +
 *                / \           l2:l1 is always 1:1 for horizontal tiles and 2:1 for vertical
 *               /   \          newly created surfaces are empty, having no material and color
 *              /     \         walls are indexed as follow:
 *             +\     /+        base - 0,
 *             | \   / |        further wall aligned with axis y - 1,
 *           l2|  \ /  |        further wall aligned with axis x - 2,
 *             |   +   |        top - 3,
 *    origin-> +   |   +        closer wall aligned with axis x - 4,
 *              \  |  /         closer wall aligned with axis y - 5,
 *             l1\ | /l2
 *                \|/
 *                 +
 *
 */

    typedef class Surface {
    public:
        int l1, l2;
        point_t origin;
        orientation_t orientation;
        SDL_Color c;
        material_t material;
        line_style_t line;
        opacity_t opacity;

        Surface(int x, int y, int z, orientation_t orientation);
    } surface_t;

    typedef class Cell {
    public:
        const int w, h;
        std::unique_ptr<surface_t> walls[6];
        point_t origin;
        SDL_Color floor_color;
        object_t* objects[CELL_MAX_OBJECTS];
        int object_count;
        line_style_t line;
        opacity_t opacity;

        Cell(int x, int y, int z);
    } cell_t;

}

#endif
