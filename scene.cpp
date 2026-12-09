#include "scene.hpp"
#include "debug.hpp"
#include "config.hpp"
#include "cell.hpp"

namespace newrl {

    SDL_FPoint projection(const point_t& p, SDL_FPoint screen_origin) {
        return { screen_origin.x + static_cast<float>(p.x + p.y),
                 screen_origin.y + static_cast<float>(p.x - p.y) / 2.0f
                                 - static_cast<float>(p.z) };
    }

    void corners(const surface_t& s, point_t r[4]) {
        const point_t p = s.origin;
        r[0] = p;
        switch (s.orientation) {
            case ORIENTATION_HORIZONTAL:
                r[1] = {p.x + s.l1, p.y, p.z};
                r[2] = {p.x + s.l1, p.y + s.l2, p.z};
                r[3] = {p.x, p.y + s.l2, p.z};
                break;
            case ORIENTATION_VERTICAL_X:
                r[1] = {p.x + s.l1, p.y, p.z};
                r[2] = {p.x + s.l1, p.y, p.z + s.l2};
                r[3] = {p.x, p.y, p.z + s.l2};
                break;
            case ORIENTATION_VERTICAL_Y:
                r[1] = {p.x, p.y + s.l1, p.z};
                r[2] = {p.x, p.y + s.l1, p.z + s.l2};
                r[3] = {p.x, p.y, p.z + s.l2};
                break;
            default:
                r[1] = r[2] = r[3] = p;
                break;
        }
    }

    void Scene::addSurface(cell_t& cell, int index, SDL_Color c) {
        const int x = cell.origin.x * cell.w;
        const int y = cell.origin.y * cell.w;
        const int z = cell.origin.z * cell.h;
        switch (index) {
            case 0:
                cell.walls[index] = std::make_unique<surface_t>(x, y, z, ORIENTATION_HORIZONTAL);
                break;
            case 1:
                cell.walls[index] = std::make_unique<surface_t>(x, y, z, ORIENTATION_VERTICAL_Y);
                break;
            case 2:
                cell.walls[index] = std::make_unique<surface_t>(x, y + cell.w, z, ORIENTATION_VERTICAL_X);
                break;
            case 3:
                cell.walls[index] = std::make_unique<surface_t>(x, y, z + cell.h, ORIENTATION_HORIZONTAL);
                break;
            case 4:
                cell.walls[index] = std::make_unique<surface_t>(x, y, z, ORIENTATION_VERTICAL_X);
                break;
            case 5:
                cell.walls[index] = std::make_unique<surface_t>(x + cell.w, y, z, ORIENTATION_VERTICAL_Y);
                break;
            default:
                return;
        }
        cell.walls[index]->c = c;
    }

    void Scene::drawSurface(const surface_t& surface) const {
        point_t space[4];
        corners(surface, space);
        SDL_FPoint pts[5];
        for (size_t i = 0; i < 4; ++i)
            pts[i] = projection(space[i], screen_origin);
        pts[4] = pts[0];

        SDL_Vertex v[4];
        for (size_t i = 0; i < 4; ++i)
            v[i] = { pts[i], surface.c, {0.0f, 0.0f} };
        const int index[6] = {0, 1, 2, 0, 2, 3};
        SDL_RenderGeometry(ren, nullptr, v, 4, index, 6);

        if (surface.orientation != ORIENTATION_HORIZONTAL)
            return;
        SDL_SetRenderDrawColor(ren,
                COLOR_DEFAULT_GREY.r,
                COLOR_DEFAULT_GREY.g,
                COLOR_DEFAULT_GREY.b,
                COLOR_DEFAULT_GREY.a);
        SDL_RenderDrawLinesF(ren, pts, 5);
    }

    Scene::Scene(int screen_w, int screen_h) {
        cells.reserve(size_x * size_y * size_z);
        for (int x = 0; x < size_x; ++x)
            for (int y = 0; y < size_y; ++y)
                for (int z = 0; z < size_z; ++z)
                    cells.emplace_back(x, y, z);

        for (auto& cell : cells) {
            if (cell.origin.z == 0)
                addSurface(cell, 0, cell.floor_color);
            if (cell.origin.x == 0)
                addSurface(cell, 1, COLOR_DEFAULT_WALL_L);
            if (cell.origin.y == size_y - 1)
                addSurface(cell, 2, COLOR_DEFAULT_WALL_R);
        }

        const float room_w = static_cast<float>((size_x + size_y) * CELL_DEFAULT_W);
        const float above  = size_y * CELL_DEFAULT_W / 2.0f + size_z * CELL_DEFAULT_H - SCREEN_MARGIN_V;
        const float below  = size_x * CELL_DEFAULT_W / 2.0f;
        screen_origin = { (screen_w - room_w) / 2.0f,
                          (screen_h - (above + below)) / 2.0f + above };
    }

    cell_t* Scene::at(int x, int y, int z) {
        if (x < 0 || x >= size_x || y < 0 || y >= size_y || z < 0 || z >= size_z)
            return nullptr;
        return &cells[(x * size_y + y) * size_z + z];
    }

    const cell_t* Scene::at(int x, int y, int z) const {
        if (x < 0 || x >= size_x || y < 0 || y >= size_y || z < 0 || z >= size_z)
            return nullptr;
        return &cells[(x * size_y + y) * size_z + z];
    }

    bool Scene::setFloorColor(int x, int y, int z, SDL_Color c) {
        cell_t* cell = at(x, y, z);
        if (!cell)
            return false;
        cell->floor_color = c;
        if (cell->walls[0])
            cell->walls[0]->c = c;
        return true;
    }

    void Scene::draw() const {
        if (!ren) return;
        for (int x = 0; x < size_x; ++x)
            for (int y = size_y - 1; y >= 0; --y)
                for (int z = 0; z < size_z; ++z) {
                    const cell_t* cell = at(x, y, z);
                    for (int i : DRAW_ORDER)
                        if (cell->walls[i]) drawSurface(*cell->walls[i]);
                }
    }
}
