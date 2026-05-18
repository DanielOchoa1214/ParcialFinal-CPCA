#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "../board/board.h"
#include "../strategies/game_strategy.h"

typedef struct Player Player;

struct Player {
    int id;
    int nextMove[2];

    Board *board;
    GameStrategy *strategy;
};

Player* newPlayer(Board *board, GameStrategy *strategy, int playerId);
void play(Player *self, int (*next_move)[2], int playerNum);

#endif