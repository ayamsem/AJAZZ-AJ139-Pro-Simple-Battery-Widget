#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <setupapi.h>
#include <wchar.h>

/* Battery percentage property that Windows stores for Bluetooth devices */
static const DEVPROPKEY BATTERY = {{0x104EA319,0x6EE2,0x4701,{0xBD,0x47,0x8D,0xDB,0xF4,0x25,0xBB,0xE5}},2};
static const DEVPROPKEY NAME = {{0xa45c254e,0xdf1c,0x4efd,{0x80,0x20,0x67,0xd1,0x46,0xa8,0x50,0xe0}},14};
BOOL WINAPI SetupDiGetDevicePropertyW(HDEVINFO,PSP_DEVINFO_DATA,const DEVPROPKEY*,DEVPROPTYPE*,PBYTE,DWORD,PDWORD,DWORD);

typedef struct { wchar_t name[128]; int level; } Dev;
static Dev devs[32];
static int count;
static wchar_t chosen[128];
static NOTIFYICONDATAW nid;
static UINT taskbarMsg;

#include "dongle.h"
static void scan(void) {
    count = 0;
    int aj = ajazz();
    if (aj >= 0) { wcscpy(devs[0].name, L"AJ139 Pro mouse (USB)"); devs[0].level = aj; count = 1; }
    HDEVINFO set = SetupDiGetClassDevsW(NULL, NULL, NULL, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (set == INVALID_HANDLE_VALUE) return;
    SP_DEVINFO_DATA d = { sizeof d };
    for (DWORD i = 0; count < 32 && SetupDiEnumDeviceInfo(set, i, &d); i++) {
        DEVPROPTYPE t; BYTE level;
        if (!SetupDiGetDevicePropertyW(set, &d, &BATTERY, &t, &level, 1, NULL, 0) || level > 100) continue;
        Dev *v = &devs[count];
        ZeroMemory(v, sizeof *v);
        if (!SetupDiGetDevicePropertyW(set, &d, &NAME, &t, (PBYTE)v->name, sizeof v->name - 2, NULL, 0))
            wcscpy(v->name, L"Bluetooth device");
        v->level = level;
        count++;
    }
    SetupDiDestroyDeviceInfoList(set);
}

static int pick(void) {
    for (int i = 0; i < count; i++)
        if (chosen[0] && !wcscmp(devs[i].name, chosen)) return i;
    if (chosen[0]) return -1;
    for (int i = 0; i < count; i++)
        if (wcsstr(devs[i].name, L"Mouse") || wcsstr(devs[i].name, L"mouse")) return i;
    return -1;
}

static HICON draw(int level) {
    int s = GetSystemMetrics(SM_CXSMICON);
    wchar_t text[8] = L"?";
    if (level >= 0) swprintf(text, 8, L"%d", level);
    HDC screen = GetDC(NULL), dc = CreateCompatibleDC(screen);
    HBITMAP color = CreateCompatibleBitmap(screen, s, s), mask = CreateBitmap(s, s, 1, 1, NULL);
    HGDIOBJ old = SelectObject(dc, color);
    RECT r = {0, 0, s, s};
    HBRUSH bg = CreateSolidBrush(level < 0 ? RGB(80,80,80) : level <= 20 ? RGB(180,30,30) : RGB(20,110,50));
    FillRect(dc, &r, bg);
    HFONT f = CreateFontW(level == 100 ? s*5/8 : s*7/8, 0,0,0, FW_BOLD, 0,0,0, 0,0,0, NONANTIALIASED_QUALITY, 0, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT); SetTextColor(dc, RGB(255,255,255));
    DrawTextW(dc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont); SelectObject(dc, old);
    ICONINFO ii = { TRUE, 0, 0, mask, color };
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(f); DeleteObject(bg); DeleteObject(color); DeleteObject(mask);
    DeleteDC(dc); ReleaseDC(NULL, screen);
    return icon;
}

static void update(DWORD action) {
    scan();
    int i = pick();
    HICON previous = nid.hIcon;
    nid.hIcon = draw(i < 0 ? -1 : devs[i].level);
    if (i < 0) wcscpy(nid.szTip, L"No mouse battery found. Right-click to choose a device.");
    else swprintf(nid.szTip, 128, L"%.100ls: %d%%", devs[i].name, devs[i].level);
    Shell_NotifyIconW(action, &nid);
    if (previous) DestroyIcon(previous);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    if (m == WM_TIMER) update(NIM_MODIFY);
    else if (m == taskbarMsg) update(NIM_ADD);
    else if (m == WM_APP && (lp == WM_RBUTTONUP || lp == WM_LBUTTONUP)) {
        update(NIM_MODIFY);
        HMENU menu = CreatePopupMenu();
        for (int i = 0; i < count; i++) {
            wchar_t line[160];
            swprintf(line, 160, L"%ls (%d%%)", devs[i].name, devs[i].level);
            AppendMenuW(menu, i == pick() ? MF_CHECKED : 0, 100 + i, line);
        }
        if (!count) AppendMenuW(menu, MF_GRAYED, 0, L"No devices report a battery");
        AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(menu, 0, 1, L"Exit");
        POINT p; GetCursorPos(&p); SetForegroundWindow(w);
        int id = TrackPopupMenu(menu, TPM_RETURNCMD, p.x, p.y, 0, w, NULL);
        DestroyMenu(menu);
        if (id == 1) DestroyWindow(w);
        else if (id >= 100) { wcscpy(chosen, devs[id-100].name); update(NIM_MODIFY); }
    }
    else if (m == WM_DESTROY) { Shell_NotifyIconW(NIM_DELETE, &nid); PostQuitMessage(0); }
    else return DefWindowProcW(w, m, wp, lp);
    return 0;
}

int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR c, int n) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = proc; wc.hInstance = h; wc.lpszClassName = L"MouseBattery";
    RegisterClassW(&wc);
    taskbarMsg = RegisterWindowMessageW(L"TaskbarCreated");
    HWND w = CreateWindowW(wc.lpszClassName, L"", 0, 0,0,0,0, NULL, NULL, h, NULL);
    nid.cbSize = sizeof nid; nid.hWnd = w; nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE; nid.uCallbackMessage = WM_APP;
    update(NIM_ADD);
    SetTimer(w, 1, 60000, NULL);
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) DispatchMessageW(&msg);
    return 0;
}
