#include "random_strategy.h"
#include <stdlib.h>

void random_move(GameStrategy *self, int **board, int playerId, int p, int *out)
{
    int moves[p * p][2];
    int count = 0;

    for (int i = 0; i < p; i++)
    {
        for (int j = i + 1; j < p; j++)
        {
            if (board[i][j] == 0)
            {
                moves[count][0] = i;
                moves[count][1] = j;
                count++;
            }
        }
    }

    if (count == 0)
    {
        out[0] = 0;
        out[1] = 0;
        return;
    }

    int idx = rand() % count;

    out[0] = moves[idx][0];
    out[1] = moves[idx][1];
}

RandomStrategy* newRandomStrategy()
{
    RandomStrategy *s = malloc(sizeof(RandomStrategy));
    s->base.calculateMove = random_move;
    return s;
}