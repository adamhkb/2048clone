#pragma once

#include <array>
#include <cstdint>
#include <random>

namespace clone2048 {

enum class Direction : std::uint8_t { Up, Down, Left, Right };

class Game {
 public:
  static constexpr int kSize = 4;
  using Board = std::array<int, kSize * kSize>;

  explicit Game(std::uint32_t seed = std::random_device{}());

  void reset();
  const Board& board() const;

  int score() const;
  int moves() const;
  bool won() const;
  bool gameOver() const;

  void setBoard(const Board& b);

  bool move(Direction dir, bool spawn = true);

 private:
  static int idx(int row, int col);
  static std::array<int, kSize> readLine(const Board& b, Direction dir, int line);
  static void writeLine(Board& b, Direction dir, int line, const std::array<int, kSize>& values);
  static std::array<int, kSize> mergeLine(const std::array<int, kSize>& line, int* scoreDelta);

  bool canMove() const;
  void spawnRandomTile();

  Board board_{};
  int score_ = 0;
  int moves_ = 0;
  bool won_ = false;
  std::mt19937 rng_;
};

}  // namespace clone2048

