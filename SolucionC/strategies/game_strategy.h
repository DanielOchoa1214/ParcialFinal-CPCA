#ifndef GAME_STRATEGY_H
#define GAME_STRATEGY_H

typedef struct GameStrategy GameStrategy;

struct GameStrategy {
    void (*calculateMove)(GameStrategy *self, int **board, int playerId, int p, int *result);
};

#endif