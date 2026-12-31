#include "CIMEStatusBar.h"
#include "CLabel.h"

// 0x005c3960 CIMEStatusBar::handleChineseSimplifiedStatusChange (MMOBUGS EQClasses.h:2395): when the status label exists, sets its
// text to 0x4e2d (Chinese, conversion status bit 0x1: native mode) or 0x82f1 (English), formatted with str_fmt_lc 0x0062c38c (L"%lc")

typedef unsigned short wch_t;

extern "C" __declspec(dllimport) int __cdecl wsprintfW(wch_t*, const wch_t*, ...);


#include "CXStr.h"



#pragma optimize("t", on)

void CIMEStatusBar::handleChineseSimplifiedStatusChange(unsigned long conversionStatus)   // 0x005c3960
{
    if (StatusLabel) {
        // Left on purpose (measured): the status read through volatile; the plain conversionStatus & 1 builds 0 of 4
        unsigned short code = ((*(volatile int*)&conversionStatus) & 1) ? 0x4e2d : 0x82f1;
        wch_t buffer[4];
        wsprintfW(buffer, str_fmt_lc, code);
        StatusLabel->SetWindowTextA(buffer);   // CXWnd::SetWindowTextA 0x00402377 (virtual)
    }
}
