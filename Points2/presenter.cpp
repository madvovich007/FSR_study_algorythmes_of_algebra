#include "presenter.hpp"
#include "button.hpp"
#include "board_draw.hpp"
#include "game.hpp"
#include "players.hpp"
#include "Errors.hpp"
#include <iostream>

void Presenter::draw_text(const char* st, float x, float y, int size, sf::Color c) {
    sf::Text t(font, st, size);
    t.setFillColor(c);
    t.setPosition({x, y});
    window.draw(t);
}

void Presenter::made_line(char * s1, const char * s2, int n) {
    int i = 0;
    while (s2[i] != '\0') {
        s1[i] = s2[i];
        i++;
    }
    char digit[20];
    int k = 0;
    if (n == 0) {
        k = 1;
        digit[0] = '0';
    }
    while (n > 0) {
        digit[k] = static_cast<char>('0' + n % 10);
        k++;
        n /= 10;
    }
    while (k > 0) {
        k--;
        s1[i] = digit[k];
        i++;
    }
    s1[i] = '\0';
}

void Presenter::draw_panel(Game & game) {
    char line[67];
    const sf::Color red(220, 30, 30);
    const sf::Color blue(30, 0, 225);
    const sf::Color black(0, 0, 0);
    const int red_points = game.points(1);
    const int blue_points = game.points(2);

    draw_text("Score", 40.f, 40.f, 67, black);

    made_line(line, "Red: ", red_points);
    draw_text(line, 40.f, 120.f, 40, red);
    made_line(line, "Blue: ", blue_points);
    draw_text(line, 40.f, 180.f, 40, blue);

    if (!game.is_over()) {
        if (game.get_curr()->get_id() == 1) {
            draw_text("Red's turn", 40.f, 300.f, 36, red);
        }
        else {
            draw_text("Blue's turn", 40.f, 300.f, 36, blue);
        }
    }
    else {
        draw_text("Game over", 40.f, 300.f, 40, black);
        if (red_points > blue_points) {
            draw_text("Red wins", 40.f, 360.f, 36, red);
        }
        else if (blue_points > red_points) {
            draw_text("Blue wins", 40.f, 360.f, 36, blue);
        }
        else {
            draw_text("Draw", 40.f, 360.f, 36, black);
        }
        draw_text("Esc - exit", 40.f, 440.f, 28, sf::Color(120, 120, 120));
        draw_text("Enter - restart", 40.f, 440.f, 28, sf::Color(120, 120, 120));
    }
}

Presenter::Presenter(): window(sf::VideoMode({width, height}), "Points"), click_sound(click) {
    window.setFramerateLimit(120);
    if (!font.openFromFile("C:/Windows/Fonts/cour.ttf")){
        throw Errors("не удалось загрузить шрифт");
    }
    if (!click.loadFromFile("assets/click.wav")) {
        throw Errors("не удалось загрузить assets/click.wav");
    }
    click_sound.setBuffer(click);
    click_sound.setVolume(100.f);

    if (!music.openFromFile("assets/soundtrack1.ogg")) {
        throw Errors("не удалось загрузить assets/music.ogg");
    }
    music.setLooping(true);
    music.setVolume(10.f);
    music.play();
}

void Presenter::report(const Errors& e) {
    std::cout << e.get_msg() << "\n";
}

