#include "2048/Game.h"
#include "2048/Input.h"
#include "2048/Render.h"

int main() {
  clone2048::Game game;
  clone2048::Input input;
  clone2048::RenderOptions opt;

  while (true) {
    clone2048::draw(game, opt);
    const auto key = input.readKey();

    if (key == clone2048::Key::Quit) break;
    if (key == clone2048::Key::Restart) {
      game.reset();
      continue;
    }
    if (key == clone2048::Key::Help) {
      clone2048::drawHelp();
      while (input.readKey() == clone2048::Key::None) {
      }
      continue;
    }

    if (key == clone2048::Key::Up) (void)game.move(clone2048::Direction::Up);
    if (key == clone2048::Key::Down) (void)game.move(clone2048::Direction::Down);
    if (key == clone2048::Key::Left) (void)game.move(clone2048::Direction::Left);
    if (key == clone2048::Key::Right) (void)game.move(clone2048::Direction::Right);
  }

  clone2048::clearScreen();
  return 0;
}

