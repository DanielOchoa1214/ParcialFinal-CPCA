#include "board.h"
#include "../utils/graph_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isBoardFull(Board *b) {
    for (int i = 0; i < b->p; i++) {
        int r = i / b->cols;
        int c = i % b->cols;

        if (c + 1 < b->cols) {
            if (b->grid[i][i + 1] == 0)
                return false;
        }

        if (r + 1 < b->rows) {
            if (b->grid[i][i + b->cols] == 0)
                return false;
        }
    }
    return true;
}

void buildGrid(Board *b, int n, int m) {
    // init grid
    for (int i = 0; i < b->p; i++) {
        for (int j = 0; j < b->p; j++) {
            b->grid[i][j] = -1;
        }
    }

    // build edges
    for (int point = 0; point < b->p; point++) {
        int row = point / m;
        int col = point % m;

        if (col + 1 < m) {
            int neighbor = point + 1;
            b->grid[point][neighbor] = 0;
            b->grid[neighbor][point] = 0;
        }

        if (row + 1 < n) {
            int neighbor = point + m;
            b->grid[point][neighbor] = 0;
            b->grid[neighbor][point] = 0;
        }
    }
}

bool applyMove(Board *b, int *move, int playerId) {
    if (b->grid[move[0]][move[1]] != 0)
        return false;

    b->grid[move[0]][move[1]] = playerId;
    b->grid[move[1]][move[0]] = playerId;

    return true;
}

bool isGameOver(Board *self, int playerId) {
    return hasCycle(playerId, self->p, self->grid) || isBoardFull(self);
}

void printBoard(Board *b) {
    for (int r = 0; r < b->rows; r++) {

        for (int c = 0; c < b->cols; c++) {
            printf("•");

            if (c < b->cols - 1) {
                int val = b->grid[r * b->cols + c][r * b->cols + c + 1];

                if (val == 0) printf("---");
                else if (val > 0) printf("-%d-", val);
            }
        }

        printf("\n");

        if (r < b->rows - 1) {
            for (int c = 0; c < b->cols; c++) {
                int val = b->grid[r * b->cols + c][(r + 1) * b->cols + c];

                if (val == 0) printf("|");
                else if (val > 0) printf("%d", val);
                else printf(" ");

                if (c < b->cols - 1) printf("   ");
            }
            printf("\n");
        }
    }
}

void writeSpace(Board *self, int *move, int playerId){
    applyMove(self, move, playerId);
    self->gameOver = isGameOver(self, playerId);
    if (hasCycle(playerId, self->p, self->grid)) {
        self->winner = playerId;
    }
    self->currentTurn = (self->currentTurn % self->playersNum) + 1;
}

Board* newBoard(int n, int m, int playersNum) {
    Board *b = malloc(sizeof(Board));

    b->rows = n;
    b->cols = m;
    b->p = n * m;

    b->playersNum = playersNum;
    b->currentTurn = 1;
    b->gameOver = false;
    b->winner = 0;

    // allocate matrix p x p
    b->grid = malloc(b->p * sizeof(int*));
    for (int i = 0; i < b->p; i++) {
        b->grid[i] = malloc(b->p * sizeof(int));
    }

    b->writeSpace = writeSpace;

    buildGrid(b, n, m);

    return b;
}