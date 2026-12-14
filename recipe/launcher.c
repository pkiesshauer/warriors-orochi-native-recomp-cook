// The game's start program and its settings window, from one source.
//  - Built plain, it runs ps2run.exe beside it with the game's files, the disc image and the patches, and with the choices in
//    settings.ini beside it.
//  - Built with -DSETTINGS_WINDOW, it shows those choices in a small window and writes settings.ini (Save, or Save and play).
// build.sh compiles it with ARGS (the command line after ps2run.exe, with %D where this folder goes), TITLE, START_EXE (the
// start program's file name) and WIDE (1 when a widescreen patch is built in).
#define WIN32_LEAN_AND_MEAN
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <wchar.h>

#ifndef ARGS
#error build.sh passes ARGS
#endif
#ifndef TITLE
#define TITLE "PS2 game"
#endif
#ifndef START_EXE
#define START_EXE "Play.exe"
#endif
#ifndef WIDE
#define WIDE 0
#endif

static wchar_t dir[MAX_PATH], ini[MAX_PATH + 16];

static wchar_t *widen(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = HeapAlloc(GetProcessHeap(), 0, n * sizeof(wchar_t));
    MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n);
    return w;
}

static int find_dir(void) {
    DWORD len = GetModuleFileNameW(NULL, dir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return 0;
    wchar_t *slash = wcsrchr(dir, L'\\');
    if (!slash) return 0;
    slash[1] = 0; // dir ends with a backslash
    swprintf(ini, MAX_PATH + 16, L"%lssettings.ini", dir);
    return 1;
}

// The settings: key in settings.ini, label, a line of help, and the choices (value, text). The first choice is the default.
typedef struct { const wchar_t *value, *text; } Choice;
typedef struct { const wchar_t *key, *label, *help; Choice choices[5]; } Setting;
static const Setting settings[] = {
    { L"scale", L"Resolution", L"Higher is sharper and needs a stronger graphics card.",
      { { L"2", L"2\x00D7 (1280\x00D7" L"896)" }, { L"1", L"PlayStation 2 (640\x00D7" L"448)" }, { L"3", L"3\x00D7 (1920\x00D7" L"1344)" }, { L"4", L"4\x00D7 (2560\x00D7" L"1792)" } } },
    { L"sharp", L"Text and menus", L"How upscaled text, icons and menus are smoothed.",
      { { L"1", L"Sharp" }, { L"0", L"Soft" }, { L"2", L"Sharpest" } } },
    { L"display", L"Display", L"F11 switches while the game runs.",
      { { L"window", L"Window" }, { L"fullscreen", L"Full screen" } } },
    { L"api", L"Graphics", L"Automatic tries DirectX 12 first, then Vulkan.",
      { { L"auto", L"Automatic" }, { L"dx12", L"DirectX 12" }, { L"vulkan", L"Vulkan" } } },
    { L"speed", L"Speed-up", L"For scenes that slow down on a real PS2 too. Needs a faster PC.",
      { { L"100", L"Off (like the PS2)" }, { L"150", L"1.5\x00D7" }, { L"200", L"2\x00D7" } } },
};
#define COUNT (int)(sizeof settings / sizeof settings[0])

static void read_setting(const Setting *s, wchar_t *out, int size) {
    GetPrivateProfileStringW(L"game", s->key, s->choices[0].value, out, size, ini);
    for (int c = 0; c < 5 && s->choices[c].value; c++)
        if (!lstrcmpW(out, s->choices[c].value)) return;
    lstrcpynW(out, s->choices[0].value, size); // unknown: the default
}

#ifndef SETTINGS_WINDOW

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show) {
    (void)inst; (void)prev; (void)cmd; (void)show;
    if (!find_dir()) return 1;
    wchar_t value[32];
    read_setting(&settings[0], value, 32); SetEnvironmentVariableW(L"PS2_SCALE", value);
    read_setting(&settings[1], value, 32); SetEnvironmentVariableW(L"PS2_SHARP_2D", value);
    read_setting(&settings[3], value, 32); if (lstrcmpW(value, L"auto")) SetEnvironmentVariableW(L"PS2_GPU_BACKEND", value);
    read_setting(&settings[4], value, 32); if (lstrcmpW(value, L"100")) SetEnvironmentVariableW(L"PS2_EE_SPEED", value);
    read_setting(&settings[2], value, 32);
    const wchar_t *display = lstrcmpW(value, L"fullscreen") ? L" --window" : L" --fullscreen";

    // The command line, with this folder put in for every %D.
    const wchar_t *args = widen(ARGS);
    size_t dlen = wcslen(dir), size = wcslen(args) + dlen + 64; // the runner's own path first, then each %D, then the display
    for (const wchar_t *p = args; *p; p++) if (p[0] == L'%' && p[1] == L'D') size += dlen;
    wchar_t *line = HeapAlloc(GetProcessHeap(), 0, size * sizeof(wchar_t));
    swprintf(line, size, L"\"%lsps2run.exe\" ", dir);
    wchar_t *out = line + wcslen(line);
    for (const wchar_t *p = args; *p; p++) {
        if (p[0] == L'%' && p[1] == L'D') { wmemcpy(out, dir, dlen); out += dlen; p++; }
        else *out++ = *p;
    }
    *out = 0;
    wcscat(line, display);

    STARTUPINFOW si = { sizeof si };
    PROCESS_INFORMATION pi;
    if (!CreateProcessW(NULL, line, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        MessageBoxW(NULL, L"ps2run.exe couldn't be started. Is the game folder complete?", widen(TITLE), MB_ICONERROR);
        return 1;
    }
    // Wait, so a program that watches this one knows when the game ends.
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}

#else // the settings window

enum { ID_SAVE = 10, ID_PLAY = 11, ID_CANCEL = 12, ID_COMBO = 100 }; // clear of IDOK and IDCANCEL (1, 2)
#define ROW 76
static HWND combos[COUNT];
static HFONT font, bold;
static int dpi = 96;
static int S(int v) { return MulDiv(v, dpi, 96); }

static void save(void) {
    for (int i = 0; i < COUNT; i++) {
        int c = (int)SendMessageW(combos[i], CB_GETCURSEL, 0, 0);
        if (c < 0) c = 0;
        WritePrivateProfileStringW(L"game", settings[i].key, settings[i].choices[c].value, ini);
    }
}

static HWND add(HWND parent, const wchar_t *cls, const wchar_t *text, DWORD style, int x, int y, int w, int h, int id, HFONT f) {
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, S(x), S(y), S(w), S(h), parent, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)f, TRUE);
    return c;
}

