#ifndef RANDOM_STRATEGY_H
#define RANDOM_STRATEGY_H

#include "../game_strategy.h"

typedef struct {
    GameStrategy base;
} RandomStrategy;

RandomStrategy* newRandomStrategy();

#endif