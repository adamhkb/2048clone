#pragma once

#include <cstdint>

#if !defined(_WIN32)
#include <termios.h>
#endif

namespace clone2048 {

enum class Key : std::uint8_t {
  None,
  Up,
  Down,
  Left,
  Right,
  Restart,
  Help,
  Quit,
};

class Input {
 public:
  Input();
  ~Input();

  Input(const Input&) = delete;
  Input& operator=(const Input&) = delete;

  Key readKey();

 private:
  void enableRawMode();
  void disableRawMode();

  bool rawEnabled_ = false;
#if !defined(_WIN32)
  termios original_{};
  bool hasOriginal_ = false;
#endif
};

}  // namespace clone2048
