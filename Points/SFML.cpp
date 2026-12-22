#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>

class Errors{
    const char* message;
public:
    Errors(const char* m): message(m){}
    virtual ~Errors(){}

    const char* get_msg() const {
        return message;
    }
};

class quit_err: public Errors{
public:
    quit_err(): Errors("The window is closed"){}
};

class end_err: public Errors{
public:
    end_err(): Errors("The game is over"){}
};

class move_err: public Errors{
    int x;
    int y;
public:
    move_err(const char* m, int x1, int y1): Errors(m), x(x1), y(y1){}

    int get_x() const {
        return x;
    }
    int get_y() const {
        return y;
    }
};

class field_err: public move_err{
public:
    field_err(int x1, int y1): move_err("desired move off the board", x1, y1){}
};

class game_over_err: public move_err{
public:
    game_over_err(int x1, int y1): move_err("the game has ended, you cant made move", x1, y1){}
};

class locked_err: public move_err{
public:
    locked_err(int x1, int y1): move_err("node is locked", x1, y1){}
};

class area_reserved_err: public move_err{
public:
    area_reserved_err(int x1, int y1): move_err("node in the captured area", x1, y1){}
};

class Input_err: public Errors{
public:
    Input_err(const char* m): Errors(m){}
};

class size_err: public Input_err{
    int size_of_field;
public:
    size_err(int size): Input_err("Incorrect field size"), size_of_field(size){}

    int get_size() const {
        return size_of_field;
    }
};

class Incorrect_strategy_err: public Input_err{
    int input;
public:
    Incorrect_strategy_err(int in): Input_err("Incorrect strategy input"), input(in){}

    int get_input() const {
        return input;
    }
};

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
private:
    int width;
    int high;
    int score[2];
    int** own;
    int free;

    bool inside(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < high;
    }
    int try_capture(int x, int y, int pl, int** visited){
        int* qx = new int[width * high];
        int* qy = new int[width * high];
        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};
        int head = 0;
        int tail = 0;
        int escaped = 0;
        int gained = 0;

        qx[tail] = x;
        qy[tail] = y;
        tail++;
        visited[y][x] = 1;
        while (head < tail) {
            int cx = qx[head];
            int cy = qy[head];
            head++;
            if (cx == 0 || cy == 0 || cx == width - 1 || cy == high - 1) {
                escaped = 1;
            }
            for (int k = 0; k < 4; k++) {
                int nx = cx + dx[k];
                int ny = cy + dy[k];
                if (inside(nx, ny) && visited[ny][nx] == 0 && own[ny][nx] != pl) {
                    visited[ny][nx] = 1;
                    qx[tail] = nx;
                    qy[tail] = ny;
                    tail++;
                }
            }
        }
        if (escaped == 0) {
            for (int i = 0; i < tail; i++) {
                int cx = qx[i];
                int cy = qy[i];
                if (own[cy][cx] == 3 - pl) {
                    own[cy][cx] = 3 - pl + 2;
                    gained++;
                }
                else if (own[cy][cx] == 0) {
                    own[cy][cx] = 4 + pl;
                    free--;
                }
                else if (own[cy][cx] == 4 + (3 - pl)) {
                    own[cy][cx] = 4 + pl;
                }
            }
        }
        delete[] qx;
        delete[] qy;
        return gained;
    }
    void check(int pl){
        int** visited = new int*[high];
        for (int y = 0; y < high; y++) {
            visited[y] = new int[width];
            for (int x = 0; x < width; x++) {
                visited[y][x] = 0;
            }
        }
        for (int y = 0; y < high; y++) {
            for (int x = 0; x < width; x++) {
                if (own[y][x] == 3 - pl && visited[y][x] == 0) {
                    score[pl - 1] += try_capture(x, y, pl, visited);
                }
            }
        }
        for (int y = 0; y < high; y++) {
            delete[] visited[y];
        }
        delete[] visited;
    }
