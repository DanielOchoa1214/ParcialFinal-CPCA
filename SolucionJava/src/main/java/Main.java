import board.Board;
import java.util.List;
import java.util.Random;
import java.util.Scanner;
import java.util.stream.IntStream;
import player.Player;
import strategies.DefensiveStrategy;
import strategies.GameStrategy;
import strategies.RandomStrategy;
import strategies.SimpleStrategy;

public class Main {

  public static void main(String[] args) throws InterruptedException {

    Scanner scanner = new Scanner(System.in);
    System.out.print("N: ");
    int n = scanner.nextInt();
    System.out.print("M: ");
    int m = scanner.nextInt();
    System.out.print("No. of players: ");
    int playerNum = scanner.nextInt();

    List<GameStrategy> gameStrategies = List.of(
        new RandomStrategy(),
        new SimpleStrategy(),
        new DefensiveStrategy()
    );

    Random random = new Random();

    Board board = new Board(n, m, playerNum);
    List<Player> players = IntStream.range(1, playerNum + 1)
        .mapToObj(i -> new Player(board, gameStrategies.get(random.nextInt(3)), i))
        .toList();

    List<Thread > threads = players.stream()
        .map(player -> Thread.ofVirtual()
            .name("player-", 1)
            .start(player))
        .toList();

    for (Thread thread : threads) {
      thread.join();
    }


    if (board.getWinner() == 0) {
      System.out.println("Game ended in stalemate, no one won!");
    } else {
      System.out.println("Player: " + board.getWinner() + " won!");
    }
    board.printBoard();
  }
}
