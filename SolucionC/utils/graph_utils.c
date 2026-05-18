#include <stdbool.h>
#include <stdlib.h>

bool hasEdge(int point, int playerId, int p, int **grid)
{
    for (int j = 0; j < p; j++)
    {
        if (grid[point][j] == playerId)
        {
            return true;
        }
    }
    return false;
}

bool dfs(int node, int parent, bool visited[], int playerId, int p, int **grid)
{
    visited[node] = true;
    for (int neighbor = 0; neighbor < p; neighbor++)
    {
        if (grid[node][neighbor] != playerId)
            continue;
        if (!visited[neighbor])
        {
            if (dfs(neighbor, node, visited, playerId, p, grid))
            {
                return true;
            }
        }
        else if (neighbor != parent)
        {
            return true;
        }
    }
    return false;
}

bool hasCycle(int playerId, int p, int **grid)
{
    bool visited[p];
    for (int i = 0; i < p; i++)
    {
        visited[i] = false;
    }
    for (int start = 0; start < p; start++)
    {
        if (!visited[start] && hasEdge(start, playerId, p, grid))
        {
            if (dfs(start, -1, visited, playerId, p, grid))
            {
                return true;
            }
        }
    }
    return false;
}
