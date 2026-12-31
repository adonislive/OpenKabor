#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileIntA(char*, char*, int, char*); // 0x005e3174 GetPrivateProfileIntA
#include "EQMisc.h"

// 0x004374e3 ReadProfileInt
// Our code's name; no source names this address (Mac's Suite_EQ.o has no such function). The file was GetProfileInt,
// after the Win32 call it makes, GetPrivateProfileIntA. Caller: LoadIntFromUIIniFile 0x0043756d. One of the Suite_EQ
// module's free functions.
int __cdecl ReadProfileInt(char* appName, char* keyName, int defaultValue, char* fileName) {   // 0x004374e3
    return GetPrivateProfileIntA(appName, keyName, defaultValue, fileName); // 0x005e3174
}
