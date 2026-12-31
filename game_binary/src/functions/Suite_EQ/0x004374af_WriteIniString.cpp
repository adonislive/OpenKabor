#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*); // 0x005e3224 WritePrivateProfileStringA
#include "EQMisc.h"

// 0x004374af WriteIniString
// Our code's name; no source names this address (Mac's Suite_EQ.o has no such function). The file was named for the
// Win32 call it makes, WritePrivateProfileStringA. Callers: SaveToUIIniFile 0x004374fa, SaveToCustomIniFile 0x0043751e.
// One of the Suite_EQ module's free functions.
int __cdecl WriteIniString(char* section, char* key, char* value, char* fileName) {   // 0x004374af
    return WritePrivateProfileStringA(section, key, value, fileName); // 0x005e3224
}
