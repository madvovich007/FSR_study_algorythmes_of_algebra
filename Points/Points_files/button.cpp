#include "button.hpp"

Button::Button(const sf::Font& font, float x, float y, float w, float h, const char* text): rect({w, h}), label(font, "", 30) {
    const char* end = text;
    while (*end != '\0') {
        end++;
    }
    label.setString(sf::String::fromUtf8(text, end));
    label.setFillColor(sf::Color(0, 0, 0));
    rect.setPosition({x, y});
    rect.setFillColor(sf::Color(255, 255, 255));
    const sf::FloatRect b = label.getLocalBounds();
    label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    label.setPosition({x + w / 2.f, y + h / 2.f});
}

void Button::set_y(float y1) {
    const sf::Vector2f pos = rect.getPosition();
    const sf::Vector2f size = rect.getSize();
    rect.setPosition({pos.x, y1});
    label.setPosition({pos.x + size.x / 2.f, y1 + size.y / 2.f});
}

bool Button::contains(sf::Vector2f p) const {
    return rect.getGlobalBounds().contains(p);
}

void Button::draw(sf::RenderWindow& window){
    window.draw(rect);
    window.draw(label);
}