static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        int y = 16;
        for (int i = 0; i < COUNT; i++) {
            const Setting *s = &settings[i];
            add(w, L"STATIC", s->label, 0, 20, y + 4, 130, 20, -1, bold);
            combos[i] = add(w, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL, 150, y, 300, 200, ID_COMBO + i, font);
            wchar_t value[32];
            read_setting(s, value, 32);
            for (int c = 0; c < 5 && s->choices[c].value; c++) {
                SendMessageW(combos[i], CB_ADDSTRING, 0, (LPARAM)s->choices[c].text);
                if (!lstrcmpW(value, s->choices[c].value)) SendMessageW(combos[i], CB_SETCURSEL, c, 0);
            }
            add(w, L"STATIC", s->help, 0, 150, y + 32, 300, 36, -1, font);
            y += ROW;
        }
        add(w, L"STATIC", WIDE ? L"Widescreen (16:9) is built in. To turn it off, build again in Recomp Cook with Widescreen unticked."
                               : L"Widescreen isn't built in: PCSX2 had no widescreen patch for this game, or it was unticked in Recomp Cook.",
            0, 20, y + 4, 430, 36, -1, font);
        y += 52;
        add(w, L"BUTTON", L"Cancel", WS_TABSTOP, 20, y, 90, 30, ID_CANCEL, font);
        add(w, L"BUTTON", L"Save", WS_TABSTOP, 236, y, 90, 30, ID_SAVE, font);
        add(w, L"BUTTON", L"Save and play", WS_TABSTOP | BS_DEFPUSHBUTTON, 336, y, 114, 30, ID_PLAY, font);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_SAVE: save(); DestroyWindow(w); return 0;
        case ID_PLAY: {
            save();
            wchar_t exe[MAX_PATH + 64];
            swprintf(exe, MAX_PATH + 64, L"%ls%ls", dir, widen(START_EXE));
            ShellExecuteW(NULL, L"open", exe, NULL, dir, SW_SHOWNORMAL);
            DestroyWindow(w);
            return 0;
        }
        case ID_CANCEL: case IDCANCEL: DestroyWindow(w); return 0;
        }
        break;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show) {
    (void)prev; (void)cmd;
    if (!find_dir()) return 1;
    SetProcessDPIAware();
    HDC screen = GetDC(NULL); dpi = GetDeviceCaps(screen, LOGPIXELSY); ReleaseDC(NULL, screen);
    INITCOMMONCONTROLSEX icc = { sizeof icc, ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);
    NONCLIENTMETRICSW m = { sizeof m };
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof m, &m, 0);
    font = CreateFontIndirectW(&m.lfMessageFont);
    m.lfMessageFont.lfWeight = FW_SEMIBOLD;
    bold = CreateFontIndirectW(&m.lfMessageFont);

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = proc; wc.hInstance = inst; wc.lpszClassName = L"Settings";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    RegisterClassW(&wc);
    wchar_t title[256];
    swprintf(title, 256, L"%ls: settings", widen(TITLE));
    RECT r = { 0, 0, S(470), S(16 + COUNT * ROW + 52 + 46) };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);
    HWND w = CreateWindowW(L"Settings", title, style, CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, NULL, NULL, inst, NULL);
    ShowWindow(w, show);
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        if (IsDialogMessageW(w, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

#endif
