#pragma once
#include <Windows.h>
#include <WindowsX.h>

#include <array>

class InputDevice {
 public:
  InputDevice();

  void ProcessMessage(UINT msg, WPARAM wParam, LPARAM lParam);

  void EndFrame();

  bool IsKeyDown(int vKey) const;
  bool IsKeyPressed(int vKey) const;  
  bool IsKeyReleased(int vKey) const;  

  bool IsMouseButtonDown(int button) const; 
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
