#include "strategies.hpp"
#include "players.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>

Strategy::~Strategy(){}

Random::Random(){
    std::srand(std::time(nullptr));
}

Move Random::choose(Field& field, Player* Pl){
    Move res;
    int count = 0;
    for (int y = 0; y < field.get_h(); y++) {
        for (int x = 0; x < field.get_w(); x++) {
            if (field.can_place(x, y)) {
                count++;
            }
        }
    }
    if (count > 0) {
        int k = std::rand() % count;
        int found = 0;
        for (int y = 0; y < field.get_h() && !found; y++) {
            for (int x = 0; x < field.get_w() && !found; x++) {
                if (field.can_place(x, y)) {
                    if (k == 0) {
                        res = Move(x, y, Pl->get_id());
                        found = 1;
                    }
                    else {
                        k--;
                    }
                }
            }
        }
    }
    return res;
}











int agressive::capture_gain(Field& f, int x, int y, int pl){
    Field copy(f);
    int before = copy.counter()[pl - 1];
    copy.make_move(x, y, pl);
    int after = copy.counter()[pl - 1];
    return after - before;
}
int agressive::attack(Field& f, int x, int y, int pl){
    int enemy = 0;
    int mine = 0;
    int res = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int nx = x + dx;
            int ny = y + dy;
            if ((dx != 0 || dy != 0) && nx >= 0 && nx < f.get_w() && ny >= 0 && ny < f.get_h()) {
                if (f.get_own(nx, ny) == 3 - pl) {
                    enemy++;
                } else if (f.get_own(nx, ny) == pl) {
                    mine++;
                }
            }
        }
    }
    if (enemy > 0) {
        res = enemy * 10 + mine;
    }
    return res;
}
agressive::agressive(){}

Move agressive::choose(Field& field, Player* Pl){
    Move res;
    int pl = Pl->get_id();
    int best_gain = -1;
    int best_att = -1;
    int best_dist = 1000000;
    int cx = field.get_w() / 2;
    int cy = field.get_h() / 2;
    for (int y = 0; y < field.get_h(); y++) {
        for (int x = 0; x < field.get_w(); x++) {
            if (field.can_place(x, y)) {
                int gain = capture_gain(field, x, y, pl);
                int att = attack(field, x, y, pl);
                int dist = std::abs(x - cx) + std::abs(y - cy);
                if (gain > best_gain || (gain == best_gain && att > best_att) || (gain == best_gain && att == best_att && dist < best_dist)) {
                    best_gain = gain;
                    best_att = att;
                    best_dist = dist;
                    res = Move(x, y, pl);
                }
            }
        }
    }
    return res;
}






bool future_vision::near_points(Field& f, int x, int y) const {
    bool near = false;
    for (int dy = -1; dy <= 1 && !near; dy++) {
        for (int dx = -1; dx <= 1 && !near; dx++) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < f.get_w() && ny >= 0 && ny < f.get_h()) {
                int code = f.get_own(nx, ny);
                if (code >= 1 && code <= 4) {
                    near = true;
                }
            }
        }
    }
    return near;
}
int future_vision::pressure(Field& f, int pl){
    int res = 0;
    for (int y = 0; y < f.get_h(); y++) {
        for (int x = 0; x < f.get_w(); x++) {
            if (f.get_own(x, y) == 3 - pl) {
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx >= 0 && nx < f.get_w() && ny >= 0 && ny < f.get_h() && f.get_own(nx, ny) == pl) {
                            res++;
                        }
                    }
                }
            }
        }
    }
    return res;
}
int future_vision::evaluate(Field& f, int pl){
    int* s = f.counter();
    int alive = 0;
    for (int y = 0; y < f.get_h(); y++) {
        for (int x = 0; x < f.get_w(); x++) {
            if (f.get_own(x, y) == pl) {
                alive++;
            }
            else if (f.get_own(x, y) == 3 - pl) {
                alive--;
            }
        }
    }
    return (s[pl - 1] - s[3 - pl - 1]) * 100 + alive * 3 + pressure(f, pl) - pressure(f, 3 - pl);
}
int future_vision::worst_reply(Field& f, int pl){
    int worst = 1000000;
    int any = 0;
    for (int y = 0; y < f.get_h(); y++) {
        for (int x = 0; x < f.get_w(); x++) {
            if (f.can_place(x, y) && near_points(f, x, y)) {
                any = 1;
                Field copy(f);
                copy.make_move(x, y, 3 - pl);
                copy.counter();
                int v = evaluate(copy, pl);
                if (v < worst) {
                    worst = v;
                }
            }
        }
    }
    if (any == 0) {
        worst = evaluate(f, pl);
    }
    return worst;
}
future_vision::future_vision(){}

Move future_vision::choose(Field& field, Player* Pl){
    Move res;
    int pl = Pl->get_id();
    int best = -1000000;
    int best_dist = 1000000;
    int cx = field.get_w() / 2;
    int cy = field.get_h() / 2;
    int found = 0;
    for (int y = 0; y < field.get_h(); y++) {
        for (int x = 0; x < field.get_w(); x++) {
            if (field.can_place(x, y) && near_points(field, x, y)) {
                Field copy(field);
                copy.make_move(x, y, pl);
                copy.counter();
                int value = worst_reply(copy, pl);
                int dist = std::abs(x - cx) + std::abs(y - cy);
                if (value > best || (value == best && dist < best_dist)) {
                    best = value;
                    best_dist = dist;
                    res = Move(x, y, pl);
                    found = 1;
                }
            }
        }
    }
    if (found == 0) {
        for (int y = 0; y < field.get_h(); y++) {
            for (int x = 0; x < field.get_w(); x++) {
                int dist = std::abs(x - cx) + std::abs(y - cy);
                if (field.can_place(x, y) && dist < best_dist) {
                    best_dist = dist;
                    res = Move(x, y, pl);
                }
            }
        }
    }
    return res;
}