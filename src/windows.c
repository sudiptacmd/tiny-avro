#define UNICODE
#define _UNICODE
#include "core.h"
#include <windows.h>

static HWND host, popup, owner;
static WCHAR path[MAX_PATH];
static NOTIFYICONDATAW icon;
static Word word;
static UINT restart;
static bool down[256];
static void status(DWORD op) {
  icon.hIcon =
      LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(enabled ? 101 : 102));
  lstrcpyW(icon.szTip,
           enabled ? L"tiny-avro  •  Bangla" : L"tiny-avro  •  English");
  if (!Shell_NotifyIconW(op, &icon) && op == NIM_MODIFY)
    Shell_NotifyIconW(NIM_ADD, &icon);
}
// Subscribe only during composition. No periodic timer wakes an idle process.
static HWINEVENTHOOK focus_hook, foreground_hook;
static void clear(void) {
  if (focus_hook)
    UnhookWinEvent(focus_hook);
  if (foreground_hook)
    UnhookWinEvent(foreground_hook);
  focus_hook = foreground_hook = NULL;
  word.len = 0;
  ShowWindow(popup, SW_HIDE);
}
static int convert(WCHAR *s, bool ansi) {
  char *p = render(&word, ansi);
  int n = MultiByteToWideChar(CP_UTF8, 0, p, -1, s, 2048);
  ta_free(p);
  return n ? n - 1 : 0;
}
static void CALLBACK focus_changed(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                                   LONG object, LONG child, DWORD thread,
                                   DWORD time) {
  GUITHREADINFO info = {.cbSize = sizeof info};
  if (word.len && (!GetGUIThreadInfo(0, &info) || info.hwndFocus != owner))
    clear();
}

