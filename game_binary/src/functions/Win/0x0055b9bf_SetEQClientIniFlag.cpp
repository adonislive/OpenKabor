#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*); // 0x005e3224 WritePrivateProfileStringA
#include "EQMisc.h"

// 0x0055b9bf SetEQClientIniFlag
void __cdecl SetEQClientIniFlag(char* section, char* key, char* value) {   // 0x0055b9bf
    WritePrivateProfileStringA(section, key, value, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8
}
