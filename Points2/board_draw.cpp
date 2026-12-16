#include "board_draw.hpp"

bool Board_draw::is_side(int code, int pl) {
    bool res = false;
    if (pl == 1) {
        res = (code == 1 || code == 4 || code == 5);
    } else {
        res = (code == 2 || code == 3 || code == 6);
    }
    return res;
}

bool Board_draw::is_inside_area(int code, int pl) {
    bool res = false;
    if (pl == 1) {
        res = (code == 4 || code == 5);
    } else {
        res = (code == 3 || code == 6);
    }
    return res;
}

Board_draw::Board_draw(const Field& f, sf::FloatRect area): origin(0.f, 0.f), step_of_grid(1.f), w(f.get_w()), h(f.get_h()) {
    step_of_grid = area.size.x / w;
    if (area.size.y / h < step_of_grid) {
        step_of_grid = area.size.y / h;
    }
    origin = sf::Vector2f(area.position.x + (area.size.x - step_of_grid * w) / 2.f + step_of_grid / 2.f,area.position.y + (area.size.y - step_of_grid * h) / 2.f + step_of_grid / 2.f);
}

sf::Vector2f Board_draw::node_to_pixel(int x, int y) const{
    return sf::Vector2f(origin.x + x * step_of_grid, origin.y + y * step_of_grid);
}

sf::Vector2i Board_draw::pixel_to_node(sf::Vector2f vect) const{
    const int x = static_cast<int>((vect.x - origin.x + step_of_grid / 2.f) / step_of_grid);
    const int y = static_cast<int>((vect.y - origin.y + step_of_grid / 2.f) / step_of_grid);
    return sf::Vector2i(x, y);
}

void Board_draw::draw(sf::RenderWindow& window, const Field& f) const {
    const sf::Color red(230, 20, 0);
    const sf::Color blue(0, 20, 230);
    //рисуем закрашенные области

    sf::ConvexShape piece;
    for (int pl = 1; pl <= 2; pl++) {
        sf::Color c = red;
        if (pl == 2) {
            c = blue;
        }
        c.a = 50;
        piece.setFillColor(c);
        for (int y = 0; y < h - 1; y++) {
            for (int x = 0; x < w - 1; x++) {
                const int cx[4] = {x, x + 1, x + 1, x};
                const int cy[4] = {y, y, y + 1, y + 1};
                int counter = 0;
                int in = 0;
                int missing = -1;
                for (int k = 0; k < 4; k++) {
                    const int code = f.get_own(cx[k], cy[k]);
                    if (is_side(code, pl)) {
                        counter++;
                        if (is_inside_area(code, pl)) {
                            in = 1;
                        }
                    }
                    else {
                        missing = k;
                    }
                }
                if (in == 1 && counter >= 3) {
                    piece.setPointCount(counter);
                    int n = 0;
                    for (int k = 0; k < 4; k++) {
                        if (k != missing) {
                            piece.setPoint(n, node_to_pixel(cx[k], cy[k]));
                            n++;
                        }
                    }
                    window.draw(piece);
                }
            }
        }
    }


    sf::RectangleShape line;
    line.setFillColor(sf::Color(0, 0, 0));
    line.setSize({1.f, step_of_grid * (h - 1)});
    for (int x = 0; x < w; x++) {
        line.setPosition({node_to_pixel(x, 0).x, origin.y});
        window.draw(line);
    }
    line.setSize({step_of_grid * (w - 1), 1.f});
    for (int y = 0; y < h; y++) {
        line.setPosition({origin.x, node_to_pixel(0, y).y});
        window.draw(line);
    }

    float rad = step_of_grid * 0.2;
    sf::CircleShape dot(rad);
    dot.setOrigin({rad, rad});
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            const int code = f.get_own(x, y);
            if (code >= 1 && code <= 4) {
                sf::Color c = red;
                if (code == 2) {
                    c = blue;
                }
                if (code == 3) {
                    c = red;
                    c.a = 40;
                }
                if (code == 4){
                    c = blue;
                    c.a = 40;
                }
                dot.setFillColor(c);
                dot.setPosition(node_to_pixel(x, y));
                window.draw(dot);
            }
        }
    }
}