static void preview(GUITHREADINFO *info) {
  if (!word.len) {
    clear();
    return;
  }
  if (!focus_hook)
    focus_hook = SetWinEventHook(
        EVENT_OBJECT_FOCUS, EVENT_OBJECT_FOCUS, NULL, focus_changed, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  if (!foreground_hook)
    foreground_hook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, NULL, focus_changed,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  WCHAR s[2048] = {0};
  convert(s, false);
  SetWindowTextW(popup, s);
  POINT pt = {info->rcCaret.left, info->rcCaret.bottom};
  if (info->hwndCaret)
    ClientToScreen(info->hwndCaret, &pt);
  else
    GetCursorPos(&pt);
  RECT area;
  SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
  SetWindowPos(popup, HWND_TOPMOST, max(area.left, min(pt.x, area.right - 320)),
               min(pt.y + 12, area.bottom - 40), 320, 40,
               SWP_SHOWWINDOW | SWP_NOACTIVATE);
}
static bool commit(void) {
  if (!word.len)
    return true;
  WCHAR s[2048];
  int n = convert(s, bijoy);
  INPUT events[4096] = {0};
  for (int i = 0; i < n; i++) {
    INPUT *p = &events[i * 2];
    p->type = INPUT_KEYBOARD;
    p->ki.wScan = s[i];
    p->ki.dwFlags = KEYEVENTF_UNICODE;
    p[1] = *p;
    p[1].ki.dwFlags |= KEYEVENTF_KEYUP;
  }
  if (n && SendInput(n * 2, events, sizeof(INPUT)) != (UINT)n * 2) {
    MessageBeep(MB_ICONWARNING);
    clear();
    return false;
  }
  clear();
  return true;
}
static bool held(int k) { return GetAsyncKeyState(k) < 0; }
static bool process(KBDLLHOOKSTRUCT *ev) {
  if (!enabled && ev->vkCode != (DWORD)hot)
    return false;
  int k = ev->vkCode;
  if (k == VK_SHIFT || k == VK_CONTROL || k == VK_MENU ||
      (k >= VK_LSHIFT && k <= VK_RMENU))
    return false;
  GUITHREADINFO info = {.cbSize = sizeof info};
  if (!GetGUIThreadInfo(0, &info) || !info.hwndFocus) {
    clear();
    return false;
  }
  if (owner != info.hwndFocus) {
    clear();
    owner = info.hwndFocus;
  }
  int m = (held(VK_CONTROL) ? CTRL : 0) | (held(VK_MENU) ? ALT : 0) |
          (held(VK_SHIFT) ? SHIFT : 0);
  if (k == hot && m == mods) {
    if (!down[k]) {
      commit();
      enabled = !enabled;
      status(NIM_MODIFY);
    }
    return true;
  }
  if (!enabled)
    return false;
  WCHAR cls[64] = {0};
  GetClassNameW(owner, cls, 64);
  if ((!lstrcmpiW(cls, L"Edit") || !_wcsnicmp(cls, L"RichEdit", 8)) &&
      (GetWindowLongPtrW(owner, GWL_STYLE) & ES_PASSWORD)) {
    clear();
    return false;
  }
  bool altgr = layout && held(VK_RMENU);
  if (held(VK_LWIN) || held(VK_RWIN) || (!altgr && (m & (CTRL | ALT)))) {
    commit();
    return false;
  }
  if (k == VK_ESCAPE && word.len) {
    clear();
    return true;
  }
  if (k == VK_BACK && word.len) {
    word.len--;
    preview(&info);
    return true;
  }
  BYTE state[256] = {0};
  state[VK_SHIFT] = m & SHIFT ? 128 : 0;
  state[VK_CAPITAL] = GetKeyState(VK_CAPITAL) & 1;
  state[VK_NUMLOCK] = 1;
  WCHAR out[8];
  int n = ToUnicodeEx(k, ev->scanCode, state, out, 8, 4, GetKeyboardLayout(0));
  if (n == 1 && out[0] >= 33 && out[0] <= 126) {
    if (word.len == sizeof word.keys)
      commit();
    word.keys[word.len++] = out[0] | (altgr ? 128 : 0);
    preview(&info);
    return true;
  }
  if (word.len) {
    commit();
    // Queue the delimiter after the composed word.
    INPUT end = {.type = INPUT_KEYBOARD};
    end.ki.wVk = k;
    end.ki.wScan = ev->scanCode;
    if (ev->flags & LLKHF_EXTENDED)
      end.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    INPUT pair[2] = {end, end};
    pair[1].ki.dwFlags |= KEYEVENTF_KEYUP;
    return SendInput(2, pair, sizeof end) == 2;
  }
  return false;
}
static LRESULT CALLBACK hook(int code, WPARAM msg, LPARAM data) {
  KBDLLHOOKSTRUCT *ev = (void *)data;
  if (code == HC_ACTION && !(ev->flags & LLKHF_INJECTED) && ev->vkCode < 256) {
    int k = ev->vkCode;
    if (ev->flags & LLKHF_UP) {
      bool consume = down[k];
      down[k] = false;
      if (consume)
        return 1;
    } else if (process(ev)) {
      down[k] = true;
      return 1;
    }
  }
  return CallNextHookEx(NULL, code, msg, data);
}
static LRESULT CALLBACK window(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
  if (restart && msg == restart && icon.hWnd) {
    status(NIM_ADD);
    return 0;
  }
  if (msg == WM_APP + 1) {
    if (lp == WM_LBUTTONUP) {
      clear();
      enabled = !enabled;
      status(NIM_MODIFY);
    }
    if (lp == WM_RBUTTONUP) {
      HMENU menu = CreatePopupMenu();
      AppendMenuW(menu, enabled ? MF_CHECKED : 0, 1, L"Bangla");
      AppendMenuW(menu, bijoy ? MF_CHECKED : 0, 2, L"Bijoy 2000 (ANSI)");
      AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
      for (int i = 0; i < COUNT; i++)
        AppendMenuA(menu, layout == i ? MF_CHECKED : 0, 10 + i, layouts[i]);
      AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
      AppendMenuW(menu, 0, 4, L"Edit settings...");
      AppendMenuW(menu, 0, 5, L"About tiny-avro");
      AppendMenuW(menu, 0, 3, L"Quit tiny-avro");
      POINT pt;
      GetCursorPos(&pt);
      SetForegroundWindow(h);
      int id = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y,
                              0, h, NULL);
      DestroyMenu(menu);
      clear();
      if (id == 1)
        enabled = !enabled;
      if (id == 2)
        bijoy = !bijoy;
      if (id == 4) {
        if (!path[0] || (INT_PTR)ShellExecuteW(h, L"open", path, NULL, NULL,
                                               SW_SHOWNORMAL) <= 32)
          MessageBoxW(
              h, L"Open settings.ini next to tiny-avro.exe in a text editor.",
              L"tiny-avro", MB_OK);
      }
      if (id == 5)
        MessageBoxW(h,
                    L"tiny-avro 0.1.0\nBengali keyboard for Windows and "
                    L"Linux\n\nGPL-3.0-only\ngithub.com/sudiptacmd/tiny-avro",
                    L"About tiny-avro", MB_OK);
      if (id == 3)
        PostQuitMessage(0);
      if (id >= 10 && id < 10 + COUNT)
        layout = id - 10;
      status(NIM_MODIFY);
    }
    return 0;
  }
  return DefWindowProcW(h, msg, wp, lp);
}
// A missing font can silently resolve to a face without Bengali glyphs.
static HFONT preview_font(void) {
  const WCHAR *faces[] = {L"Nirmala UI", L"Noto Sans Bengali", L"Vrinda"};
  HDC dc = GetDC(popup);
  HFONT font = NULL;
  for (size_t i = 0; i < sizeof faces / sizeof *faces; ++i) {
    font = CreateFontW(-24, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                       0, 0, faces[i]);
    if (!font)
      continue;
    HGDIOBJ old = SelectObject(dc, font);
    WORD glyph = 0xffff;
    GetGlyphIndicesW(dc, L"ক", 1, &glyph, GGI_MARK_NONEXISTING_GLYPHS);
    SelectObject(dc, old);
    if (glyph != 0xffff && glyph != 0)
      break;
    DeleteObject(font);
    font = NULL;
  }
  ReleaseDC(popup, dc);
  return font;
}

