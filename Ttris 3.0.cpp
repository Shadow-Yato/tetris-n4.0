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