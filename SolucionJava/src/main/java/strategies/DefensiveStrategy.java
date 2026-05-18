package strategies;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;

public class DefensiveStrategy implements GameStrategy {

  private final Random random = new Random();

  @Override
  public int[] calculateMove(int[][] board, int playerId) {
    int p = board.length;
    List<int[]> blockCloseMoves = new ArrayList<>();  // bloquea cierre de ciclo de un rival
    List<int[]> blockExtendMoves = new ArrayList<>(); // bloquea extensión de cualquier rival
    List<int[]> ownExtendMoves = new ArrayList<>();   // fallback: extiende propio camino
    List<int[]> allMoves = new ArrayList<>();

    for (int i = 0; i < p; i++) {
      for (int j = i + 1; j < p; j++) {
        if (board[i][j] != 0) continue;
        allMoves.add(new int[]{i, j});

        Set<Integer> opponentsI = getOpponents(i, board, p, playerId);
        Set<Integer> opponentsJ = getOpponents(j, board, p, playerId);

        if (!Collections.disjoint(opponentsI, opponentsJ)) {
          // ambos extremos conectados al mismo rival → bloquea su posible cierre de ciclo
          blockCloseMoves.add(new int[]{i, j});
        } else if (!opponentsI.isEmpty() || !opponentsJ.isEmpty()) {
          // al menos un extremo toca a un rival → bloquea su extensión
          blockExtendMoves.add(new int[]{i, j});
        } else if (isOwnSegment(i, board, p, playerId) || isOwnSegment(j, board, p, playerId)) {
          ownExtendMoves.add(new int[]{i, j});
        }
      }
    }

    if (!blockCloseMoves.isEmpty()) return blockCloseMoves.get(random.nextInt(blockCloseMoves.size()));
    if (!blockExtendMoves.isEmpty()) return blockExtendMoves.get(random.nextInt(blockExtendMoves.size()));
    if (!ownExtendMoves.isEmpty()) return ownExtendMoves.get(random.nextInt(ownExtendMoves.size()));
    if (!allMoves.isEmpty()) return allMoves.get(random.nextInt(allMoves.size()));
    return new int[]{0, 0};
  }

  private Set<Integer> getOpponents(int node, int[][] board, int p, int playerId) {
    Set<Integer> opponents = new HashSet<>();
    for (int j = 0; j < p; j++) {
      int val = board[node][j];
      if (val > 0 && val != playerId) opponents.add(val);
    }
    return opponents;
  }

  private boolean isOwnSegment(int node, int[][] board, int p, int playerId) {
    for (int j = 0; j < p; j++)
      if (board[node][j] == playerId) return true;
    return false;
  }
}
