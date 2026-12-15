#pragma once
#include <iostream>

class Errors{
    const char* message;
public:
    Errors(const char* m);
    virtual ~Errors();

    const char* get_msg() const;
};

class quit_err: public Errors{
public:
    quit_err();
};

class end_err: public Errors{
public:
    end_err();
};

class move_err: public Errors{
    int x;
    int y;
public:
    move_err(const char* m, int x1, int y1);

    int get_x() const;
    int get_y() const;
};

class field_err: public move_err{
public:
    field_err(int x1, int y1);
};

class game_over_err: public move_err{
public:
    game_over_err(int x1, int y1);
};

class locked_err: public move_err{
public:
    locked_err(int x1, int y1);
};

class area_reserved_err: public move_err{
public:
    area_reserved_err(int x1, int y1);
};

class Input_err: public Errors{
public:
    Input_err(const char* m);
};

class size_err: public Input_err{
    int size_of_field;
public:
    size_err(int size);

    int get_size() const;
};

class Incorrect_strategy_err: public Input_err{
    int input;
public:
    Incorrect_strategy_err(int in);

    int get_input() const;
};
