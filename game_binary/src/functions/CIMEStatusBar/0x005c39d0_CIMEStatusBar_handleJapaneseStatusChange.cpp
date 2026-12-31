#include "CIMEStatusBar.h"
#include "CLabel.h"

// 0x005c39d0 CIMEStatusBar::handleJapaneseStatusChange (MMOBUGS EQClasses.h:2397): when the status label exists, sets its text from
// the IME's open status (ImmGetContext 0x005c5f48, ImmGetOpenStatus 0x005c5f5a, ImmReleaseContext 0x005c5f36): open, 0x30a2
// (katakana, conversion status bit 0x2) or 0x3042 (hiragana); closed, 'A'; formatted with str_fmt_lc 0x0062c38c (L"%lc")

typedef unsigned short wch_t;

extern "C" __declspec(dllimport) int __cdecl wsprintfW(wch_t*, const wch_t*, ...);
extern "C" void* __stdcall ImmGetContext(void* hwnd);
extern "C" int __stdcall ImmGetOpenStatus(void* himc);
extern "C" int __stdcall ImmReleaseContext(void* hwnd, void* himc);


#include "CXStr.h"



#pragma optimize("t", on)

void CIMEStatusBar::handleJapaneseStatusChange(unsigned long conversionStatus)   // 0x005c39d0
{
    if (StatusLabel) {
        void* hImc = ImmGetContext(hwnd);   // 0x005c5f48
        int openStatus = ImmGetOpenStatus(hImc);   // 0x005c5f5a
        ImmReleaseContext(hwnd, hImc);   // 0x005c5f36

        unsigned short code;
        if (openStatus) {
            if ((conversionStatus & 2) && (conversionStatus & 3))
                code = 0x30a2;
            else
                code = 0x3042;
        } else {
            code = 0x41;
        }

        wch_t buffer[4];
        wsprintfW(buffer, str_fmt_lc, code);
        StatusLabel->SetWindowTextA(buffer);   // CXWnd::SetWindowTextA 0x00402377 (virtual)
    }
}
