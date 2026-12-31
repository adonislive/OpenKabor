#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(char*, char*, char*, char*, int, char*); // 0x005e3218 GetPrivateProfileStringA
#include "EQMisc.h"

// 0x004374c6 ReadIniString
// Our code's name; no source names this address (Mac's Suite_EQ.o has no such function). The file was named for the
// Win32 call it makes, GetPrivateProfileStringA. Callers: LoadStringFromUIIniFile 0x00437542,
// LoadStringFromCustomIniFile 0x00437592. One of the Suite_EQ module's free functions.
int __cdecl ReadIniString(char* section, char* key, char* defaultValue, char* buffer, int size, char* fileName) {   // 0x004374c6
    return GetPrivateProfileStringA(section, key, defaultValue, buffer, size, fileName); // 0x005e3218
}
