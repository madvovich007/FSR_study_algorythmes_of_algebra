#pragma once
class Strategy;
class Game;
enum class Mode{human_comp, comp_comp, human_human};

class Settings {
private:
    Mode mode;
    int str1;
    int str2;
    int size;
    static Strategy* make_strategy(int s);
public:
    Settings();
    int get_size() const;
    void set_size(int n);
    Mode get_mode() const;
    int get_str1() const;
    int get_str2() const;
    void set_mode(Mode m);
    void set_str1(int s);
    void set_str2(int s);
    bool red_is_comp() const;
    bool blue_is_comp() const;
    Game* create_game(int w, int h);
};