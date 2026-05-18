#ifndef GRAPH_UTILS_H
#define GRAPH_UTILS_H

#include <stdbool.h>
#include <stdlib.h>

bool hasEdge(int point, int playerId, int p, int **grid);
bool dfs(int node, int parent, bool visited[], int playerId, int p, int **grid);
bool hasCycle(int playerId, int p, int **grid);

#endif