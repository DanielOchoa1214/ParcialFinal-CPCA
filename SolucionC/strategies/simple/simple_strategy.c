#include "simple_strategy.h"
#include <stdbool.h>
#include <stdlib.h>

static bool isConnected(int node, int **board, int p, int playerId)
{
    for (int j = 0; j < p; j++)
    {
        if (board[node][j] == playerId)
        {
            return true;
        }
    }
    return false;
}

void simple_move(GameStrategy *self, int **board, int playerId, int p, int *out)
{
    int closingMoves[p * p][2];
    int extendingMoves[p * p][2];
    int allMoves[p * p][2];

    int cCount = 0;
    int eCount = 0;
    int aCount = 0;

    for (int i = 0; i < p; i++)
    {
        for (int j = i + 1; j < p; j++)
        {

            if (board[i][j] != 0)
                continue;

            allMoves[aCount][0] = i;
            allMoves[aCount][1] = j;
            aCount++;

            bool iOwned = isConnected(i, board, p, playerId);
            bool jOwned = isConnected(j, board, p, playerId);

            if (iOwned && jOwned)
            {
                closingMoves[cCount][0] = i;
                closingMoves[cCount][1] = j;
                cCount++;
            }
            else if (iOwned || jOwned)
            {
                extendingMoves[eCount][0] = i;
                extendingMoves[eCount][1] = j;
                eCount++;
            }
        }
    }

    if (cCount > 0)
    {
        int idx = rand() % cCount;
        out[0] = closingMoves[idx][0];
        out[1] = closingMoves[idx][1];
        return;
    }

    if (eCount > 0)
    {
        int idx = rand() % eCount;
        out[0] = extendingMoves[idx][0];
        out[1] = extendingMoves[idx][1];
        return;
    }

    if (aCount > 0)
    {
        int idx = rand() % aCount;
        out[0] = allMoves[idx][0];
        out[1] = allMoves[idx][1];
        return;
    }

    out[0] = 0;
    out[1] = 0;
}

SimpleStrategy* newSimpleStrategy()
{
    SimpleStrategy *s = malloc(sizeof(SimpleStrategy));
    s->base.calculateMove = simple_move;
    return s;
}