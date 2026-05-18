package utils;

import lombok.AccessLevel;
import lombok.NoArgsConstructor;

@NoArgsConstructor(access = AccessLevel.PRIVATE)
public final class GraphUtils {

  public static boolean hasCycle(int playerId, int p, int[][] grid) {
    boolean[] visited = new boolean[p];
    for (int start = 0; start < p; start++) {
      if (!visited[start] && hasEdge(start, playerId, p, grid))
        if (dfs(start, -1, visited, playerId, p, grid))
          return true;
    }
    return false;
  }

  private static boolean dfs(int node, int parent, boolean[] visited, int playerId, int p, int[][] grid) {
    visited[node] = true;
    for (int neighbor = 0; neighbor < p; neighbor++) {
      if (grid[node][neighbor] != playerId) continue;
      if (!visited[neighbor]) {
        if (dfs(neighbor, node, visited, playerId, p, grid)) {
          return true;
        }
      } else if (neighbor != parent) {
        return true;
      }
    }
    return false;
  }

  private static boolean hasEdge(int point, int playerId, int p, int[][] grid) {
    for (int j = 0; j < p; j++)
      if (grid[point][j] == playerId) return true;
    return false;
  }
}
