#pragma once
#include <SFML/Graphics.hpp>

class Button {
private:
    sf::RectangleShape rect;
    sf::Text label;
public:
    Button(const sf::Font& font, float x, float y, float w, float h, const char* text);
    void set_y(float y1);

    bool contains(sf::Vector2f p) const;
    void draw(sf::RenderWindow& window);
};