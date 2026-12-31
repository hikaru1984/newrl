#include "scene.hpp"
#include "debug.hpp"
#include "config.hpp"
#include "cell.hpp"
#include "object.hpp"
#include "point.hpp"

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
        cell.walls[index]->color = c;
    }

    void Scene::drawFill(const cell_t& cell) {
        if (cell.fill_color.a == OPACITY_NONE)
            return;
        const int x = cell.origin.x * cell.w;
        const int y = cell.origin.y * cell.w;
        const int z = cell.origin.z * cell.h;
        const int x1 = x + cell.w, y1 = y + cell.w, z1 = z + cell.h;
        const point_t space[] = {{x, y, z}, {x1, y, z}, {x1, y1, z}, {x1, y1, z1}, {x, y1, z1}, {x, y, z1}};
        const int index[] = {0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5};
        SDL_Vertex v[NO_TRIANGLES];
        for (size_t i = 0; i < NO_TRIANGLES; ++i)
            v[i] = { projection(space[i], screen_origin), cell.fill_color, {0.0f, 0.0f} };
        SDL_RenderGeometry(ren, nullptr, v, NO_TRIANGLES, index, 12);
    }

    void Scene::drawSurface(const surface_t& surface) {
        if (surface.color.a == OPACITY_NONE)
            return;
        point_t space[NO_EDGES];
        corners(surface, space);
        SDL_FPoint pts[NO_EDGES];
        for(size_t i = 0; i < NO_EDGES; ++i)
            pts[i] = projection(space[i], screen_origin);

        SDL_Vertex v[NO_EDGES];
        for(size_t i = 0; i < NO_EDGES; ++i)
            v[i] = { pts[i], surface.color, {0.0f, 0.0f} };
        const int index[6] = {0, 1, 2, 0, 2, 3};
        SDL_RenderGeometry(ren, nullptr, v, NO_EDGES, index, 6);
    }

    void Scene::drawBoundary(const surface_t& surface) {
        if(surface.line == LINE_NONE)
            return;
        point_t space[NO_EDGES];
        corners(surface, space);
        SDL_FPoint pts[5];
        for(size_t i = 0; i < NO_EDGES; ++i)
            pts[i] = projection(space[i], screen_origin);
        pts[NO_EDGES] = pts[0];
        drawEdges(pts, pts + 1, surface.color, surface.line, surface.line_opacity);
    }

    void Scene::drawBoundary(const cell_t& cell) {
        if(cell.line == LINE_NONE)
            return;
        const int x = cell.origin.x * cell.w;
        const int y = cell.origin.y * cell.w;
        const int z = cell.origin.z * cell.h;
        const point_t space[NO_EDGES] = {{x, y, z}, {x + cell.w, y, z}, {x + cell.w, y + cell.w, z}, {x, y + cell.w, z}};
        SDL_FPoint base[NO_EDGES], top[NO_EDGES + 1];
        for(size_t i = 0; i < NO_EDGES; ++i) {
            base[i] = projection(space[i], screen_origin);
            top[i] = {base[i].x, base[i].y - static_cast<float>(cell.h)};
        }
        top[NO_EDGES] = top[0];
        drawEdges(base, top, COLOR_ANTHRACITE, cell.line, cell.line_opacity);
        drawEdges(top, top + 1, COLOR_ANTHRACITE, cell.line, cell.line_opacity);
    }

    void Scene::drawEdges(const SDL_FPoint a[NO_EDGES], const SDL_FPoint b[NO_EDGES], SDL_Color c, line_style_t line, opacity_t opacity) {
        SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, opacity);
        switch (line) {
            case LINE_SOLID:
                for(size_t i = 0; i < NO_EDGES; ++i)
                    SDL_RenderDrawLineF(ren, a[i].x, a[i].y, b[i].x, b[i].y);
                break;
            case LINE_DASHED:
                for(size_t i = 0; i < NO_EDGES; ++i) {
                    const float dest_x = (b[i].x - a[i].x) / LINE_DASH_PARTS;
                    const float dest_y = (b[i].y - a[i].y) / LINE_DASH_PARTS;
                    for(int j = 0; j < LINE_DASH_PARTS; j += 2)
                        SDL_RenderDrawLineF(ren, a[i].x + dest_x * j, a[i].y + dest_y * j,
                                a[i].x + dest_x * (j + 1), a[i].y + dest_y * (j + 1));
                }
                break;
            case LINE_DOTTED: {
                SDL_FPoint dots[(NO_EDGES) * LINE_DOT_PARTS];
                for(size_t i = 0; i < NO_EDGES; ++i) {
                    const float dest_x = (b[i].x - a[i].x) / LINE_DOT_PARTS;
                    const float dest_y = (b[i].y - a[i].y) / LINE_DOT_PARTS;
                    for(int j = 0; j < LINE_DOT_PARTS; ++j)
                        dots[i * LINE_DOT_PARTS + j] = { a[i].x + dest_x * j, a[i].y + dest_y * j };
                }
                SDL_RenderDrawPointsF(ren, dots, (NO_EDGES) * LINE_DOT_PARTS);
                break;
            }
            default:
                break;
        }
    }

    Scene::Scene(int screen_w, int screen_h) {
        addCharacters();

        cells.reserve(size_x * size_y * size_z);
        for(int x = 0; x < size_x; ++x)
            for(int y = 0; y < size_y; ++y)
                for(int z = 0; z < size_z; ++z)
                    cells.emplace_back(x, y, z);

        for(auto& cell : cells) {
            if(cell.origin.z == 0)
                addSurface(cell, 0, cell.floor_color);
            if(cell.origin.x == 0)
                addSurface(cell, 1, COLOR_DEFAULT_WALL_L);
            if(cell.origin.y == size_y - 1)
                addSurface(cell, 2, COLOR_DEFAULT_WALL_R);
        }

        const float room_w = static_cast<float>((size_x + size_y) * CELL_DEFAULT_W);
        const float above  = size_y * CELL_DEFAULT_W / 2.0f + size_z * CELL_DEFAULT_H - SCREEN_MARGIN_V;
        const float below  = size_x * CELL_DEFAULT_W / 2.0f;
        screen_origin = { (screen_w - room_w) / 2.0f,
                          (screen_h - (above + below)) / 2.0f + above };
    }

    cell_t* Scene::at(const point_t p) {
        if(p.x < 0 || p.x >= size_x || p.y < 0 || p.y >= size_y || p.z < 0 || p.z >= size_z) {
            debug_print("incorrect point: " << p.x << ", " << p.y << ", " << p.z );
            return nullptr;
        }
        return &cells[(p.x * size_y + p.y) * size_z + p.z];
    }

    Uint8 Scene::setWallColor(point_t p, int index, SDL_Color c) {
        cell_t* cell = at(p);
        if(!cell) {
            debug_print("cell doesn't exist");
            return RESULT_ERR;
        }
        if(index < 0 || index > 5) {
            debug_print("out of bonds");
            return RESULT_ERR;
        }
        if(cell->walls[index])
            cell->walls[index]->color = c;
        return RESULT_OK;
    }

    Uint8 Scene::setFloorColor(point_t p, SDL_Color c) {
        cell_t* cell = at(p);
        if(!cell) {
            debug_print("cell doesn't exist");
            return RESULT_ERR;
        }
        cell->floor_color = c;
        if(cell->walls[0])
            cell->walls[0]->color = c;
        return RESULT_OK;
    }

    Uint8 Scene::setBoundary(point_t p, line_style_t line, opacity_t line_opacity) {
        cell_t* cell = at(p);
        if(!cell || !cell->walls[0]) {
            debug_print("cell doesn't exist or doesn't have walls");
            return RESULT_ERR;
        }
        cell->walls[0]->line = line;
        cell->walls[0]->line_opacity = line_opacity;
        return RESULT_OK;
    }

    Uint8 Scene::setCellBoundary(point_t p, line_style_t line, opacity_t line_opacity) {
        cell_t* cell = at(p);
        if(!cell) {
            debug_print("cell doesn't exist");
            return RESULT_ERR;
        }
        cell->line = line;
        cell->line_opacity = line_opacity;
        return RESULT_OK;
    }

    Uint8 Scene::setCellFillColor(point_t p, SDL_Color c) {
        cell_t* cell = at(p);
        if(!cell) {
            debug_print("cell doesn't exist");
            return RESULT_ERR;
        }
        for(int i : DRAW_ORDER_FRONT) {
            if(c.a == OPACITY_NONE)
                cell->walls[i].reset();
            else if(!cell->walls[i])
                addSurface(*cell, i, COLOR_DEFAULT_NONE);
        }
        cell->fill_color = c;
        return RESULT_OK;
    }

    Uint8 Scene::setCellFillColor(point_t p, SDL_Color c, opacity_t opacity) {
        cell_t* cell = at(p);
        if(!cell) {
            debug_print("cell doesn't exist");
            return RESULT_ERR;
        }
        for(int i : DRAW_ORDER_FRONT) {
            if(opacity == OPACITY_NONE)
                cell->walls[i].reset();
            else if(!cell->walls[i])
                addSurface(*cell, i, COLOR_DEFAULT_NONE);
        }
        cell->fill_color = {c.r, c.g, c.b, opacity};
        return RESULT_OK;
    }

    void Scene::draw() {
        if(!ren) return;
        for(int x = 0; x < size_x; ++x)
            for(int y = size_y - 1; y >= 0; --y)
                for(int z = 0; z < size_z; ++z) {
                    cell_t* cell = at({x, y, z});
                    for(int i : DRAW_ORDER_BACK)
                        if(cell->walls[i]) drawSurface(*cell->walls[i]);
                }
        for(int x = 0; x < size_x; ++x)
            for(int y = size_y - 1; y >= 0; --y)
                for(int z = 0; z < size_z; ++z) {
                    cell_t* cell = at({x, y, z});
                    if(cell->walls[0]) drawBoundary(*cell->walls[0]);
                    drawBoundary(*cell);
                    drawFill(*cell);
                    for(int i : DRAW_ORDER_FRONT)
                        if(cell->walls[i]) drawSurface((*cell->walls[i]));
                    for(int i : DRAW_ORDER_FRONT)
                        if(cell->walls[i]) drawBoundary((*cell->walls[i]));
                }
    }

    bool Scene::inside(const point_t p) {
        if(p.x < 0 || p.x >= size_x)
            return false;
        if(p.y < 0 || p.y >= size_y)
            return false;
        if(p.z < 0 || p.z >= size_z)
            return false;
        return true;
    }

    Uint8 Scene::move(object_t* object, const point_t dest) {
        debug_print("Scene::move");
        const point_t source = object->current_position;
        cell_t* source_cell = at(source);
        cell_t* destination_cell = at(dest);

        if(source_cell == nullptr) {
            debug_print("source_cell is nullptr");
            return RESULT_ERR;
        }

        if(destination_cell == nullptr) {
            debug_print("destination_cell is nullptr");
            return RESULT_ERR;
        }

        if(destination_cell == source_cell) {
            debug_print("source_cell == destination_cell");
            return RESULT_ERR;
        }

        if(destination_cell->object_count == CELL_MAX_OBJECTS) {
            debug_print("destination_cell's object list is full");
            return RESULT_ERR;
        }

        debug_print("for(int i = 0; i < source_cell->object_count; i++ )");
        for(int i = 0; i < source_cell->object_count; i++ ) {
            if(source_cell->objects[i] == object) {
                debug_print("if(source_cell->objects[i] == object)");
                source_cell->objects[i] = source_cell->objects[--source_cell->object_count];
                destination_cell->objects[destination_cell->object_count++] = object;
                object->current_position = dest;
                debug_print("object->current_position = {" << object->current_position.x << ", " << object->current_position.y << ", " << object->current_position.z << "}");
                object->previous_position = source;
                debug_print("object->current_position = {" << object->previous_position.x << ", " << object->previous_position.y << ", " << object->previous_position.z << "}");
            }
        }
        return RESULT_OK;
    }

    void Scene::addCharacters() {
        cell_t* character_cell = at({0,0,0});
        characters[0] = new Character("Vēϑr", {0,0,0}, {0,0,0}, COLOR_CELCRI);
        character_cell->addObject(characters[0]);

        character_cell = at({2,0,0});
        characters[0] = new Character("Ānā", {2,0,0}, {2,0,0}, COLOR_MALACHITE);
        character_cell->addObject(characters[1]);

        character_cell = at({4,0,0});
        characters[0] = new Character("Axša", {4,0,0}, {4,0,0}, COLOR_DARK_SANCTUARY);
        character_cell->addObject(characters[2]);

        character_cell = at({6,0,0});
        characters[0] = new Character("Modžϑa", {6,0,0}, {6,0,0}, COLOR_BRANDYWINE);
        character_cell->addObject(characters[3]);

        character_cell = at({8,0,0});
        characters[0] = new Character("Rahī", {8,0,0}, {8,0,0}, COLOR_BRONZE);
        character_cell->addObject(characters[4]);
    }
}
