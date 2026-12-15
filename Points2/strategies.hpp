#pragma once

#include "field.hpp"

class Player;

class Strategy{
public:
    virtual ~Strategy();
    virtual Move choose(Field& field, Player* Pl) = 0;
};

class Random: public Strategy{
public:
    Random();

    Move choose(Field& field, Player* Pl) override;
};

class agressive: public Strategy{
    int capture_gain(Field& f, int x, int y, int pl);
    int attack(Field& f, int x, int y, int pl);
public:
    agressive();

    Move choose(Field& field, Player* Pl) override;
};

class future_vision: public Strategy{
    bool near_points(Field& f, int x, int y) const;
    int pressure(Field& f, int pl);
    int evaluate(Field& f, int pl);
    int worst_reply(Field& f, int pl);
public:
    future_vision();

    Move choose(Field& field, Player* Pl) override;
};

