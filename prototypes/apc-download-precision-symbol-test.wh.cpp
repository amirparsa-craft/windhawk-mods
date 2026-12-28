// ==WindhawkMod==
// @id              apc-download-precision-symbol-test
// @name            APC Download Precision - Chrome Symbol Test
// @description     Checks whether the Chrome 159 download-row progress method is available through Windhawk symbols.
// @version         0.1.0
// @author          Amirparsa Craft
// @include         chrome.exe
// @architecture    x86-64
// ==/WindhawkMod==

#include <windows.h>
#include <windhawk_utils.h>
#include <cwchar>

static void* g_updateProgressBarSymbol = nullptr;

BOOL Wh_ModInit() {
    // Chrome starts several chrome.exe processes. Only inspect the browser process.
    if (wcsstr(GetCommandLineW(), L"--type=") != nullptr) {
        Wh_Log(L"Skipping non-browser Chrome process.");
        return FALSE;
    }

    HMODULE chromeModule = GetModuleHandleW(L"chrome.dll");
    if (!chromeModule) {
        chromeModule = LoadLibraryW(L"chrome.dll");
    }

    if (!chromeModule) {
        Wh_Log(L"Chrome module chrome.dll was not found.");
        return FALSE;
    }

    const WindhawkUtils::SYMBOL_HOOK hook = {
        {
            L"void __cdecl DownloadBubbleRowView::UpdateProgressBar(void)",
            L"private: void __cdecl DownloadBubbleRowView::UpdateProgressBar(void)"
        },
        &g_updateProgressBarSymbol,
        nullptr,
        true
    };

    const bool lookupSucceeded =
        WindhawkUtils::HookSymbols(chromeModule, &hook, 1);

    if (lookupSucceeded && g_updateProgressBarSymbol) {
        Wh_Log(L"Found DownloadBubbleRowView::UpdateProgressBar at %p.",
               g_updateProgressBarSymbol);
        Wh_Log(L"Chrome symbol test passed. No function was modified.");
        return TRUE;
    }

    Wh_Log(L"DownloadBubbleRowView::UpdateProgressBar symbol was not resolved.");
    Wh_Log(L"Chrome symbol test did not find the expected method. No function was modified.");
    return FALSE;
}

void Wh_ModUninit() {
    Wh_Log(L"APC Download Precision Chrome symbol test unloaded.");
}
