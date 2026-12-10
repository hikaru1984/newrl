#ifndef POINT_HPP
#define POINT_HPP

typedef struct Point {
    int x,y,z;
    constexpr bool operator==(const Point&) const = default;
} point_t;

#endif
