#include "game.hpp"
#include "Errors.hpp"
#include "players.hpp"

void Game::finish_move(int x, int y){
    last = Move(x, y, curr->get_id());
    field.counter();
    if (curr == Pl1) {
        curr = Pl2;
    } else {
        curr = Pl1;
    }
}

Game::Game(int w, int h, Player* p1, Player* p2): field(w, h), Pl1(p1), Pl2(p2), curr(p1), last(){}

Game::~Game(){
    delete Pl1;
    delete Pl2;
}

void Game::make_move(int x, int y){
    if (field.full()) {
        throw game_over_err(x, y);
    }
    else if (curr->is_comp()) {
        throw Errors("сейчас ходит компьютер");
    }
    else {
        field.make_move(x, y, curr->get_id());
        finish_move(x, y);
    }
}

Move Game::computer_move(){
    Move m;
    if (field.full()) {
        throw end_err();
    }
    Computer* cp = dynamic_cast<Computer*>(curr);
    if (cp == nullptr) {
        throw Errors("сейчас ходит человек");
    } else {
        m = cp->make_move(field);
        field.make_move(m.get_x(), m.get_y(), curr->get_id());
        finish_move(m.get_x(), m.get_y());
    }
    return m;
}

bool Game::is_over() const {
    return field.full();
}

Player* Game::get_curr() const {
    return curr;
}

int Game::points(int id){
    return field.counter()[id - 1];
}

Move Game::last_move() const {
    return last;
}

Field& Game::get_field(){
    return field;
}