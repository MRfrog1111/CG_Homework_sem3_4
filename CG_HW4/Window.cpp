#include "Window.h"

#include <WindowsX.h>

#include "d3dApp.h"

using namespace std;

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
  return Window::GetWindow()->MsgProc(hwnd, msg, wParam, lParam);
}

Window* Window::mWindow = nullptr;
Window* Window::GetWindow() { return mWindow; }

Window::Window(HINSTANCE hInstance, D3DApp* app)
    : mhAppInst(hInstance), mApp(app) {
  assert(mWindow == nullptr);
  assert(mApp != nullptr);
  mWindow = this;
}

Window::~Window() { mWindow = nullptr; }

HINSTANCE Window::AppInst() const { return mhAppInst; }
HWND Window::MainWnd() const { return mhMainWnd; }
int Window::ClientWidth() const { return mClientWidth; }
int Window::ClientHeight() const { return mClientHeight; }

float Window::AspectRatio() const {
  return static_cast<float>(mClientWidth) / mClientHeight;
}

void Window::SetCaption(const std::wstring& caption) {
  mMainWndCaption = caption;
  if (mhMainWnd) SetWindowText(mhMainWnd, mMainWndCaption.c_str());
}

bool Window::Initialize() {
  if (!InitMainWindow()) return false;

  // Инициализируем Direct3D внутри D3DApp
  if (!mApp->Initialize(this)) return false;

  return true;
}

int Window::Run() {
  MSG msg = {0};
  mTimer.Reset();

  while (msg.message != WM_QUIT) {
    if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    } else {
      mTimer.Tick();

      if (!mAppPaused) {
        CalculateFrameStats();
        // Делегируем обновление и отрисовку в D3DApp
        mApp->Update(mTimer);
        mApp->Draw(mTimer);
        mInput.EndFrame();
      } else {
        Sleep(100);
      }
    }
  }

  return (int)msg.wParam;
}

LRESULT Window::MsgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  mInput.ProcessMessage(msg, wParam, lParam);
    switch (msg) {
    case WM_ACTIVATE:
      if (LOWORD(wParam) == WA_INACTIVE) {
        mAppPaused = true;
        mTimer.Stop();
      } else {
        mAppPaused = false;
        mTimer.Start();
      }
      return 0;

    case WM_SIZE:
      mClientWidth = LOWORD(lParam);
      mClientHeight = HIWORD(lParam);
      if (mApp && mApp->IsInitialized()) {
        if (wParam == SIZE_MINIMIZED) {
          mAppPaused = true;
          mMinimized = true;
          mMaximized = false;
        } else if (wParam == SIZE_MAXIMIZED) {
          mAppPaused = false;
          mMinimized = false;
          mMaximized = true;
          mApp->OnResize();
        } else if (wParam == SIZE_RESTORED) {
          if (mMinimized) {
            mAppPaused = false;
            mMinimized = false;
            mApp->OnResize();
          } else if (mMaximized) {
            mAppPaused = false;
            mMaximized = false;
            mApp->OnResize();
          } else if (mResizing) {
            // Ждем WM_EXITSIZEMOVE
          } else {
            mApp->OnResize();
          }
        }
      }
      return 0;

    case WM_ENTERSIZEMOVE:
      mAppPaused = true;
      mResizing = true;
      mTimer.Stop();
      return 0;

    case WM_EXITSIZEMOVE:
      mAppPaused = false;
      mResizing = false;
      mTimer.Start();
      if (mApp) mApp->OnResize();
      return 0;

    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;

    case WM_MENUCHAR:
      return MAKELRESULT(0, MNC_CLOSE);

    case WM_GETMINMAXINFO:
      ((MINMAXINFO*)lParam)->ptMinTrackSize.x = 200;
      ((MINMAXINFO*)lParam)->ptMinTrackSize.y = 200;
      return 0;

    // Проброс ввода в D3DApp
    case WM_LBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_RBUTTONDOWN:
      if (mApp)
        //mApp->OnMouseDown(wParam, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
      return 0;

    case WM_LBUTTONUP:
    case WM_MBUTTONUP:
    case WM_RBUTTONUP:
      if (mApp)
       // mApp->OnMouseUp(wParam, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
      return 0;

    case WM_MOUSEMOVE:
      if (mApp)
      //  mApp->OnMouseMove(wParam, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
      return 0;

    case WM_KEYUP:
      if (wParam == VK_ESCAPE) {
        PostQuitMessage(0);
      } 
      return 0;
  }

  return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool Window::InitMainWindow() {
  WNDCLASS wc;
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.lpfnWndProc = MainWndProc;
  wc.cbClsExtra = 0;
  wc.cbWndExtra = 0;
  wc.hInstance = mhAppInst;
  wc.hIcon = LoadIcon(0, IDI_APPLICATION);
  wc.hCursor = LoadCursor(0, IDC_ARROW);
  wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
  wc.lpszMenuName = 0;
  wc.lpszClassName = L"MainWnd";

  if (!RegisterClass(&wc)) {
    MessageBox(0, L"RegisterClass Failed.", 0, 0);
    return false;
  }

  RECT R = {0, 0, mClientWidth, mClientHeight};
  AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW, false);
  int width = R.right - R.left;
  int height = R.bottom - R.top;

  mhMainWnd = CreateWindow(L"MainWnd", mMainWndCaption.c_str(),
                           WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           width, height, 0, 0, mhAppInst, 0);
  if (!mhMainWnd) {
    MessageBox(0, L"CreateWindow Failed.", 0, 0);
    return false;
  }

  ShowWindow(mhMainWnd, SW_SHOW);
  UpdateWindow(mhMainWnd);

  return true;
}

void Window::CalculateFrameStats() {
  static int frameCnt = 0;
  static float timeElapsed = 0.0f;

  frameCnt++;

  if ((mTimer.TotalTime() - timeElapsed) >= 1.0f) {
    float fps = (float)frameCnt;
    float mspf = 1000.0f / fps;

    wstring windowText = mMainWndCaption + L"    fps: " + to_wstring(fps) +
                         L"   mspf: " + to_wstring(mspf);

    SetWindowText(mhMainWnd, windowText.c_str());

    frameCnt = 0;
    timeElapsed += 1.0f;
  }
}
