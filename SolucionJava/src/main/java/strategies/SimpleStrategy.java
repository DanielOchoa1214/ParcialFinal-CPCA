package strategies;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

public class SimpleStrategy implements GameStrategy {

  private final Random random = new Random();

  @Override
  public int[] calculateMove(int[][] board, int playerId) {
    int p = board.length;
    List<int[]> closingMoves = new ArrayList<>();  // ambos extremos ya tienen segmentos propios
    List<int[]> extendingMoves = new ArrayList<>(); // un extremo tiene segmentos propios
    List<int[]> allMoves = new ArrayList<>();

    for (int i = 0; i < p; i++) {
      for (int j = i + 1; j < p; j++) {
        if (board[i][j] != 0) continue;
        allMoves.add(new int[]{i, j});
        boolean iOwned = isConnected(i, board, p, playerId);
        boolean jOwned = isConnected(j, board, p, playerId);
        if (iOwned && jOwned) closingMoves.add(new int[]{i, j});
        else if (iOwned || jOwned) extendingMoves.add(new int[]{i, j});
      }
    }

    if (!closingMoves.isEmpty()) return closingMoves.get(random.nextInt(closingMoves.size()));
    if (!extendingMoves.isEmpty()) return extendingMoves.get(random.nextInt(extendingMoves.size()));
    if (!allMoves.isEmpty()) return allMoves.get(random.nextInt(allMoves.size()));
    return new int[]{0, 0};
  }

  private boolean isConnected(int node, int[][] board, int p, int playerId) {
    for (int j = 0; j < p; j++)
      if (board[node][j] == playerId) return true;
    return false;
  }
}
