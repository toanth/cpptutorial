/*! \file circle.cpp
 * \brief implement the circle exercise in chapter 2.1
 */

#include <iostream>
#include <string>
using namespace std::literals;

// taken from the example in chapter 2.1
struct Point {
    int x;
    int y;
};

// overload the to_string function to easily print Points
std::string to_string(Point p) {
    return "Point("s + std::to_string(p.x) + ","s + std::to_string(p.y) + ")"s;
}

// as with functions, order is important
enum class PlacementPossibilities { INSIDE, ON_EDGE, OUTSIDE };

// overload the to_string function to easily print PlacementPossibilities
std::string to_string(PlacementPossibilities p) {
    if (p == PlacementPossibilities::INSIDE)
        return "inside"s;
    else if (p == PlacementPossibilities::ON_EDGE)
        return "on edge"s;
    else
        return "outside"s;
}

// just a helper function to make code more readable
int square(int x) {
    return x * x;
}

struct Circle {
    // use an inner Point
    Point center;
    int radius;

    PlacementPossibilities where_is_point(Point p) {
        // euclidian distance is sqrt((center - p).x^2 + (center - p).y^2)
        // so decide where sqrt(center - p) is relative to radius
        // avoid square roots by using square of radius

        auto difference {Point {center.x - p.x, center.y - p.y}};

        auto length_squared = square(difference.x) + square(difference.y);
        if (length_squared < square(radius))
            return PlacementPossibilities::INSIDE;
        else if (length_squared == square(radius))
            return PlacementPossibilities::ON_EDGE;
        else
            return PlacementPossibilities::OUTSIDE;
    }
};


int main() {
    // use radius 5 because 3^2 + 4^2 == 5^2
    auto center {Circle {Point {1, 1}, 5}};

    auto inside {Point {2, 2}};
    auto on_edge {Point {4, 5}};
    auto outside {Point {42, -1}};

    std::cout << to_string(inside) + " is "s + to_string(center.where_is_point(inside)) << std::endl
              << to_string(on_edge) + " is "s + to_string(center.where_is_point(on_edge)) << std::endl
              << to_string(outside) + " is "s + to_string(center.where_is_point(outside)) << std::endl;

    return 0;
}