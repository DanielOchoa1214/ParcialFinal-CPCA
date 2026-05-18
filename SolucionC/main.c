#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#include "board/board.h"
#include "player/player.h"
#include "strategies/game_strategy.h"
#include "strategies/random/random_strategy.h"
#include "strategies/simple/simple_strategy.h"
#include "strategies/defensive/defensive_strategy.h"

static GameStrategy* getRandomStrategy(GameStrategy **strategies, int size) {
    return strategies[rand() % size];
}

int main() {
    srand(time(NULL));

    int n, m, playerNum;

    printf("N: ");
    scanf("%d", &n);
    printf("M: ");
    scanf("%d", &m);
    printf("No. of players: ");
    scanf("%d", &playerNum);

    GameStrategy *strategies[3];
    strategies[0] = (GameStrategy*) newRandomStrategy();
    strategies[1] = (GameStrategy*) newSimpleStrategy();
    strategies[2] = (GameStrategy*) newDefensiveStrategy();

    Board *board = newBoard(n, m, playerNum);

    Player *players[playerNum];
    for (int i = 0; i < playerNum; i++) {
        players[i] = newPlayer(board, getRandomStrategy(strategies, 3), i + 1);
    }

    int next_move[playerNum][2];

    #pragma omp parallel num_threads(playerNum)
    {
        int id = omp_get_thread_num();
        play(players[id], next_move, playerNum);
    }

    if (board->winner == 0) {
        printf("Game ended in stalemate, no one won!\n");
    } else {
        printf("Player: %d won!\n", board->winner);
    }

    printBoard(board);

    return 0;
}