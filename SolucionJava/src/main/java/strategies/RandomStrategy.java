package strategies;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

public class RandomStrategy implements GameStrategy {

  private final Random random = new Random();

  @Override
  public int[] calculateMove(int[][] board, int playerId) {
    List<int[]> available = new ArrayList<>();
    int p = board.length;

    for (int i = 0; i < p; i++)
      for (int j = i + 1; j < p; j++)
        if (board[i][j] == 0)
          available.add(new int[]{i, j});

    if (available.isEmpty()) return new int[]{0, 0};
    return available.get(random.nextInt(available.size()));
  }
}
