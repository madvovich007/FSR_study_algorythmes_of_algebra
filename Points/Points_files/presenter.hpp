#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "settings.hpp"

class Game;
class Errors;

class Presenter {
private:
    sf::RenderWindow window;
    sf::Font font;
    static const int width = 1920;
    static const int height = 1080;
    Settings settings;
    sf::Music music;
    sf::SoundBuffer click;
    sf::Sound click_sound;

    void draw_text(const char* st, float x, float y, int size, sf::Color c, bool b = false);
    static void made_line(char * s1, const char * s2, int n);
    void draw_panel(Game & game);
public:
    Presenter();

    static void report(const Errors& e);
    Settings choose_strategy();
    void play(Game& game);
};