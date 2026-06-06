#include "2048/Game.h"

#include <array>
#include <iostream>

namespace {

int g_failed = 0;

void expect(bool cond, const char* msg) {
  if (!cond) {
    std::cerr << "FAIL: " << msg << "\n";
    g_failed += 1;
  }
}

void expectEq(const std::array<int, 4>& got, const std::array<int, 4>& want, const char* msg) {
  if (got != want) {
    std::cerr << "FAIL: " << msg << "\n";
    std::cerr << "  got : [" << got[0] << "," << got[1] << "," << got[2] << "," << got[3] << "]\n";
    std::cerr << "  want: [" << want[0] << "," << want[1] << "," << want[2] << "," << want[3] << "]\n";
    g_failed += 1;
  }
}

void test_move_left_should_change_board() {
  clone2048::Game g(/*seed*/ 1);
  clone2048::Game::Board b{};
  b.fill(0);
  b[0] = 2;
  b[1] = 2;
  g.setBoard(b);

  const bool changed = g.move(clone2048::Direction::Left, /*spawn*/ false);
  expect(changed, "move left should report changed");
}

void test_merge_rules_via_move_left_no_spawn() {
  clone2048::Game g(/*seed*/ 1);
  clone2048::Game::Board b{};
  b.fill(0);

  b[0] = 2;
  b[1] = 2;
  b[2] = 2;
  g.setBoard(b);
  (void)g.move(clone2048::Direction::Left, false);
  auto row0 = std::array<int, 4>{g.board()[0], g.board()[1], g.board()[2], g.board()[3]};
  expectEq(row0, {4, 2, 0, 0}, "merge [2,2,2,0] left => [4,2,0,0]");

  b.fill(0);
  b[0] = 2;
  b[1] = 2;
  b[2] = 4;
  b[3] = 4;
  g.setBoard(b);
  (void)g.move(clone2048::Direction::Left, false);
  row0 = {g.board()[0], g.board()[1], g.board()[2], g.board()[3]};
  expectEq(row0, {4, 8, 0, 0}, "merge [2,2,4,4] left => [4,8,0,0]");
}

void test_win_detects_2048() {
  clone2048::Game g(/*seed*/ 1);
  clone2048::Game::Board b{};
  b.fill(0);
  b[0] = 1024;
  b[1] = 1024;
  g.setBoard(b);

  (void)g.move(clone2048::Direction::Left, false);
  expect(g.won(), "game should mark won after producing 2048");
}

void test_game_over_when_no_moves() {
  clone2048::Game g(/*seed*/ 1);
  clone2048::Game::Board b{};
  const int vals[16] = {
      2, 4, 2, 4,  //
      4, 2, 4, 2,  //
      2, 4, 2, 4,  //
      4, 2, 4, 2,  //
  };
  for (int i = 0; i < 16; i += 1) b[i] = vals[i];
  g.setBoard(b);

  expect(g.gameOver(), "gameOver should be true when no moves remain");
}

}  // namespace

int main() {
  test_move_left_should_change_board();
  test_merge_rules_via_move_left_no_spawn();
  test_win_detects_2048();
  test_game_over_when_no_moves();

  if (g_failed == 0) {
    std::cout << "OK\n";
    return 0;
  }

  std::cerr << g_failed << " test(s) failed\n";
  return 1;
}

