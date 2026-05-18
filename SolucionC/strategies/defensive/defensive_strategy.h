#ifndef DEFENSIVE_STRATEGY_H
#define DEFENSIVE_STRATEGY_H

#include "../game_strategy.h"

typedef struct {
    GameStrategy base;
} Defensivetrategy;

Defensivetrategy* newDefensiveStrategy();

#endif