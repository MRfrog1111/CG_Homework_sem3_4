#pragma once
#include <Windows.h>
#include <WindowsX.h>

#include <array>

class InputDevice {
 public:
  InputDevice();

  // Вызывается из Window::MsgProc для передачи сообщений
  void ProcessMessage(UINT msg, WPARAM wParam, LPARAM lParam);

  // Вызывается в конце каждого кадра в Window::Run для сброса дельт
  void EndFrame();

  // Методы опроса для D3DApp / игры
  bool IsKeyDown(int vKey) const;
  bool IsKeyPressed(int vKey) const;   // Нажата именно в этом кадре
  bool IsKeyReleased(int vKey) const;  // Отпущена именно в этом кадре

  bool IsMouseButtonDown(int button) const;  // 0 = ЛКМ, 1 = ПКМ, 2 = СКМ
  int GetMouseX() const { return mMouseX; }
  int GetMouseY() const { return mMouseY; }
  int GetMouseDeltaX() const { return mMouseDeltaX; }
  int GetMouseDeltaY() const { return mMouseDeltaY; }

 private:
  std::array<bool, 256> mCurrentKeys{};
  std::array<bool, 256> mPrevKeys{};

  std::array<bool, 3> mMouseButtons{};

  int mMouseX = 0;
  int mMouseY = 0;
  int mLastMouseX = 0;
  int mLastMouseY = 0;
  int mMouseDeltaX = 0;
  int mMouseDeltaY = 0;
  bool mFirstMouse = true;
};
