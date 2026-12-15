#include "Errors.hpp"

Errors::Errors(const char* m): message(m){}
Errors::~Errors(){}

const char* Errors::get_msg() const {
    return message;
}

quit_err::quit_err(): Errors("окно закрыто"){}

end_err::end_err(): Errors("игра закончилась"){}

move_err::move_err(const char* m, int x1, int y1): Errors(m), x(x1), y(y1){}

int move_err::get_x() const {
    return x;
}
int move_err::get_y() const {
    return y;
}

field_err::field_err(int x1, int y1): move_err("желаемый ход вне поля", x1, y1){}

game_over_err::game_over_err(int x1, int y1): move_err("игра закончилась, ход сделать нельзя", x1, y1){}

locked_err::locked_err(int x1, int y1): move_err("узел занят", x1, y1){}

area_reserved_err::area_reserved_err(int x1, int y1): move_err("узел в захваченной области", x1, y1){}

Input_err::Input_err(const char* m): Errors(m){}

size_err::size_err(int size): Input_err("недопустимый размер поля"), size_of_field(size){}

int size_err::get_size() const {
    return size_of_field;
}

Incorrect_strategy_err::Incorrect_strategy_err(int in): Input_err("некорректный ввод стратегии"), input(in){}

int Incorrect_strategy_err::get_input() const {
    return input;
}