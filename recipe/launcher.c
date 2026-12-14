// The game's start program: runs ps2run.exe beside it with the game's files, the disc image and the patches.
// build.sh compiles it with ARGS (the command line after ps2run.exe, with %D where this folder goes) and SCALE.
// settings.ini beside it can set scale=1..4.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>

#ifndef ARGS
#error build.sh passes ARGS
#endif
#ifndef SCALE
#define SCALE "2"
#endif

static wchar_t *widen(const char *s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = HeapAlloc(GetProcessHeap(), 0, n * sizeof(wchar_t));
    MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n);
    return w;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show) {
    (void)inst; (void)prev; (void)cmd; (void)show;
    wchar_t dir[MAX_PATH];
    DWORD len = GetModuleFileNameW(NULL, dir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return 1;
    wchar_t *slash = wcsrchr(dir, L'\\');
    if (!slash) return 1;
    slash[1] = 0; // dir ends with a backslash

    // The resolution: settings.ini, else what the build chose.
    wchar_t ini[MAX_PATH + 16], scale[8];
    swprintf(ini, MAX_PATH + 16, L"%lssettings.ini", dir);
    wchar_t *fallback = widen(SCALE);
    GetPrivateProfileStringW(L"game", L"scale", fallback, scale, 8, ini);
    if (scale[0] < L'1' || scale[0] > L'4' || scale[1]) lstrcpyW(scale, fallback);
    SetEnvironmentVariableW(L"PS2_SCALE", scale);

    // The command line, with this folder put in for every %D.
    const wchar_t *args = widen(ARGS);
    size_t dlen = wcslen(dir), size = wcslen(args) + dlen + 64; // the runner's own path first, then each %D
    for (const wchar_t *p = args; *p; p++) if (p[0] == L'%' && p[1] == L'D') size += dlen;
    wchar_t *line = HeapAlloc(GetProcessHeap(), 0, size * sizeof(wchar_t));
    swprintf(line, size, L"\"%lsps2run.exe\" ", dir);
    wchar_t *out = line + wcslen(line);
    for (const wchar_t *p = args; *p; p++) {
        if (p[0] == L'%' && p[1] == L'D') { wmemcpy(out, dir, dlen); out += dlen; p++; }
        else *out++ = *p;
    }
    *out = 0;

    STARTUPINFOW si = { sizeof si };
    PROCESS_INFORMATION pi;
    if (!CreateProcessW(NULL, line, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        MessageBoxW(NULL, L"ps2run.exe couldn't be started. Is the folder complete?", L"Start", MB_ICONERROR);
        return 1;
    }
    // Wait, so a launcher that watches this program knows when the game ends.
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}
