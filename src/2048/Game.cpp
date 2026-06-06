#include "2048/Game.h"

#include <algorithm>
#include <vector>

namespace clone2048 {

Game::Game(std::uint32_t seed) : rng_(seed) {
  reset();
}

void Game::reset() {
  board_.fill(0);
  score_ = 0;
  moves_ = 0;
  won_ = false;
  spawnRandomTile();
  spawnRandomTile();
}

const Game::Board& Game::board() const { return board_; }

int Game::score() const { return score_; }

int Game::moves() const { return moves_; }

bool Game::won() const { return won_; }

bool Game::gameOver() const { return !canMove(); }

void Game::setBoard(const Board& b) { board_ = b; }

int Game::idx(int row, int col) { return row * kSize + col; }

std::array<int, Game::kSize> Game::readLine(const Board& b, Direction dir, int line) {
  std::array<int, kSize> out{};
  for (int i = 0; i < kSize; i += 1) {
    int r = 0;
    int c = 0;
    switch (dir) {
      case Direction::Left:
        r = line;
        c = i;
        break;
      case Direction::Right:
        r = line;
        c = kSize - 1 - i;
        break;
      case Direction::Up:
        r = i;
        c = line;
        break;
      case Direction::Down:
        r = kSize - 1 - i;
        c = line;
        break;
    }
    out[i] = b[idx(r, c)];
  }
  return out;
}

void Game::writeLine(Board& b, Direction dir, int line, const std::array<int, kSize>& values) {
  for (int i = 0; i < kSize; i += 1) {
    int r = 0;
    int c = 0;
    switch (dir) {
      case Direction::Left:
        r = line;
        c = i;
        break;
      case Direction::Right:
        r = line;
        c = kSize - 1 - i;
        break;
      case Direction::Up:
        r = i;
        c = line;
        break;
      case Direction::Down:
        r = kSize - 1 - i;
        c = line;
        break;
    }
    b[idx(r, c)] = values[i];
  }
}

std::array<int, Game::kSize> Game::mergeLine(const std::array<int, kSize>& line, int* scoreDelta) {
  if (scoreDelta) *scoreDelta = 0;
  std::array<int, kSize> out{};
  out.fill(0);

  std::array<int, kSize> dense{};
  dense.fill(0);
  int n = 0;
  for (int i = 0; i < kSize; i += 1) {
    if (line[i] != 0) dense[n++] = line[i];
  }

  int write = 0;
  for (int read = 0; read < n; read += 1) {
    if (read + 1 < n && dense[read] == dense[read + 1]) {
      const int merged = dense[read] * 2;
      out[write++] = merged;
      if (scoreDelta) *scoreDelta += merged;
      read += 1;
      continue;
    }
    out[write++] = dense[read];
  }

  return out;
}

bool Game::move(Direction dir, bool spawn) {
  Board next = board_;
  bool changed = false;
  int scoreDelta = 0;
  bool produced2048 = false;

  for (int line = 0; line < kSize; line += 1) {
    int delta = 0;
    const auto cur = readLine(board_, dir, line);
    const auto merged = mergeLine(cur, &delta);
    if (merged != cur) changed = true;
    scoreDelta += delta;
    for (int i = 0; i < kSize; i += 1) {
      if (merged[i] == 2048) produced2048 = true;
    }
    writeLine(next, dir, line, merged);
  }

  if (!changed) return false;

  board_ = next;
  score_ += scoreDelta;
  moves_ += 1;
  if (produced2048) won_ = true;
  if (spawn) spawnRandomTile();
  return true;
}

bool Game::canMove() const {
  for (int r = 0; r < kSize; r += 1) {
    for (int c = 0; c < kSize; c += 1) {
      const int v = board_[idx(r, c)];
      if (v == 0) return true;
      if (c + 1 < kSize && v == board_[idx(r, c + 1)]) return true;
      if (r + 1 < kSize && v == board_[idx(r + 1, c)]) return true;
    }
  }
  return false;
}

void Game::spawnRandomTile() {
  std::vector<int> empties;
  empties.reserve(board_.size());
  for (int i = 0; i < static_cast<int>(board_.size()); i += 1) {
    if (board_[i] == 0) empties.push_back(i);
  }
  if (empties.empty()) return;

  std::uniform_int_distribution<int> posDist(0, static_cast<int>(empties.size()) - 1);
  std::uniform_real_distribution<double> tileDist(0.0, 1.0);
  const int pos = empties[posDist(rng_)];
  board_[pos] = tileDist(rng_) < 0.9 ? 2 : 4;
}

}  // namespace clone2048

