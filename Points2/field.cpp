#include "field.hpp"
#include "Errors.hpp"

bool Field::inside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < high;
}

int Field::try_capture(int x, int y, int pl, int** visited){
    int* qx = new int[width * high];
    int* qy = new int[width * high];
    int dx[4];
    int dy[4];
    dx[0] = 1;
    dy[0] = 0;
    dx[1] = -1;
    dy[1] = 0;
    dx[2] = 0;
    dy[2] = 1;
    dx[3] = 0;
    dy[3] = -1;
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
            } else if (own[cy][cx] == 0) {
                own[cy][cx] = 4 + pl;
                free--;
            } else if (own[cy][cx] == 4 + (3 - pl)) {
                own[cy][cx] = 4 + pl;
            }
        }
    }
    delete[] qx;
    delete[] qy;
    return gained;
}

void Field::check(int pl){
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

Field::Field(int w, int h): width(w), high(h), free(w * h){
    if (w < 5 || w > 40) {
        throw size_err(w);
    } else if (h < 5 || h > 40) {
        throw size_err(h);
    } else {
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

Field::Field(const Field& f): width(f.width), high(f.high), free(f.free){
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

Field::~Field(){
    for (int y = 0; y < high; y++) {
        delete[] own[y];
    }
    delete[] own;
}

int Field::get_w() const {
    return width;
}

int Field::get_h() const {
    return high;
}

int Field::get_own(int x, int y) const {
    if (!inside(x, y)) {
        throw field_err(x, y);
    }
    return own[y][x];
}

bool Field::can_place(int x, int y) const {
    bool res = false;
    if (inside(x, y)) {
        res = own[y][x] == 0;
    }
    return res;
}

bool Field::full() const {
    return free == 0;
}

void Field::make_move(int x, int y, int pl){
    if (!inside(x, y)) {
        throw field_err(x, y);
    } else if (own[y][x] >= 1 && own[y][x] <= 4) {
        throw locked_err(x, y);
    } else if (own[y][x] >= 5) {
        throw area_reserved_err(x, y);
    } else {
        own[y][x] = pl;
        free--;
    }
}

int* Field::counter(){
    check(1);
    check(2);
    return score;
}


