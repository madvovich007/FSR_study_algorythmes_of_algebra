#pragma once
#include <iostream>

class Move{
    int x;
    int y;
    int pl;
public:
    Move(int x1 = -1, int y1 = -1, int p = 0): x(x1), y(y1), pl(p){}

    int get_x() const {
        return x;
    }
    int get_y() const {
        return y;
    }
    int get_pl() const {
        return pl;
    }
};

class Field{
    int width;
    int high;
    int score[2];
    int** own;
    int free;

    bool inside(int x, int y) const;
    int try_capture(int x, int y, int pl, int** visited);
    void check(int pl);
public:
    Field(int w, int h);
    Field(const Field& f);
    ~Field();

    int get_w() const;
    int get_h() const;
    int get_own(int x, int y) const;
    bool can_place(int x, int y) const;
    bool full() const;
    void make_move(int x, int y, int pl);
    int* counter();
};
