extern char g_0x00807414; // global flag
#include "CAlarmWnd.h"

// 0x00403d13 CAlarmWnd_Activate
// __thiscall ECX=this, no stack params, void return
// EBP frame, SUB ESP 0x100, GetPrivateProfileStringA call

extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(
    const char*, const char*, const char*, char*, int, const char*);

extern "C" char g_0x005fb6b4; // "Defaults"

#include "CXWnd.h"


void CAlarmWnd::Activate()   // 0x00403d13
{
    char configValue[256];
    if (g_0x00807414 == 0) {
        GetPrivateProfileStringA(
            &g_0x005fb6b4, "ShowAlarmWindow", "true",   // 0x005fb6c0; 0x005fb6d0
            configValue, 0x20, ".\\eqclient.ini");   // 0x005fb6d8
        if (configValue[0] == 't' || configValue[0] == 'T' || configValue[0] == '1') {
            ((CXWnd*)(this))->Show(1, 1); // 0x00572310
            g_0x00807414 = 1;
        }
    }
    Unknown148 = 1;
}
