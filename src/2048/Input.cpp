#include "2048/Input.h"

#if defined(_WIN32)
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace clone2048 {

Input::Input() { enableRawMode(); }

Input::~Input() { disableRawMode(); }

void Input::enableRawMode() {
#if defined(_WIN32)
  rawEnabled_ = true;
#else
  if (rawEnabled_) return;
  termios t{};
  if (tcgetattr(STDIN_FILENO, &t) != 0) return;
  original_ = t;
  hasOriginal_ = true;

  t.c_lflag &= static_cast<unsigned long>(~(ICANON | ECHO));
  t.c_cc[VMIN] = 1;
  t.c_cc[VTIME] = 0;
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &t) != 0) {
    hasOriginal_ = false;
    return;
  }
  rawEnabled_ = true;
#endif
}

void Input::disableRawMode() {
#if defined(_WIN32)
  rawEnabled_ = false;
#else
  if (!rawEnabled_) return;
  if (hasOriginal_) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_);
    hasOriginal_ = false;
  }
  rawEnabled_ = false;
#endif
}

Key Input::readKey() {
#if defined(_WIN32)
  const int c = _getch();
  if (c == 0 || c == 224) {
    const int ext = _getch();
    if (ext == 72) return Key::Up;
    if (ext == 80) return Key::Down;
    if (ext == 75) return Key::Left;
    if (ext == 77) return Key::Right;
    return Key::None;
  }
  if (c == 'q' || c == 'Q') return Key::Quit;
  if (c == 'r' || c == 'R') return Key::Restart;
  if (c == 'h' || c == 'H') return Key::Help;
  if (c == 'w' || c == 'W') return Key::Up;
  if (c == 's' || c == 'S') return Key::Down;
  if (c == 'a' || c == 'A') return Key::Left;
  if (c == 'd' || c == 'D') return Key::Right;
  return Key::None;
#else
  unsigned char c = 0;
  if (read(STDIN_FILENO, &c, 1) != 1) return Key::None;

  if (c == 'q' || c == 'Q') return Key::Quit;
  if (c == 'r' || c == 'R') return Key::Restart;
  if (c == 'h' || c == 'H') return Key::Help;
  if (c == 'w' || c == 'W') return Key::Up;
  if (c == 's' || c == 'S') return Key::Down;
  if (c == 'a' || c == 'A') return Key::Left;
  if (c == 'd' || c == 'D') return Key::Right;

  if (c == 0x1b) {
    unsigned char seq[2] = {0, 0};
    if (read(STDIN_FILENO, &seq[0], 1) != 1) return Key::None;
    if (read(STDIN_FILENO, &seq[1], 1) != 1) return Key::None;
    if (seq[0] == '[') {
      if (seq[1] == 'A') return Key::Up;
      if (seq[1] == 'B') return Key::Down;
      if (seq[1] == 'C') return Key::Right;
      if (seq[1] == 'D') return Key::Left;
    }
    return Key::None;
  }

  return Key::None;
#endif
}

}  // namespace clone2048
