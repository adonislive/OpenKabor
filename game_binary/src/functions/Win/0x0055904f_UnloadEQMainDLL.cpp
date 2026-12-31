#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void*); // 0x005e311c FreeLibrary
extern "C" int g_0x00807410;  // new_dll_main (this file zeroes it)
extern "C" int g_0x00807dfc;  // dll_main (this file zeroes it)
extern int g_0x00809480;
#include "EQMisc.h"

// 0x0055904f UnloadEQMainDLL
extern int g_0x00809480;  // g_hEQMainDLL
void __cdecl UnloadEQMainDLL() { int h = g_hEQMainDLL; if (h) { FreeLibrary((void*)h); g_hEQMainDLL = 0; dll_main = 0; new_dll_main = 0; } } // 0x0055904f; 0x00809480, 0x00807dfc, 0x00807410; 0x005e311c
