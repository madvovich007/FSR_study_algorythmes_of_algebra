#include "strategies.hpp"
#include "players.hpp"

Player::Player(const char* n, int i): name(n), id(i){}
Player::~Player(){}

int Player::get_id() const {
    return id;
}
const char* Player::get_name() const {
    return name;
}

Human::Human(const char* n, int i): Player(n, i){}

bool Human::is_comp() const {
    return false;
}

Computer::Computer(const char* n, int i, Strategy* s): Player(n, i), strategy(s){}
Computer::~Computer(){
    delete strategy;
}
bool Computer::is_comp() const {
    return true;
}
Move Computer::make_move(Field& f){
    return strategy->choose(f, this);
}