public:
    Field(int w, int h): width(w), high(h), free(w * h){
        if (w < 5 || w > 40) {
            throw size_err(w);
        }
        else if (h < 5 || h > 40) {
            throw size_err(h);
        }
        else {
            score[0] = 0;
            score[1] = 0;
            own = new int*[high];
            for (int y = 0; y < high; y++) {
                own[y] = new int[width];
                for (int x = 0; x < width; x++) {
                    own[y][x] = 0;
                }
            }
        }
    }
    Field(const Field& f): width(f.width), high(f.high), free(f.free){
        score[0] = f.score[0];
        score[1] = f.score[1];
        own = new int*[high];
        for (int y = 0; y < high; y++) {
            own[y] = new int[width];
            for (int x = 0; x < width; x++) {
                own[y][x] = f.own[y][x];
            }
        }
    }
    ~Field(){
        for (int y = 0; y < high; y++) {
            delete[] own[y];
        }
        delete[] own;
    }

    int get_w() const {
        return width;
    }
    int get_h() const {
        return high;
    }
    int get_own(int x, int y) const {
        if (!inside(x, y)) {
            throw field_err(x, y);
        }
        return own[y][x];
    }
    bool can_place(int x, int y) const {
        bool res = false;
        if (inside(x, y)) {
            res = own[y][x] == 0;
        }
        return res;
    }
    bool full() const {
        return free == 0;
    }
    void make_move(int x, int y, int pl){
        if (!inside(x, y)) {
            throw field_err(x, y);
        }
        else if (own[y][x] >= 1 && own[y][x] <= 4) {
            throw locked_err(x, y);
        }
        else if (own[y][x] >= 5) {
            throw area_reserved_err(x, y);
        }
        else {
            own[y][x] = pl;
            free--;
        }
    }
    int* counter(){
        check(1);
        check(2);
        return score;
    }
};

class Player{
protected:
    const char* name;
    int id;
public:
    Player(const char* n, int i): name(n), id(i){}
    virtual ~Player(){}

    virtual bool is_comp() const = 0;

    int get_id() const {
        return id;
    }
    const char* get_name() const {
        return name;
    }
};

class Strategy{
public:
    virtual ~Strategy(){}
    virtual Move choose(const Field& field, Player* Pl) = 0;
};

class Random: public Strategy{
public:
    Random(){
        std::srand(std::time(nullptr));
    }

