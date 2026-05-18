package board;

import java.util.Arrays;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.locks.ReentrantLock;
import lombok.Getter;
import utils.GraphUtils;

@Getter
public class Board {
  private final int rows;
  private final int cols;
  private final int p;
  private final int[][] grid;
  private final int playersNum;
  private int currentTurn;
  private boolean gameOver;
  private int winner;

  private final ReentrantLock lock;
  private final Condition turnCondition;

  public Board(int n, int m, int playersNum) {
    this.rows = n;
    this.cols = m;
    this.p = n * m;
    this.grid = new int[p][p];
    buildGrid(n, m, p);
    this.playersNum = playersNum;
    this.currentTurn = 1;
    this.gameOver = false;
    this.lock = new ReentrantLock();
    this.turnCondition = this.lock.newCondition();
    this.winner = 0;
  }

  public void writeSpace(int[] move, int playerId) {
    applyMove(move, playerId);
    gameOver = isGameOver(playerId);
    if (GraphUtils.hasCycle(playerId, this.p, this.grid)) this.winner = playerId;
    currentTurn = (currentTurn % playersNum) + 1;
    turnCondition.signalAll();
  }

  public void printBoard() {
    StringBuilder sb = new StringBuilder();
    for (int r = 0; r < rows; r++) {
      // Fila de puntos y segmentos horizontales
      for (int c = 0; c < cols; c++) {
        sb.append("•");
        if (c < cols - 1) {
          int val = grid[r * cols + c][r * cols + c + 1];
          if (val == 0)       sb.append("---");
          else if (val > 0)   sb.append("-").append(val).append("-");
        }
      }
      sb.append("\n");

      // Fila de segmentos verticales (excepto tras la última fila de puntos)
      if (r < rows - 1) {
        for (int c = 0; c < cols; c++) {
          int val = grid[r * cols + c][(r + 1) * cols + c];
          if (val == 0)       sb.append("|");
          else if (val > 0)   sb.append(val);
          else                sb.append(" ");
          if (c < cols - 1)   sb.append("   "); // alineación con "---"
        }
        sb.append("\n");
      }
    }
    System.out.print(sb);
  }

  private void buildGrid(int n, int m, int p) {
    for (int[] row : grid)
      Arrays.fill(row, -1);

    for (int point = 0; point < p; point++) {
      int row = point / m;
      int column = point % m;

      if (column + 1 < m) {
        int neighbor = point + 1;
        grid[point][neighbor] = 0;
        grid[neighbor][point] = 0;
      }

      if (row + 1 < n) {
        int neighbor = point + m;
        grid[point][neighbor] = 0;
        grid[neighbor][point] = 0;
      }
    }
  }

  private boolean applyMove(int[] move, int playerId) {
    if (grid[move[0]][move[1]] != 0) return false;
    grid[move[0]][move[1]] = playerId;
    grid[move[1]][move[0]] = playerId;
    return true;
  }

  private boolean isGameOver(int playerId){
    return GraphUtils.hasCycle(playerId, this.p, this.grid) || isBoardFull();
  }

  private boolean isBoardFull() {
    for (int point = 0; point < p; point++) {
      int row = point / cols;
      int column = point % cols;

      if (column + 1 < cols) {
        int neighbor = point + 1;
        if (grid[point][neighbor] == 0) return false;
      }

      if (row + 1 < rows) {
        int neighbor = point + cols;
        if (grid[point][neighbor] == 0) return false;

      }
    }
    return true;
  }
}
