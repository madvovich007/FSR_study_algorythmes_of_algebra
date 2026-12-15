#pragma once
#include "field.hpp"

class Strategy;

class Player{
protected:
    const char* name;
    int id;
public:
    Player(const char* n, int i);
    virtual ~Player();

    virtual bool is_comp() const = 0;

    int get_id() const;
    const char* get_name() const;
};

class Human: public Player{
public:
    Human(const char* n, int i);

    bool is_comp() const override;
};

class Computer: public Player{
    Strategy* strategy;
public:
    Computer(const char* n, int i, Strategy* s);
    ~Computer();

    bool is_comp() const override;
    Move make_move(Field& f);
};