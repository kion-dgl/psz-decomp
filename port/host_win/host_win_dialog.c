#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <stdlib.h>
#include <string.h>
#include "host_mac_dialog.h"

extern int psz_app_main(int argc, char **argv);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    (void)hInst;
    (void)hPrev;
    (void)lpCmd;
    (void)nShow;

    /* Parse the real UTF-16 command line into UTF-8 argv (works reliably on
     * all Windows CRTs including UCRT64 -mwindows, and supports Unicode paths). */
    int wargc = 0;
    LPWSTR *wargv = CommandLineToArgvW(GetCommandLineW(), &wargc);
    if (!wargv || wargc <= 0) {
        char *fallback[2] = { "psz-win.exe", NULL };
        return psz_app_main(1, fallback);
    }

    char **argv = (char **)calloc((size_t)wargc + 1u, sizeof(char *));
    if (!argv) {
        LocalFree(wargv);
        return 1;
    }
    for (int i = 0; i < wargc; i++) {
        int need = WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, NULL, 0, NULL, NULL);
        if (need <= 0) need = 1;
        argv[i] = (char *)calloc((size_t)need, 1u);
        if (argv[i]) {
            WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, argv[i], need, NULL, NULL);
        }
    }
    LocalFree(wargv);

    int rc = psz_app_main(wargc, argv);
    for (int i = 0; i < wargc; i++) free(argv[i]);
    free(argv);
    return rc;
}

int psz_mac_pick_rom_dialog(char *out_path, size_t out_cap) {
    if (!out_path || out_cap == 0) return 0;
    out_path[0] = '\0';

    char buf[1024];
    buf[0] = '\0';
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = "Nintendo DS ROM (*.nds)\0*.nds\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = buf;
    ofn.nMaxFile = (DWORD)sizeof(buf);
    ofn.lpstrTitle = "Phantasy Star Zero - Select Phantasy Star 0 (USA).nds";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) {
        strncpy(out_path, buf, out_cap - 1);
        out_path[out_cap - 1] = '\0';
        return 1;
    }
    return 0;
}

void psz_mac_alert_error(const char *title, const char *message) {
    MessageBoxA(NULL,
                message ? message : "",
                title ? title : "Phantasy Star Zero",
                MB_OK | MB_ICONWARNING);
}

int psz_mac_alert_retry(const char *title, const char *message) {
    int rc = MessageBoxA(NULL,
                         message ? message : "",
                         title ? title : "Unsupported ROM",
                         MB_RETRYCANCEL | MB_ICONWARNING);
    return (rc == IDRETRY) ? 1 : 0;
}

uint32_t *psz_mac_load_png_argb(const char *path, int *out_w, int *out_h) {
    (void)path;
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    return NULL;
}