Settings Presenter::choose_strategy() {
    const char* mode_names[3] = {"Human - Computer", "Computer - Computer", "Human - Human"};
    const Mode modes[3] = {Mode::human_comp, Mode::comp_comp, Mode::human_human};
    const char* str_names[3] = {"Random", "Agressive", "Future_vision"};
    const float col[3] = {160.f, 710.f, 1260.f};

    Button mode_btn[3] = {Button(font, col[0], 200.f, 500.f, 80.f, mode_names[0]),
                          Button(font, col[1], 200.f, 500.f, 80.f, mode_names[1]),
                          Button(font, col[2], 200.f, 500.f, 80.f, mode_names[2])};
    Button red_btn[3] = {Button(font, col[0], 400.f, 500.f, 80.f, str_names[0]),
                         Button(font, col[1], 400.f, 500.f, 80.f, str_names[1]),
                         Button(font, col[2], 400.f, 500.f, 80.f, str_names[2])};
    Button blue_btn[3] = {Button(font, col[0], 600.f, 500.f, 80.f, str_names[0]),
                          Button(font, col[1], 600.f, 500.f, 80.f, str_names[1]),
                          Button(font, col[2], 600.f, 500.f, 80.f, str_names[2])};
    Button start(font, 710.f, 920.f, 500.f, 90.f, "Start");

    Button smaller(font, 1000.f, 740.f, 80.f, 80.f, "-");
    Button bigger(font, 1240.f, 740.f, 80.f, 80.f, "+");
    const char* size_msg = nullptr;
    char line[20];

    const sf::Color black(0, 0, 0);
    int chosen = 0;
    while (chosen == 0) {
        while (const std::optional<sf::Event> e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) {
                throw quit_err();
            }
            if (const sf::Event::KeyPressed* key = e->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    throw quit_err();
                }
            }
            if (const sf::Event::MouseButtonPressed* click = e->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f p = window.mapPixelToCoords(click->position);
                    int hit = 0;
                    for (int i = 0; i < 3; i++) {
                        if (mode_btn[i].contains(p)) {
                            settings.set_mode(modes[i]);
                            hit = 1;
                        }
                        if (settings.red_is_comp() && red_btn[i].contains(p)) {
                            settings.set_str1(i);
                            hit = 1;
                        }
                        if (settings.blue_is_comp() && blue_btn[i].contains(p)) {
                            settings.set_str2(i);
                            hit = 1;
                        }
                    }
                    if (start.contains(p)) {
                        chosen = 1;
                        hit = 1;
                    }
                    int step = 0;
                    if (smaller.contains(p)) {
                        step = -1;
                        hit = 1;
                    }
                    if (bigger.contains(p)) {
                        step = 1;
                        hit = 1;
                    }
                    if (step != 0) {
                        try {
                            settings.set_size(settings.get_size() + step);
                            size_msg = nullptr;
                        }
                        catch (const size_err& err) {
                            size_msg = err.get_msg();
                        }
                    }
                    if (hit == 1) {
                        click_sound.play();
                    }
                }
            }
        }

        window.clear(sf::Color(240, 240, 240));
        draw_text("Game mode", 160.f, 140.f, 40, black);
        for (int i = 0; i < 3; i++) {
            mode_btn[i].draw(window);
        }
        if (settings.red_is_comp() && settings.blue_is_comp()) {
            draw_text("Red's strategy (Computer)", 160.f, 340.f, 40, black);
            for (int i = 0; i < 3; i++) {
                red_btn[i].draw(window);
            }
            draw_text("Blue's strategy (Computer)", 160.f, 540.f, 40, black);
            for (int i = 0; i < 3; i++) {
                blue_btn[i].set_y(600.f);
                blue_btn[i].draw(window);
            }
        }
        else {
            if (settings.red_is_comp()) {
                draw_text("Red's strategy (Computer)", 160.f, 340.f, 40, black);
                for (int i = 0; i < 3; i++) {
                    red_btn[i].draw(window);
                }
            }
            if (settings.blue_is_comp()) {
                draw_text("Blue's strategy (Computer)", 160.f, 340.f, 40, black);
                for (int i = 0; i < 3; i++) {
                    blue_btn[i].set_y(400.f);
                    blue_btn[i].draw(window);
                }
            }
        }

        int mode_index = 0;
        for (int i = 0; i < 3; i++) {
            if (settings.get_mode() == modes[i]) {
                mode_index = i;
            }
        }
        draw_text("Mode:", 160.f, 740.f, 30, black);
        draw_text(mode_names[mode_index], 400.f, 740.f, 30, black);
        if (settings.red_is_comp() && settings.blue_is_comp()) {
            draw_text("Blue:", 160.f, 840.f, 30, black);
            draw_text(str_names[settings.get_str2()], 400.f, 840.f, 30, black);
            draw_text("Red:", 160.f, 790.f, 30, black);
            draw_text(str_names[settings.get_str1()], 400.f, 790.f, 30, black);
        }
        else {
            if (settings.red_is_comp()) {
                draw_text("Red:", 160.f, 790.f, 30, black);
                draw_text(str_names[settings.get_str1()], 400.f, 790.f, 30, black);
            }
            if (settings.blue_is_comp()) {
                draw_text("Blue:", 160.f, 790.f, 30, black);
                draw_text(str_names[settings.get_str2()], 400.f, 790.f, 30, black);
            }
        }

        draw_text("Field size (from 5 to 40)", 1000.f, 690.f, 30, black);
        smaller.draw(window);
        bigger.draw(window);
        made_line(line, "", settings.get_size());
        draw_text(line, 1135.f, 755.f, 40, black);
        if (size_msg != nullptr) {
            draw_text(size_msg, 1000.f, 840.f, 26, sf::Color(200, 0, 0));
        }
        start.draw(window);
        window.display();
    }
    return settings;
}

bool Presenter::play(Game& game) {
    Board_draw board(game.get_field(), sf::FloatRect({0.f, 0.f}, {width * 1.f, height * 1.f}));
    sf::Clock clock;
    int runnung_flag = 1;
    bool restart = false;
    while (runnung_flag) {
        while (const std::optional<sf::Event> e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) {
                runnung_flag = 0;
            }
            if (const sf::Event::KeyPressed* key = e->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    runnung_flag = 0;
                }
                if (key->code == sf::Keyboard::Key::Enter && game.is_over()) {
                    restart = true;
                    runnung_flag = 0;
                }
            }
            if (const sf::Event::MouseButtonPressed* click = e->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left && !game.get_curr()->is_comp()) {
                    const sf::Vector2f p = window.mapPixelToCoords(click->position);
                    const sf::Vector2i node = board.pixel_to_node(p);
                    try {
                        game.make_move(node.x, node.y);
                        click_sound.play();
                    }
                    catch (const Errors& err) {
                        std::cout << err.get_msg() << std::endl;
                    }
                }
            }
        }
        if (!game.is_over() && game.get_curr()->is_comp() && clock.getElapsedTime().asSeconds() > 0.3f) {
            try {
                game.computer_move();
            }
            catch (const Errors& err) {
                std::cout << err.get_msg() << '\n';
            }
            clock.restart();
        }
        window.clear(sf::Color(240, 240, 240));
        board.draw(window, game.get_field());
        draw_panel(game);
        window.display();
    }
   return restart;
}