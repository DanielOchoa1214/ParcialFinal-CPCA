#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

typedef struct Board Board;

struct Board {
    int rows;
    int cols;
    int p;
    int **grid;
    int playersNum;
    int currentTurn;
    volatile bool gameOver;
    int winner;
    void (*writeSpace)(Board *self, int *move, int playerId);
};

Board* newBoard(int n, int m, int playersNum);
void printBoard(Board *self);
bool isGameOver(Board *self, int playerId);

#endif