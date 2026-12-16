#include "Errors.hpp"

Errors::Errors(const char* m): message(m){}
Errors::~Errors(){}

const char* Errors::get_msg() const {
    return message;
}

quit_err::quit_err(): Errors("The window is closed"){}

end_err::end_err(): Errors("The game is over"){}

move_err::move_err(const char* m, int x1, int y1): Errors(m), x(x1), y(y1){}

int move_err::get_x() const {
    return x;
}
int move_err::get_y() const {
    return y;
}

field_err::field_err(int x1, int y1): move_err("desired move off the board", x1, y1){}

game_over_err::game_over_err(int x1, int y1): move_err("the game has ended, you cant made move", x1, y1){}

locked_err::locked_err(int x1, int y1): move_err("node is locked", x1, y1){}

area_reserved_err::area_reserved_err(int x1, int y1): move_err("node in the captured area", x1, y1){}

Input_err::Input_err(const char* m): Errors(m){}

size_err::size_err(int size): Input_err("Incorrect field size"), size_of_field(size){}

int size_err::get_size() const {
    return size_of_field;
}

Incorrect_strategy_err::Incorrect_strategy_err(int in): Input_err("Incorrect strategy input"), input(in){}

int Incorrect_strategy_err::get_input() const {
    return input;
}