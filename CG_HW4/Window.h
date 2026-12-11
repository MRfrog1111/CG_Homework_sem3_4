#pragma once

#if defined(DEBUG) || defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "GameTimer.h"
#include "d3dUtil.h"
#include "InputDevice.h"

class D3DApp;  // Предварительное объявление, чтобы избежать циклического
               // include

class Window {
 public:
  InputDevice* GetInput() { return &mInput; }

  Window(HINSTANCE hInstance, D3DApp* app);
  Window(const Window& rhs) = delete;
  Window& operator=(const Window& rhs) = delete;
  virtual ~Window();

  static Window* GetWindow();

  HINSTANCE AppInst() const;
  HWND MainWnd() const;
  int ClientWidth() const;
  int ClientHeight() const;
  float AspectRatio() const;

  void SetCaption(const std::wstring& caption);

  int Run();
  virtual bool Initialize();
  virtual LRESULT MsgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

 protected:
  bool InitMainWindow();
  void CalculateFrameStats();

 protected:
  InputDevice mInput;
  static Window* mWindow;
  D3DApp* mApp = nullptr;  // Ссылка на графическое приложение

  HINSTANCE mhAppInst = nullptr;
  HWND mhMainWnd = nullptr;
  bool mAppPaused = false;
  bool mMinimized = false;
  bool mMaximized = false;
  bool mResizing = false;

  GameTimer mTimer;

  std::wstring mMainWndCaption = L"d3d App";
  int mClientWidth = 800;
  int mClientHeight = 600;
};
