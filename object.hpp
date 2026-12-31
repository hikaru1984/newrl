#ifndef OBJECT_HPP
#define OBJECT_HPP

#include <SDL2/SDL_pixels.h>
#include <string>
#include "point.hpp"

namespace newrl {

    typedef class Object {
    public:
        std::string name = "";
        point_t previous_position;
        point_t current_position;
        SDL_Color c;
    } object_t;

    class Creature : public Object {};

    class Character : public Creature {};

    class Item : public Object {};

    class Obstacle : public Object {};
}

#endif
