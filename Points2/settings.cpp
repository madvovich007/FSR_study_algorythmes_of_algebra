#include "settings.hpp"
#include "Errors.hpp"
#include "game.hpp"
#include "players.hpp"
#include "strategies.hpp"

Strategy* Settings::make_strategy(int s) {
    Strategy* res = nullptr;
    if (s == 0) {
        res = new Random();
    }
    else if (s == 1) {
        res = new agressive();
    }
    else if (s == 2) {
        res = new future_vision();
    }
    else {
        throw Incorrect_strategy_err(s);
    }
    return res;
}

Settings::Settings(): mode(Mode::human_comp), str1(0), str2(1), size(10) {}

int Settings::get_size() const {
    return size;
}

void Settings::set_size(int n) {
    if (n < 5 || n > 40) {
        throw size_err(n);
    }
    size = n;
}

Mode Settings::get_mode() const {
    return mode;
}

int Settings::get_str1() const {
    return str1;
}

int Settings::get_str2() const {
    return str2;
}

void Settings::set_mode(Mode m) {
    mode = m;
}

void Settings::set_str1(int s) {
    if (s < 0 || s > 2) {
        throw Incorrect_strategy_err(s);
    }
    str1 = s;
}

void Settings::set_str2(int s) {
    if (s < 0 || s > 2) {
        throw Incorrect_strategy_err(s);
    }
    str2 = s;
}

bool Settings::red_is_comp() const {
    return mode == Mode::comp_comp;
}

bool Settings::blue_is_comp() const {
    return mode != Mode::human_human;
}

Game* Settings::create_game(int w, int h) {
    Player * pl1 = nullptr;
    Player * pl2 = nullptr;
    if (red_is_comp()) {
        pl1 = new Computer("Computer 1", 1, make_strategy(str1));
    }
    else {
        pl1 = new Human("Player 1", 1);
    }
    if (blue_is_comp()) {
        pl2 = new Computer("Computer 2", 2, make_strategy(str2));
    }
    else {
        pl2 = new Human("Player 2", 2);
    }
    return new Game(w, h, pl1, pl2);
}
