#pragma once

#include <string>

#include "2048/Game.h"

namespace clone2048 {

struct RenderOptions {
  bool useColor = true;
};

void clearScreen();
std::string formatCell(int value, int width);
void draw(const Game& game, const RenderOptions& opt);
void drawHelp();

}  // namespace clone2048