int WINAPI WinMain(HINSTANCE app, HINSTANCE prev, LPSTR args, int show) {
  if (!CreateMutexW(NULL, FALSE, L"Local\\tiny-avro") ||
      GetLastError() == ERROR_ALREADY_EXISTS)
    return 1;
  DWORD len = GetModuleFileNameW(NULL, path, MAX_PATH);
  if (len && len < MAX_PATH - 14) {
    WCHAR *slash = wcsrchr(path, L'\\');
    if (slash) {
      wcscpy(slash + 1, L"settings.ini");
      config(_wfopen(path, L"r"));
    } else
      path[0] = 0;
  } else
    path[0] = 0;
  WNDCLASSW wc = {.lpfnWndProc = window,
                  .hIcon = LoadIconW(app, MAKEINTRESOURCEW(101)),
                  .hInstance = app,
                  .lpszClassName = L"TinyAvro"};
  RegisterClassW(&wc);
  restart = RegisterWindowMessageW(L"TaskbarCreated");
  host = CreateWindowW(wc.lpszClassName, L"tiny-avro", 0, 0, 0, 0, 0, NULL,
                       NULL, app, NULL);
  popup = CreateWindowExW(
      WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"STATIC", L"",
      WS_POPUP | WS_BORDER | SS_CENTER | SS_CENTERIMAGE | SS_NOPREFIX, 0, 0, 0,
      0, NULL, NULL, app, NULL);
  HFONT font = preview_font();
  SendMessageW(popup, WM_SETFONT, (WPARAM)font, 0);
  icon.cbSize = sizeof icon;
  icon.hWnd = host;
  icon.uID = 1;
  icon.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
  icon.uCallbackMessage = WM_APP + 1;
  if (!host || !popup)
    return 1;
  // Explorer can start later and at a lower integrity level than the app.
  // Allow just its tray recreation broadcast, without a polling timer.
  if (restart)
    ChangeWindowMessageFilterEx(host, restart, MSGFLT_ALLOW, NULL);
  status(NIM_ADD);
  HHOOK listener = SetWindowsHookExW(WH_KEYBOARD_LL, hook, app, 0);
  if (!listener) {
    Shell_NotifyIconW(NIM_DELETE, &icon);
    return 1;
  }
  MSG msg;
  while (GetMessageW(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  clear();
  UnhookWindowsHookEx(listener);
  Shell_NotifyIconW(NIM_DELETE, &icon);
  return 0;
}
