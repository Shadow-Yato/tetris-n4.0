#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

int WIDTH = 10;
int HEIGHT = 18;
int TYPES = 7;
int CELLS = 4;
char EMPTY = '.';
char BLOCK = '#';

struct Cell {
    int x;
    int y;
};

struct Piece {
    Cell cells[CELLS];
    int size;  // сторона квадрата, внутри которого крутится фигура
    int x;
    int y;
};

Piece createPiece(int type) {
    const Piece shapes[TYPES] = {
      { { { 0, 1 },{ 1, 1 },{ 2, 1 },{ 3, 1 } }, 4, 3, 0 },  // I
      { { { 0, 0 },{ 1, 0 },{ 0, 1 },{ 1, 1 } }, 2, 4, 0 },  // O
      { { { 1, 0 },{ 0, 1 },{ 1, 1 },{ 2, 1 } }, 3, 3, 0 },  // T
      { { { 1, 0 },{ 2, 0 },{ 0, 1 },{ 1, 1 } }, 3, 3, 0 },  // S
      { { { 0, 0 },{ 1, 0 },{ 1, 1 },{ 2, 1 } }, 3, 3, 0 },  // Z
      { { { 0, 0 },{ 0, 1 },{ 1, 1 },{ 2, 1 } }, 3, 3, 0 },  // J
      { { { 2, 0 },{ 0, 1 },{ 1, 1 },{ 2, 1 } }, 3, 3, 0 }   // Г (L)
    };
    return shapes[type];
}
bool fits(const std::vector<std::string>& field, const Piece& piece) {
    for (int i = 0; i < CELLS; ++i) {
        int x = piece.x + piece.cells[i].x;
        int y = piece.y + piece.cells[i].y;
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            return false;
        }
        if (field[y][x] != EMPTY) {
            return false;
        }
    }
    return true;
}

bool tryMove(const std::vector<std::string>& field, Piece& piece, int dx, int dy) {
    Piece moved = piece;
    moved.x += dx;
    moved.y += dy;
    if (!fits(field, moved)) {
        return false;
    }
    piece = moved;
    return true;
}

void tryRotate(const std::vector<std::string>& field, Piece& piece) {
    Piece turned = piece;
    for (int i = 0; i < CELLS; ++i) {
        turned.cells[i].x = piece.size - 1 - piece.cells[i].y;
        turned.cells[i].y = piece.cells[i].x;
    }
    if (fits(field, turned)) {
        piece = turned;
    }
}
void placePiece(std::vector<std::string>& field, const Piece& piece) {
    for (int i = 0; i < CELLS; ++i) {
        field[piece.y + piece.cells[i].y][piece.x + piece.cells[i].x] = BLOCK;
    }
}

int removeFullLines(std::vector<std::string>& field) {
    int removed = 0;
    for (int y = 0; y < HEIGHT; ++y) {
        if (field[y].find(EMPTY) == std::string::npos) {
            field.erase(field.begin() + y);
            field.insert(field.begin(), std::string(WIDTH, EMPTY));
            ++removed;
        }
    }
    return removed;
}

bool hasCell(const Piece& piece, int x, int y) {
    for (int i = 0; i < CELLS; ++i) {
        if (piece.cells[i].x == x && piece.cells[i].y == y) {
            return true;
        }
    }
    return false;
}

void draw(const std::vector<std::string>& field, const Piece& current,
    const Piece& next, int score) {
    std::string frame;
    for (int y = 0; y < HEIGHT; ++y) {
        frame += '|';
        for (int x = 0; x < WIDTH; ++x) {
            if (hasCell(current, x - current.x, y - current.y)) {
                frame += BLOCK;
            }
            else {
                frame += field[y][x];
            }
        }
        frame += '|';

        if (y == 1) {
            frame += "  Score: " + std::to_string(score);
        }
        else if (y == 3) {
            frame += "  Next:";
        }
        else if (y >= 4 && y < 4 + CELLS) {
            frame += "  ";
            for (int x = 0; x < CELLS; ++x) {
                frame += hasCell(next, x, y - 4) ? BLOCK : ' ';
            }
        }
        frame += '\n';
    }
    frame += '+' + std::string(WIDTH, '-') + "+\n";
    frame += "A/D - move, W - rotate, S - down\n";
    frame += "Space - drop, Q - quit\n";

    COORD start = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), start);
    std::cout << frame << std::flush;
}
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::system("cls");

    std::vector<std::string> field(HEIGHT, std::string(WIDTH, EMPTY));
    Piece current = createPiece(std::rand() % TYPES);
    Piece next = createPiece(std::rand() % TYPES);

    const int lineScore[CELLS + 1] = { 0, 100, 300, 500, 800 };
    int score = 0;
    int delayMs = 600;
    bool running = true;
    auto lastFall = std::chrono::steady_clock::now();

    draw(field, current, next, score);

    while (running) {
        bool changed = false;
        bool landed = false;

        if (_kbhit()) {
            int key = _getch();
            changed = true;
            if (key == 'a' || key == 'A') {
                tryMove(field, current, -1, 0);
            }
            else if (key == 'd' || key == 'D') {
                tryMove(field, current, 1, 0);
            }
            else if (key == 's' || key == 'S') {
                tryMove(field, current, 0, 1);
            }
            else if (key == 'w' || key == 'W') {
                tryRotate(field, current);
            }
            else if (key == ' ') {
                while (tryMove(field, current, 0, 1)) {
                }
                landed = true;
            }
            else if (key == 'q' || key == 'Q') {
                running = false;
            }
        }

        auto now = std::chrono::steady_clock::now();
        if (!landed && now - lastFall >= std::chrono::milliseconds(delayMs)) {
            landed = !tryMove(field, current, 0, 1);
            lastFall = now;
            changed = true;
        }
        if (landed) {
            placePiece(field, current);
            int removed = removeFullLines(field);
            score += lineScore[removed];
            if (removed > 0 && delayMs > 150) {
                delayMs -= 30;
            }
            current = next;
            next = createPiece(std::rand() % TYPES);
            lastFall = now;
            if (!fits(field, current)) {
                running = false;
            }
        }

        if (changed) {
            draw(field, current, next, score);
        }
        Sleep(10);
    }

    std::cout << "Game over. Score: " << score << '\n';
    std::system("pause");
    return 0;
}