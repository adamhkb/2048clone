#include "2048/Render.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace clone2048 {

static const char* colorFor(int value) {
  if (value == 0) return "\x1b[0m";
  if (value <= 4) return "\x1b[38;5;229m";
  if (value <= 16) return "\x1b[38;5;221m";
  if (value <= 64) return "\x1b[38;5;215m";
  if (value <= 256) return "\x1b[38;5;209m";
  if (value <= 1024) return "\x1b[38;5;203m";
  return "\x1b[38;5;199m";
}

void clearScreen() { std::cout << "\x1b[2J\x1b[H"; }

std::string formatCell(int value, int width) {
  std::ostringstream os;
  if (value == 0) {
    os << std::setw(width) << '.';
    return os.str();
  }
  os << std::setw(width) << value;
  return os.str();
}

void draw(const Game& game, const RenderOptions& opt) {
  clearScreen();
  std::cout << "2048clone  |  Score: " << game.score() << "  Moves: " << game.moves();
  if (game.won()) std::cout << "  |  WON";
  if (game.gameOver()) std::cout << "  |  GAME OVER";
  std::cout << "\n";
  std::cout << "WASD/Arrows: move  |  R: restart  H: help  Q: quit\n\n";

  const auto& b = game.board();
  constexpr int w = 5;
  for (int r = 0; r < Game::kSize; r += 1) {
    for (int c = 0; c < Game::kSize; c += 1) {
      const int v = b[r * Game::kSize + c];
      if (opt.useColor) {
        std::cout << "[" << colorFor(v) << formatCell(v, w) << "\x1b[0m" << "]";
      } else {
        std::cout << "[" << formatCell(v, w) << "]";
      }
    }
    std::cout << "\n";
  }
  std::cout.flush();
}

void drawHelp() {
  clearScreen();
  std::cout << "2048clone Help\n\n";
  std::cout << "- Merge equal tiles by moving them together.\n";
  std::cout << "- Each move spawns a new tile (2 or 4).\n";
  std::cout << "- Reach 2048 to win (you can keep playing).\n\n";
  std::cout << "Controls:\n";
  std::cout << "  W/A/S/D or Arrow Keys: Move\n";
  std::cout << "  R: Restart\n";
  std::cout << "  H: Help\n";
  std::cout << "  Q: Quit\n\n";
  std::cout << "Press any key to return...\n";
  std::cout.flush();
}

}  // namespace clone2048

