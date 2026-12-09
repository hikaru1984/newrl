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

    void Scene::drawSurface(const surface_t& surface) {
        point_t space[4];
        corners(surface, space);
        SDL_FPoint pts[4];
        for (size_t i = 0; i < 4; ++i)
            pts[i] = projection(space[i], screen_origin);

        SDL_Vertex v[4];
        for (size_t i = 0; i < 4; ++i)
            v[i] = { pts[i], surface.c, {0.0f, 0.0f} };
        const int index[6] = {0, 1, 2, 0, 2, 3};
        SDL_RenderGeometry(ren, nullptr, v, 4, index, 6);
    }

    void Scene::drawBoundary(const surface_t& surface) {
        if (surface.orientation != ORIENTATION_HORIZONTAL || surface.line == LINE_NONE)
            return;
        point_t space[4];
        corners(surface, space);
        SDL_FPoint pts[5];
        for (size_t i = 0; i < 4; ++i)
            pts[i] = projection(space[i], screen_origin);
        pts[4] = pts[0];
        drawEdges(pts, pts + 1, COLOR_DEFAULT_GREY, surface.line, surface.opacity);
    }

    void Scene::drawBoundary(const cell_t& cell) {
        if (cell.line == LINE_NONE)
            return;
        const int x = cell.origin.x * cell.w;
        const int y = cell.origin.y * cell.w;
        const int z = cell.origin.z * cell.h;
        const point_t space[4] = {{x, y, z}, {x + cell.w, y, z}, {x + cell.w, y + cell.w, z}, {x, y + cell.w, z}};
        SDL_FPoint base[4], top[5];
        for (size_t i = 0; i < 4; ++i) {
            base[i] = projection(space[i], screen_origin);
            top[i] = {base[i].x, base[i].y - static_cast<float>(cell.h)};
        }
        top[4] = top[0];
        drawEdges(base, top, COLOR_ANTHRACITE, cell.line, cell.opacity);
        drawEdges(top, top + 1, COLOR_ANTHRACITE, cell.line, cell.opacity);
    }

    void Scene::drawEdges(const SDL_FPoint a[4], const SDL_FPoint b[4], SDL_Color c, line_style_t line, opacity_t opacity) {
        SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, opacity);
        switch (line) {
            case LINE_SOLID:
                for (size_t i = 0; i < 4; ++i)
                    SDL_RenderDrawLineF(ren, a[i].x, a[i].y, b[i].x, b[i].y);
                break;
            case LINE_DASHED:
                for (size_t i = 0; i < 4; ++i) {
                    const float dx = (b[i].x - a[i].x) / LINE_DASH_PARTS;
                    const float dy = (b[i].y - a[i].y) / LINE_DASH_PARTS;
                    for (int j = 0; j < LINE_DASH_PARTS; j += 2)
                        SDL_RenderDrawLineF(ren, a[i].x + dx * j, a[i].y + dy * j,
                                a[i].x + dx * (j + 1), a[i].y + dy * (j + 1));
                }
                break;
            case LINE_DOTTED: {
                SDL_FPoint dots[4 * LINE_DOT_PARTS];
                for (size_t i = 0; i < 4; ++i) {
                    const float dx = (b[i].x - a[i].x) / LINE_DOT_PARTS;
                    const float dy = (b[i].y - a[i].y) / LINE_DOT_PARTS;
                    for (int j = 0; j < LINE_DOT_PARTS; ++j)
                        dots[i * LINE_DOT_PARTS + j] = { a[i].x + dx * j, a[i].y + dy * j };
                }
                SDL_RenderDrawPointsF(ren, dots, 4 * LINE_DOT_PARTS);
                break;
            }
            default:
                break;
        }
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

    bool Scene::setFloorColor(int x, int y, int z, SDL_Color c) {
        cell_t* cell = at(x, y, z);
        if (!cell)
            return false;
        cell->floor_color = c;
        if (cell->walls[0])
            cell->walls[0]->c = c;
        return true;
    }

    bool Scene::setBoundary(int x, int y, int z, line_style_t line, opacity_t opacity) {
        cell_t* cell = at(x, y, z);
        if (!cell || !cell->walls[0])
            return false;
        cell->walls[0]->line = line;
        cell->walls[0]->opacity = opacity;
        return true;
    }

    bool Scene::setCellBoundary(int x, int y, int z, line_style_t line, opacity_t opacity) {
        cell_t* cell = at(x, y, z);
        if (!cell)
            return false;
        cell->line = line;
        cell->opacity = opacity;
        return true;
    }

    void Scene::draw() {
        if (!ren) return;
        for (int x = 0; x < size_x; ++x)
            for (int y = size_y - 1; y >= 0; --y)
                for (int z = 0; z < size_z; ++z) {
                    cell_t* cell = at(x, y, z);
                    for (int i : DRAW_ORDER)
                        if (cell->walls[i]) drawSurface(*cell->walls[i]);
                }
        for (int x = 0; x < size_x; ++x)
            for (int y = size_y - 1; y >= 0; --y)
                for (int z = 0; z < size_z; ++z) {
                    cell_t* cell = at(x, y, z);
                    if (cell->walls[0]) drawBoundary(*cell->walls[0]);
                    drawBoundary(*cell);
                }
    }
}
