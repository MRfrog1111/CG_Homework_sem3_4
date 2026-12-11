#pragma once

#if defined(DEBUG) || defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "GameTimer.h"
#include "d3dUtil.h"

// Link necessary d3d12 libraries.
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "D3D12.lib")
#pragma comment(lib, "dxgi.lib")

class Window {
 protected:
  Window(HINSTANCE hInstance);
  Window(const Window& rhs) = delete;
  Window& operator=(const Window& rhs) = delete;
  virtual ~Window();

 public:
  static Window* GetApp();

  HINSTANCE AppInst() const;
  HWND MainWnd() const;
  float AspectRatio() const;

  int Run();

  virtual bool Initialize();
  virtual LRESULT MsgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

 protected:
  virtual void CreateRtvAndDsvDescriptorHeaps();
  virtual void OnResize();
  virtual void Update(const GameTimer& gt) = 0;
  virtual void Draw(const GameTimer& gt) = 0;

  // Convenience overrides for handling mouse input.
  virtual void OnMouseDown(WPARAM btnState, int x, int y) {}
  virtual void OnMouseUp(WPARAM btnState, int x, int y) {}
  virtual void OnMouseMove(WPARAM btnState, int x, int y) {}

 protected:
  bool InitMainWindow();
  void CalculateFrameStats();
 protected:
  static Window* mApp;

  HINSTANCE mhAppInst = nullptr;  // application instance handle
  HWND mhMainWnd = nullptr;       // main window handle
  bool mAppPaused = false;        // is the application paused?
  bool mMinimized = false;        // is the application minimized?
  bool mMaximized = false;        // is the application maximized?
  bool mResizing = false;         // are the resize bars being dragged?
  bool mFullscreenState = false;  // fullscreen enabled

  // Set true to use 4X MSAA (§4.1.8).  The default is false.
  bool m4xMsaaState = false;  // 4X MSAA enabled
  UINT m4xMsaaQuality = 0;    // quality level of 4X MSAA

  // Used to keep track of the “delta-time” and game time (§4.4).
  GameTimer mTimer;

  D3D12_VIEWPORT mScreenViewport;
  D3D12_RECT mScissorRect;

  // Derived class should set these in derived constructor to customize starting
  // values.
  std::wstring mMainWndCaption = L"d3d App";
  D3D_DRIVER_TYPE md3dDriverType = D3D_DRIVER_TYPE_HARDWARE;
  DXGI_FORMAT mBackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
  DXGI_FORMAT mDepthStencilFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
  int mClientWidth = 800;
  int mClientHeight = 600;
};
