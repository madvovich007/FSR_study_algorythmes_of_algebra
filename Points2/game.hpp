#pragma once
#include "field.hpp"

class Player;
class Game{
    Field field;
    Player* Pl1;
    Player* Pl2;
    Player* curr;
    Move last;

    void finish_move(int x, int y);
public:
    Game(int w, int h, Player* p1, Player* p2);
    ~Game();

    void make_move(int x, int y);
    Move computer_move();
    bool is_over() const;
    Player* get_curr() const;
    int points(int id);
    Move last_move() const;
    const Field& get_field();
};
