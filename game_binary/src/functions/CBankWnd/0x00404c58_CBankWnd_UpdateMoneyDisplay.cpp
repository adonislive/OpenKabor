#include "CXWnd.h"
#include "CBankWnd.h"

// 0x00404c58 CBankWnd_UpdateMoneyDisplay

extern "C" int __cdecl sprintf(char*, const char*, ...);

#include "CXStr.h"

#define VF virtual void
#undef VF

#include "EQ_PC.h"


void CBankWnd::UpdateMoneyDisplay()   // 0x00404c58
{
    char buf[256];
    if ((CXWnd*)Money[0]) {
        sprintf(buf, "%d", g_pCharInfo->BankPlatinum);   // 0x005fb348
        ((CXWnd*)Money[0])->SetWindowTextA((const char*)buf);
    }
    if ((CXWnd*)Money[1]) {
        sprintf(buf, "%d", g_pCharInfo->BankGold);   // 0x005fb348
        ((CXWnd*)Money[1])->SetWindowTextA((const char*)buf);
    }
    if ((CXWnd*)Money[2]) {
        sprintf(buf, "%d", g_pCharInfo->BankSilver);   // 0x005fb348
        ((CXWnd*)Money[2])->SetWindowTextA((const char*)buf);
    }
    if ((CXWnd*)Money[3]) {
        sprintf(buf, "%d", g_pCharInfo->BankCopper);   // 0x005fb348
        ((CXWnd*)Money[3])->SetWindowTextA((const char*)buf);
    }
}
