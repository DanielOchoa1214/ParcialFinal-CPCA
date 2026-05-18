#include "player.h"
#include <stdlib.h>
#include <omp.h>

void updateNextMove(Player *self, int *nextMove)
{
    self->strategy->calculateMove(
        self->strategy,
        self->board->grid,
        self->id,
        self->board->p,
        nextMove);
}

void play(Player *self, int (*next_move)[2], int playerNum)
{
    while (!self->board->gameOver)
    {
        updateNextMove(self, next_move[self->id - 1]);
        #pragma omp barrier

        #pragma omp for ordered schedule(static, 1)
        for (int i = 0; i < playerNum; i++)
        {
            #pragma omp ordered
            {
                int *pre = next_move[self->id - 1];
                if (self->board->grid[pre[0]][pre[1]] != 0)
                {
                    updateNextMove(self, self->nextMove);
                    self->board->writeSpace(self->board, self->nextMove, self->id);
                }
                else
                {
                    self->board->writeSpace(self->board, pre, self->id);
                }
            }
        }
    }
}

Player *newPlayer(Board *board, GameStrategy *strategy, int playerId)
{
    Player *p = malloc(sizeof(Player));

    p->id = playerId;
    p->strategy = strategy;
    p->board = board;

    return p;
}