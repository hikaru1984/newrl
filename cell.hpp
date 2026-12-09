#ifndef CELL_HPP
#define CELL_HPP

#include <vector>
#include <memory>
#include <SDL2/SDL_pixels.h>

#define CELL_DEFAULT_W 40
#define CELL_DEFAULT_H 80

namespace newrl {

    const SDL_Color COLOR_DEFAULT_NONE = {0, 0, 0, 0};
    const SDL_Color COLOR_DEFAULT_BLACK = {0, 0, 0, 255};
    const SDL_Color COLOR_DEFAULT_GREY = {128, 128, 135, 255};
    const SDL_Color COLOR_DEFAULT_FLOOR = {128, 128, 135, 200};
    const SDL_Color COLOR_DEFAULT_WALL = {128, 128, 135, 128};

    typedef struct Material {
        SDL_Color c;
    } material_t;

    const material_t MATERIAL_DEFAULT_NONE = {COLOR_DEFAULT_NONE};
    const material_t MATERIAL_AIR = {COLOR_DEFAULT_NONE};

    typedef struct Point {
        int x,y,z;
    } point_t;

    typedef enum {
        ORIENTATION_NONE,
        ORIENTATION_HORIZONTAL,
        ORIENTATION_VERTICAL_X,
        ORIENTATION_VERTICAL_Y,
        ORIENTATION_DEFAULT = 255,
    } orientation_t;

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
        Surface(int x, int y, int z, orientation_t orientation);
    } surface_t;

    typedef class Cell {
    public:
        const int w, h;
        std::vector<std::shared_ptr<surface_t>> walls;
        point_t origin;
        Cell(int x, int y, int z);
    } cell_t;

}

#endif
