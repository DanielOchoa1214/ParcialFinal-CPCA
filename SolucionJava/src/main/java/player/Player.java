package player;

import board.Board;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.locks.ReentrantLock;
import lombok.RequiredArgsConstructor;
import strategies.GameStrategy;

@RequiredArgsConstructor
public class Player implements Runnable {

  private final int id;
  private final GameStrategy strategy;
  private final Board board;
  private final ReentrantLock lock;
  private final Condition turnCondition;
  private int[] nextMove;

  public Player(Board board, GameStrategy strategy, int playerId) {
    this.id = playerId;
    this.board = board;
    this.strategy = strategy;
    this.lock = board.getLock();
    this.turnCondition = board.getTurnCondition();
    this.nextMove = this.strategy.calculateMove(board.getGrid(), this.id);
  }

  @Override
  public void run() {
    while (!board.isGameOver()) {
      this.nextMove = this.strategy.calculateMove(board.getGrid(), this.id);
      lock.lock();
      try {
        if (board.isGameOver()) break;
        if (board.getCurrentTurn() == id) {
          board.writeSpace(nextMove, id);
        } else {
          turnCondition.await();
        }
      } catch (InterruptedException e) {
        Thread.currentThread().interrupt();
        break;
      } finally {
        lock.unlock();
      }
    }
  }
}
