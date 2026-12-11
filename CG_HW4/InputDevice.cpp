#include "InputDevice.h"

InputDevice::InputDevice() {
  mCurrentKeys.fill(false);
  mPrevKeys.fill(false);
  mMouseButtons.fill(false);
}

void InputDevice::ProcessMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    // Клавиатура
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
      if (wParam < 256) mCurrentKeys[wParam] = true;
      break;

    case WM_KEYUP:
    case WM_SYSKEYUP:
      if (wParam < 256) mCurrentKeys[wParam] = false;
      break;

    // Кнопки мыши
    case WM_LBUTTONDOWN:
      mMouseButtons[0] = true;
      break;
    case WM_LBUTTONUP:
      mMouseButtons[0] = false;
      break;
    case WM_RBUTTONDOWN:
      mMouseButtons[1] = true;
      break;
    case WM_RBUTTONUP:
      mMouseButtons[1] = false;
      break;
    case WM_MBUTTONDOWN:
      mMouseButtons[2] = true;
      break;
    case WM_MBUTTONUP:
      mMouseButtons[2] = false;
      break;

    // Движение мыши
    case WM_MOUSEMOVE:
      mMouseX = GET_X_LPARAM(lParam);
      mMouseY = GET_Y_LPARAM(lParam);

      if (mFirstMouse) {
        mLastMouseX = mMouseX;
        mLastMouseY = mMouseY;
        mFirstMouse = false;
      }

      mMouseDeltaX += (mMouseX - mLastMouseX);
      mMouseDeltaY += (mMouseY - mLastMouseY);

      mLastMouseX = mMouseX;
      mLastMouseY = mMouseY;
      break;
  }
}

void InputDevice::EndFrame() {
  // Сохраняем состояние клавиш для отслеживания одиночных нажатий
  mPrevKeys = mCurrentKeys;

  // Обнуляем смещение мыши за прошедший кадр
  mMouseDeltaX = 0;
  mMouseDeltaY = 0;
}

bool InputDevice::IsKeyDown(int vKey) const {
  return (vKey >= 0 && vKey < 256) ? mCurrentKeys[vKey] : false;
}

bool InputDevice::IsKeyPressed(int vKey) const {
  return (vKey >= 0 && vKey < 256) ? (mCurrentKeys[vKey] && !mPrevKeys[vKey])
                                   : false;
}

bool InputDevice::IsKeyReleased(int vKey) const {
  return (vKey >= 0 && vKey < 256) ? (!mCurrentKeys[vKey] && mPrevKeys[vKey])
                                   : false;
}

bool InputDevice::IsMouseButtonDown(int button) const {
  return (button >= 0 && button < 3) ? mMouseButtons[button] : false;
}
