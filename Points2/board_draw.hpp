#pragma once
#include <SFML/Graphics.hpp>
#include "field.hpp"

class Board_draw {
private:
    sf::Vector2f origin;
    float step_of_grid;
    int w;
    int h;

    static bool is_side(int code, int pl);
    static bool is_inside_area(int code, int pl);
public:
    Board_draw(const Field& f, sf::FloatRect area);
    sf::Vector2f node_to_pixel(int x, int y) const;
    sf::Vector2i pixel_to_node(sf::Vector2f vect) const;
    void draw(sf::RenderWindow& window, const Field& f) const;
};
