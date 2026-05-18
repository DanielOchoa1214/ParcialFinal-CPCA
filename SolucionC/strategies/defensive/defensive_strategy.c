#include "defensive_strategy.h"
#include <stdbool.h>
#include <stdlib.h>

static int contains(int *arr, int size, int val) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == val) return 1;
    }
    return 0;
}

static void addUnique(int *arr, int *size, int val) {
    if (!contains(arr, *size, val)) {
        arr[*size] = val;
        (*size)++;
    }
}

static void getOpponents(int node,
                         int **board,
                         int p,
                         int playerId,
                         int *out,
                         int *outSize) {

    *outSize = 0;

    for (int j = 0; j < p; j++) {
        int val = board[node][j];
        if (val > 0 && val != playerId) {
            addUnique(out, outSize, val);
        }
    }
}

static bool isOwnSegment(int node, int **board, int p, int playerId) {
    for (int j = 0; j < p; j++) {
        if (board[node][j] == playerId) return true;
    }
    return false;
}

void defensive_move(GameStrategy *self, int **board, int playerId, int p, int *out) {
    int blockClose[p * p][2];
    int blockExtend[p * p][2];
    int ownExtend[p * p][2];
    int allMoves[p * p][2];

    int bc = 0, be = 0, oe = 0, ac = 0;

    for (int i = 0; i < p; i++) {
        for (int j = i + 1; j < p; j++) {

            if (board[i][j] != 0) continue;

            allMoves[ac][0] = i;
            allMoves[ac][1] = j;
            ac++;

            int oppI[p], oppJ[p];
            int sizeI = 0, sizeJ = 0;

            getOpponents(i, board, p, playerId, oppI, &sizeI);
            getOpponents(j, board, p, playerId, oppJ, &sizeJ);

            bool disjoint = true;

            for (int x = 0; x < sizeI; x++) {
                for (int y = 0; y < sizeJ; y++) {
                    if (oppI[x] == oppJ[y]) {
                        disjoint = false;
                        break;
                    }
                }
                if (!disjoint) break;
            }

            if (!disjoint) {
                blockClose[bc][0] = i;
                blockClose[bc][1] = j;
                bc++;
            }
            else if (sizeI > 0 || sizeJ > 0) {
                blockExtend[be][0] = i;
                blockExtend[be][1] = j;
                be++;
            }
            else if (isOwnSegment(i, board, p, playerId) ||
                     isOwnSegment(j, board, p, playerId)) {

                ownExtend[oe][0] = i;
                ownExtend[oe][1] = j;
                oe++;
            }
        }
    }

    if (bc > 0) {
        int idx = rand() % bc;
        out[0] = blockClose[idx][0];
        out[1] = blockClose[idx][1];
        return;
    }

    if (be > 0) {
        int idx = rand() % be;
        out[0] = blockExtend[idx][0];
        out[1] = blockExtend[idx][1];
        return;
    }

    if (oe > 0) {
        int idx = rand() % oe;
        out[0] = ownExtend[idx][0];
        out[1] = ownExtend[idx][1];
        return;
    }

    if (ac > 0) {
        int idx = rand() % ac;
        out[0] = allMoves[idx][0];
        out[1] = allMoves[idx][1];
        return;
    }

    out[0] = 0;
    out[1] = 0;
}

Defensivetrategy* newDefensiveStrategy() {
    Defensivetrategy *d = malloc(sizeof(Defensivetrategy));
    d->base.calculateMove = defensive_move;
    return d;
}