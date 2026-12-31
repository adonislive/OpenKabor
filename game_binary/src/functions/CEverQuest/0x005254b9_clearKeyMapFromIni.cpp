#include <string.h>  // strcpy, strcat (the real C runtime header)
extern char* g_0x00611220[]; // BindList (array of char*)

// 0x005254b9 clearKeyMapFromIni
// Mac __Z19_clearKeyMapFromIniii, PPC _clearKeyMapFromIni__Fii, spelled without their leading _, as its siblings writeKeyMapToIni
// 0x0052505a and readKeyMapFromIni 0x00525520; ours was DeleteKeyBindingFromConfig.
// __cdecl, 2 int args, no this, EBP frame, 256B local buffer
// Calls: strcpy, _strcat, _strcat (conditional), WritePrivateProfileStringA


extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);

void __cdecl clearKeyMapFromIni(int keyBindIndex, int isAlternateBinding)   // 0x005254b9
{
    char keyMapEntryName[256];

    strcpy(keyMapEntryName, "KEYMAP_");  // 0x005c63c0; 0x00611fdc
    strcat(keyMapEntryName, g_0x00611220[keyBindIndex]);  // 0x005c63d0
    if (isAlternateBinding == 1) {
        strcat(keyMapEntryName, "_2");  // 0x005c63d0; 0x00611fd8
    }
    WritePrivateProfileStringA("KeyMaps", keyMapEntryName, 0, ".\\eqclient.ini");  // 0x00611fb4; 0x005fb6d8
}
