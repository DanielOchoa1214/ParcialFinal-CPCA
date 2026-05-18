#ifndef SIMPLE_STRATEGY_H
#define SIMPLE_STRATEGY_H

#include "../game_strategy.h"

typedef struct {
    GameStrategy base;
} SimpleStrategy;

SimpleStrategy* newSimpleStrategy();

#endif