    Move choose(const Field& field, Player* Pl) override {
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
};

class agressive: public Strategy{
    int capture_gain(const Field& f, int x, int y, int pl){
        Field copy(f);
        int before = copy.counter()[pl - 1];
        copy.make_move(x, y, pl);
        int after = copy.counter()[pl - 1];
        return after - before;
    }
    int attack(const Field& f, int x, int y, int pl){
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
                    }
                    else if (f.get_own(nx, ny) == pl) {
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
public:
    agressive(){}

    Move choose(const Field& field, Player* Pl) override {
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
};

class future_vision: public Strategy{
    bool near_points(const Field& f, int x, int y) const {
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
    int pressure(const Field& f, int pl){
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
    int evaluate(Field& f, int pl){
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
    int worst_reply(Field& f, int pl){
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
public:
    future_vision(){}

    Move choose(const Field& field, Player* Pl) override {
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
};

class Human: public Player{
public:
    Human(const char* n, int i): Player(n, i){}

    bool is_comp() const override {
        return false;
    }
};

class Computer: public Player{
    Strategy* strategy;
public:
    Computer(const char* n, int i, Strategy* s): Player(n, i), strategy(s){}
    ~Computer(){
        delete strategy;
    }
    bool is_comp() const override {
        return true;
    }
    Move make_move(const Field& f){
        return strategy->choose(f, this);
    }
};

class Game{
    Field field;
    Player* Pl1;
    Player* Pl2;
    Player* curr;
    Move last;

    void finish_move(int x, int y){
        last = Move(x, y, curr->get_id());
        field.counter();
        if (curr == Pl1) {
            curr = Pl2;
        }
        else {
            curr = Pl1;
        }
    }
public:
    Game(int w, int h, Player* p1, Player* p2): field(w, h), Pl1(p1), Pl2(p2), curr(p1), last(){}
    ~Game(){
        delete Pl1;
        delete Pl2;
    }

    void make_move(int x, int y){
        if (field.full()) {
            throw game_over_err(x, y);
        }
        else if (curr->is_comp()) {
            throw Errors("Computer's turn");
        }
        else {
            field.make_move(x, y, curr->get_id());
            finish_move(x, y);
        }
    }
    Move computer_move(){
        Move m;
        if (field.full()) {
            throw end_err();
        }
        Computer* cp = dynamic_cast<Computer*>(curr);
        if (cp == nullptr) {
            throw Errors("Human's turn");
        }
        else {
            m = cp->make_move(field);
            field.make_move(m.get_x(), m.get_y(), curr->get_id());
            finish_move(m.get_x(), m.get_y());
        }
        return m;
    }
    bool is_over() const {
        return field.full();
    }
    Player* get_curr() const {
        return curr;
    }
    int points(int id){
        return field.counter()[id - 1];
    }
    Move last_move() const {
        return last;
    }
    const Field& get_field() const {
        return field;
    }
};
enum class Mode{human_comp, comp_comp, human_human};

class Settings {
private:
    Mode mode;
    int str1;
    int str2;
    int size;
public:
    Settings(): mode(Mode::human_comp), str1(0), str2(1), size(10) {}
    int get_size() const {
        return size;
    }
    static Strategy* make_strategy(int s) {
        Strategy* res = nullptr;
        if (s == 0) {
            res = new Random();
        }
        else if (s == 1) {
            res = new agressive();
        }
        else if (s == 2) {
            res = new future_vision();
        }
        else {
            throw Incorrect_strategy_err(s);
        }
        return res;
    }

    void set_size(int n) {
        if (n < 5 || n > 40) {
            throw size_err(n);
        }
        size = n;
    }
    Mode get_mode() const {
        return mode;
    }
    int get_str1() const {
        return str1;
    }
    int get_str2() const {
        return str2;
    }
    void set_mode(Mode m) {
        mode = m;
    }
    void set_str1(int s) {
        if (s < 0 || s > 2) {
            throw Incorrect_strategy_err(s);
        }
        str1 = s;
    }
    void set_str2(int s) {
        if (s < 0 || s > 2) {
            throw Incorrect_strategy_err(s);
        }
        str2 = s;
    }
    bool red_is_comp() const {
        return mode == Mode::comp_comp;
    }
    bool blue_is_comp() const {
        return mode != Mode::human_human;
    }
    Game* create_game(int w, int h) {
        Player * pl1 = nullptr;
        Player * pl2 = nullptr;
        if (red_is_comp()) {
            pl1 = new Computer("Computer 1", 1, make_strategy(str1));
        }
        else {
            pl1 = new Human("Player 1", 1);
        }
        if (blue_is_comp()) {
            pl2 = new Computer("Computer 2", 2, make_strategy(str2));
        }
        else {
            pl2 = new Human("Player 2", 2);
        }
        return new Game(w, h, pl1, pl2);
    }
};

class Button {
private:
    sf::RectangleShape rect;
    sf::Text label;
public:
    Button(const sf::Font& font, float x, float y, float w, float h, const char* text): rect({w, h}), label(font, "", 30) {
        label.setString(text);
        label.setFillColor(sf::Color(0, 0, 0));
        rect.setPosition({x, y});
        rect.setFillColor(sf::Color(255, 255, 255));
        const sf::FloatRect b = label.getLocalBounds();
        label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        label.setPosition({x + w / 2.f, y + h / 2.f});
    }
    void set_y(float y1) {
        const sf::Vector2f pos = rect.getPosition();
        const sf::Vector2f size = rect.getSize();
        rect.setPosition({pos.x, y1});
        label.setPosition({pos.x + size.x / 2.f, y1 + size.y / 2.f});
    }
    bool contains(sf::Vector2f position) const {
        return rect.getGlobalBounds().contains(position);
    }
    void draw(sf::RenderWindow& window){
        window.draw(rect);
        window.draw(label);
    }
};

class Board_draw {
private:
    sf::Vector2f origin;
    float step_of_grid;
    int w;
    int h;
public:
    Board_draw(const Field& f, sf::FloatRect area): origin(0.f, 0.f), step_of_grid(1.f), w(f.get_w()), h(f.get_h()) {
        step_of_grid = area.size.x / w;
        if (area.size.y / h < step_of_grid) {
            step_of_grid = area.size.y / h;
        }
        origin = sf::Vector2f(area.position.x + (area.size.x - step_of_grid * w) / 2.f + step_of_grid / 2.f,area.position.y + (area.size.y - step_of_grid * h) / 2.f + step_of_grid / 2.f);
    }

    //codes: 0 - empty, 1 - red, 2 - blue, 3 - red under blue, 4 - blue under red, 5 - empty under red, 6 - empty under blue
    static bool is_border(int code, int pl) {
        bool res = false;
        if (pl == 1) {
            res = (code == 1 || code == 4 || code == 5);
        }
        else {
            res = (code == 2 || code == 3 || code == 6);
        }
        return res;
    }

    static bool is_inside_area(int code, int pl) {
        bool res = false;
        if (pl == 1) {
            res = (code == 4 || code == 5);
        }
        else {
            res = (code == 3 || code == 6);
        }
        return res;
    }

    sf::Vector2f node_to_pixel  (int x, int y) const{
        return sf::Vector2f(origin.x + x * step_of_grid, origin.y + y * step_of_grid);
    }
    sf::Vector2i pixel_to_node(sf::Vector2f vect) const{
        const int x = static_cast<int>((vect.x - origin.x + step_of_grid / 2.f) / step_of_grid);
        const int y = static_cast<int>((vect.y - origin.y + step_of_grid / 2.f) / step_of_grid);
        return sf::Vector2i(x, y);
    }
    void draw(sf::RenderWindow& window, const Field& f) const {
        const sf::Color red(230, 20, 0);
        const sf::Color blue(0, 20, 230);
        //рисуем закрашенные области

        sf::ConvexShape polygon;
        for (int pl = 1; pl <= 2; pl++) {
            sf::Color c = red;
            if (pl == 2) {
                c = blue;
            }
            c.a = 50;
            polygon.setFillColor(c);
            for (int y = 0; y < h - 1; y++) {
                for (int x = 0; x < w - 1; x++) {
                    const int cx[4] = {x, x + 1, x + 1, x};
                    const int cy[4] = {y, y, y + 1, y + 1};
                    int counter = 0;
                    int in = 0;
                    int missing = -1;
                    for (int k = 0; k < 4; k++) {
                        const int code = f.get_own(cx[k], cy[k]);
                        if (is_border(code, pl)) {
                            counter++;
                            if (is_inside_area(code, pl)) {
                                in = 1;
                            }
                        }
                        else {
                            missing = k;
                        }
                    }
                    if (in == 1 && counter >= 3) {
                        polygon.setPointCount(counter);
                        int i = 0;
                        for (int k = 0; k < 4; k++) {
                            if (k != missing) {
                                polygon.setPoint(i, node_to_pixel(cx[k], cy[k]));
                                i++;
                            }
                        }
                        window.draw(polygon);
                    }
                }
            }
        }

        //рисуем сетку
        sf::RectangleShape line;
        line.setFillColor(sf::Color(0, 0, 0));
        line.setSize({1.f, step_of_grid * (h - 1)});
        for (int x = 0; x < w; x++) {
            line.setPosition({node_to_pixel(x, 0).x, origin.y});
            window.draw(line);
        }
        line.setSize({step_of_grid * (w - 1), 1.f});
        for (int y = 0; y < h; y++) {
            line.setPosition({origin.x, node_to_pixel(0, y).y});
            window.draw(line);
        }
        //рисуем точки
        float rad = step_of_grid * 0.2;
        sf::CircleShape dot(rad);
        dot.setOrigin({rad, rad});
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                const int code = f.get_own(x, y);
                if (code >= 1 && code <= 4) {
                    sf::Color c = red;
                    if (code == 2) {
                        c = blue;
                    }
                    if (code == 3) {
                        c = red;
                        c.a = 40;
                    }
                    if (code == 4){
                        c = blue;
                        c.a = 40;
                    }
                    dot.setFillColor(c);
                    dot.setPosition(node_to_pixel(x, y));
                    window.draw(dot);
                }
            }
        }
    }
};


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

public:
    Presenter(): window(sf::VideoMode({width, height}), "Points"), click_sound(click) {
        window.setFramerateLimit(200);
        if (!font.openFromFile("C:/Windows/Fonts/cour.ttf")){
            throw Errors("Cant download font");
        }
        if (!click.loadFromFile("assets/click.wav")) {
            throw Errors("Cant download sound");
        }
        click_sound.setBuffer(click);
        click_sound.setVolume(100.f);
        if (!music.openFromFile("assets/soundtrack1.ogg")) {
            throw Errors("Cant download music");
        }
        music.setLooping(true);
        music.setVolume(100.f);
        music.play();
    };

    void draw_text(const char* st, float x, float y, int size, sf::Color c) {
        sf::Text t(font, st, size);
        t.setFillColor(c);
        t.setPosition({x, y});
        window.draw(t);
    }

    static void made_line(char * s1, const char * s2, int n) {
        int i = 0;
        while (s2[i] != '\0') {
            s1[i] = s2[i];
            i++;
        }
        char digit[20];
        int k = 0;
        if (n == 0) {
            k = 1;
            digit[0] = '0';
        }
        while (n > 0) {
            digit[k] = static_cast<char>('0' + n % 10);
            k++;
            n /= 10;
        }
        while (k > 0) {
            k--;
            s1[i] = digit[k];
            i++;
        }
        s1[i] = '\0';
    }


    void test_errors() {
        try {
            Settings s;
            s.set_str1(67);
        }
        catch (const Errors& err) {
            report(err);
        }
        try {
            Field f(4, 67);
        }
        catch (const Errors& err) {
            report(err);
        }
        try {
            Game game(5, 5, new Human("Player 1", 1), new Human("Player 2", 2));
            game.computer_move();
        }
        catch (const Errors& err) {
            report(err);
        }
        try {
            Game game(5, 5, new Computer("Computer 1", 1, new Random()), new Human("Player 2", 2));
            game.make_move(0, 0);
        }
        catch (const Errors& err) {
            report(err);
        }

        try {
            Game game(5, 5, new Computer("Computer 1", 1, new Random()), new Computer("Computer 2", 2, new Random()));
            while (!game.is_over()) {
                game.computer_move();
            }
            game.computer_move();
        }
        catch (const Errors& err) {
            report(err);
        }
    }

    void draw_panel(Game & game) {
        char line[67];
        const sf::Color red(220, 30, 30);
        const sf::Color blue(30, 0, 225);
        const sf::Color black(0, 0, 0);
        const int red_points = game.points(1);
        const int blue_points = game.points(2);

        draw_text("Score", 40.f, 40.f, 67, black);

        made_line(line, "Red: ", red_points);
        draw_text(line, 40.f, 120.f, 67, red);
        made_line(line, "Blue: ", blue_points);
        draw_text(line, 40.f, 180.f, 67, blue);

        if (!game.is_over()) {
            if (game.get_curr()->get_id() == 1) {
                draw_text("Red's turn", 40.f, 300.f, 36, red);
            }
            else {
                draw_text("Blue's turn", 40.f, 300.f, 36, blue);
            }
        }
        else {
            draw_text("The game is over", 40.f, 300.f, 40, black);
            if (red_points > blue_points) {
                draw_text("Red wins", 40.f, 360.f, 36, red);
            }
            else if (blue_points > red_points) {
                draw_text("Blue wins", 40.f, 360.f, 36, blue);
            }
            else {
                draw_text("Draw", 40.f, 360.f, 36, black);
            }
            draw_text("Enter - restart", 40.f, 440.f, 28, sf::Color(120, 120, 120));
            draw_text("Esc - close", 40.f, 480.f, 28, sf::Color(120, 120, 120));
        }
    }

   static void report(const Errors& e) {
       std::cout << e.get_msg();
       const move_err* move_er = dynamic_cast<const move_err *>(&e);
       if (move_er) {
           std::cout <<" " << move_er->get_x() << ", " << move_er->get_y();
       }
       std::cout << std::endl;
    }

    Settings choose_strategy() {
        const char* mode_names[3] = {"Human - Computer", "Computer - Computer", "Human - Human"};
        const Mode modes[3] = {Mode::human_comp, Mode::comp_comp, Mode::human_human};
        const char* str_names[3] = {"Random", "Agressive", "Future_vision"};
        const float col[3] = {160.f, 710.f, 1260.f};

        Button mode_btn[3] = {Button(font, col[0], 200.f, 500.f, 80.f, mode_names[0]),
                              Button(font, col[1], 200.f, 500.f, 80.f, mode_names[1]),
                              Button(font, col[2], 200.f, 500.f, 80.f, mode_names[2])};
        Button red_btn[3] = {Button(font, col[0], 400.f, 500.f, 80.f, str_names[0]),
                             Button(font, col[1], 400.f, 500.f, 80.f, str_names[1]),
                             Button(font, col[2], 400.f, 500.f, 80.f, str_names[2])};
        Button blue_btn[3] = {Button(font, col[0], 600.f, 500.f, 80.f, str_names[0]),
                              Button(font, col[1], 600.f, 500.f, 80.f, str_names[1]),
                              Button(font, col[2], 600.f, 500.f, 80.f, str_names[2])};
        Button start(font, 710.f, 920.f, 500.f, 90.f, "Start");

        Button smaller(font, 1000.f, 740.f, 80.f, 80.f, "-");
        Button bigger(font, 1240.f, 740.f, 80.f, 80.f, "+");
        const char* size_msg = nullptr;
        char line[20];

        const sf::Color black(0, 0, 0);
        int chosen = 0;
        while (chosen == 0) {
            while (const std::optional<sf::Event> e = window.pollEvent()) {
                if (e->is<sf::Event::Closed>()) {
                    throw quit_err();
                }
                if (const sf::Event::KeyPressed* key = e->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape) {
                        throw quit_err();
                    }

                    if (key->code == sf::Keyboard::Key::E) {
                        test_errors();
                    }
                }
                if (const sf::Event::MouseButtonPressed* click = e->getIf<sf::Event::MouseButtonPressed>()) {
                    if (click->button == sf::Mouse::Button::Left) {
                        const sf::Vector2f p = window.mapPixelToCoords(click->position);
                        int hit = 0;
                        for (int i = 0; i < 3; i++) {
                            if (mode_btn[i].contains(p)) {
                                settings.set_mode(modes[i]);
                                hit = 1;
                            }
                            if (settings.red_is_comp() && red_btn[i].contains(p)) {
                                settings.set_str1(i);
                                hit = 1;
                            }
                            if (settings.blue_is_comp() && blue_btn[i].contains(p)) {
                                settings.set_str2(i);
                                hit = 1;
                            }
                        }
                        if (start.contains(p)) {
                            chosen = 1;
                            hit = 1;
                        }
                        int step = 0;
                        if (smaller.contains(p)) {
                            step = -1;
                            hit = 1;
                        }
                        if (bigger.contains(p)) {
                            step = 1;
                            hit = 1;
                        }
                        if (step != 0) {
                            try {
                                settings.set_size(settings.get_size() + step);
                                size_msg = nullptr;
                            }
                            catch (const size_err& err) {
                                size_msg = err.get_msg();
                                report(err);
                            }
                        }
                        if (hit == 1) {
                            click_sound.play();
                        }
                    }
                }
            }

            window.clear(sf::Color(240, 240, 240));
            draw_text("Game mode", 160.f, 140.f, 40, black);
            for (int i = 0; i < 3; i++) {
                mode_btn[i].draw(window);
            }
            if (settings.red_is_comp() && settings.blue_is_comp()) {
                draw_text("Red's strategy (Computer)", 160.f, 340.f, 40, black);
                for (int i = 0; i < 3; i++) {
                    red_btn[i].draw(window);
                }
                draw_text("Blue's strategy (Computer)", 160.f, 540.f, 40, black);
                for (int i = 0; i < 3; i++) {
                    blue_btn[i].set_y(600.f);
                    blue_btn[i].draw(window);
                }
            }
            else {
                if (settings.red_is_comp()) {
                    draw_text("Red's strategy (Computer)", 160.f, 340.f, 40, black);
                    for (int i = 0; i < 3; i++) {
                        red_btn[i].draw(window);
                    }
                }
                if (settings.blue_is_comp()) {
                    draw_text("Blue's strategy (Computer)", 160.f, 340.f, 40, black);
                    for (int i = 0; i < 3; i++) {
                        blue_btn[i].set_y(400.f);
                        blue_btn[i].draw(window);
                    }
                }
            }

            int mode_index = 0;
            for (int i = 0; i < 3; i++) {
                if (settings.get_mode() == modes[i]) {
                    mode_index = i;
                }
            }
            draw_text("Mode:", 160.f, 740.f, 30, black);
            draw_text(mode_names[mode_index], 400.f, 740.f, 30, black);
            if (settings.red_is_comp() && settings.blue_is_comp()) {
                draw_text("Blue:", 160.f, 840.f, 30, black);
                draw_text(str_names[settings.get_str2()], 400.f, 840.f, 30, black);
                draw_text("Red:", 160.f, 790.f, 30, black);
                draw_text(str_names[settings.get_str1()], 400.f, 790.f, 30, black);
            }
            else {
                if (settings.red_is_comp()) {
                    draw_text("Red:", 160.f, 790.f, 30, black);
                    draw_text(str_names[settings.get_str1()], 400.f, 790.f, 30, black);
                }
                if (settings.blue_is_comp()) {
                    draw_text("Blue:", 160.f, 790.f, 30, black);
                    draw_text(str_names[settings.get_str2()], 400.f, 790.f, 30, black);
                }
            }

            draw_text("Field size (from 5 to 40)", 1000.f, 690.f, 30, black);
            smaller.draw(window);
            bigger.draw(window);
            made_line(line, "", settings.get_size());
            draw_text(line, 1135.f, 755.f, 40, black);
            if (size_msg != nullptr) {
                draw_text(size_msg, 1000.f, 840.f, 26, sf::Color(200, 0, 0));
            }
            start.draw(window);
            window.display();
        }
        return settings;
    }


    bool play(Game& game) {
        Board_draw board(game.get_field(), sf::FloatRect({0.f, 0.f}, {width * 1.f, height * 1.f}));
        int runnung_flag = 1;
        bool restart = false;
        while (runnung_flag) {
            while (const std::optional<sf::Event> e = window.pollEvent()) {
                if (e->is<sf::Event::Closed>()) {
                    runnung_flag = 0;
                }
                if (const sf::Event::KeyPressed* key = e->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape) {
                        runnung_flag = 0;
                    }
                    if (key->code == sf::Keyboard::Key::Enter) {
                        restart = true;
                        runnung_flag = 0;
                    }
                }
                if (const sf::Event::MouseButtonPressed* click = e->getIf<sf::Event::MouseButtonPressed>()) {
                    if (click->button == sf::Mouse::Button::Left && !game.get_curr()->is_comp()) {
                        const sf::Vector2f p = window.mapPixelToCoords(click->position);
                        const sf::Vector2i node = board.pixel_to_node(p);
                        try {
                            game.make_move(node.x, node.y);
                            click_sound.play();
                        }
                        catch (const Errors& err) {
                            report(err);
                        }
                    }
                }
            }
            if (!game.is_over() && game.get_curr()->is_comp()) {
                try {
                    game.computer_move();
                }
                catch (const Errors& err) {
                    report(err);
                }
            }
            window.clear(sf::Color(240, 240, 240));
            board.draw(window, game.get_field());
            draw_text("Enter - restart", 40.f, 440.f, 28, sf::Color(120, 120, 120));
            draw_panel(game);
            window.display();
        }
       return restart;
    }
};


int main() {
    int code_err = 0;
    Game* game = nullptr;
    try {
        Presenter presenter;
        bool restart = true;
        while (restart) {
            Settings s = presenter.choose_strategy();
            game = s.create_game(s.get_size(), s.get_size());
            restart = presenter.play(*game);
            delete game;
            game = nullptr;
        }
    }
    catch (const quit_err& err) {
        Presenter::report(err);
        code_err = 0;
    }
    catch (const Errors& err) {
        Presenter::report(err);
        code_err = 1;
    }
    delete game;
    return code_err;
}
