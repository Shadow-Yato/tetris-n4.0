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