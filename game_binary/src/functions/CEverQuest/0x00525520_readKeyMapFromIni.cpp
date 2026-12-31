// 0x00525520 readKeyMapFromIni
// __cdecl uint readKeyMapFromIni(int keyIndex, int alternate)

#include <string.h>  // _strnicmp, strcpy, strlen, strcat, strcmp, _stricmp (the real C runtime header)
extern "C" char strings_Join[];   // 0x00611eb8 (the block; uses below at offsets into it)
extern char* g_0x00611220[];   // 0x00611220
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*); // 0x005e3218 GetPrivateProfileStringA
}


unsigned int __cdecl readKeyMapFromIni(int keyIndex, int alternate)   // 0x00525520
{
    char iniKey[256];
    char iniValue[256];
    char* cursor;
    int index;
    int code;
    unsigned int result;
    char** keyName;

    result = 0;
    strcpy(iniKey, "KEYMAP_");  // 0x005c63c0; 0x00611fdc
    strcat(iniKey, (g_0x00611220)[keyIndex]);  // 0x005c63d0; 0x00611220
    if (alternate == 1) {
        strcat(iniKey, "_2");  // 0x005c63d0; 0x00611fd8
    }
    iniValue[0] = '\0';
    GetPrivateProfileStringA("KeyMaps", iniKey, strings_Join + 32, iniValue, 0x100, ".\\eqclient.ini"); // 0x005e3218; 0x00611fb4; 0x005fb6d8; 0x00611ed8
    if (strcmp(iniValue, strings_Join + 32) == 0) {  // 0x005c6940; 0x00611ed8
        result = 0xfffffffe;
    }
    else {
        index = 3;
        do {
            if (_strnicmp(iniValue, "SHIFT+", 6) == 0) {  // 0x005d6660; 0x00611fd0
                result |= 0x10000000;
                cursor = iniValue + 6;
                strcpy(iniValue, cursor);  // 0x005c63c0
            }
            else if (_strnicmp(iniValue, "CONTROL+", 8) == 0) {  // 0x005d6660; 0x00611fc4
                result |= 0x20000000;
                cursor = iniValue + 8;
                strcpy(iniValue, cursor);  // 0x005c63c0
            }
            else if (_strnicmp(iniValue, "ALT+", 4) == 0) {  // 0x005d6660; 0x00611fbc
                result |= 0x40000000;
                cursor = iniValue + 4;
                strcpy(iniValue, cursor);  // 0x005c63c0
            }
            index--;
        } while (index != 0);
        cursor = iniValue;
        index = strlen(cursor);  // 0x005c69d0
        if (index == 1) {
            for (index = 0, cursor = (char*)((char*)g_0x00611220 + 512); (int)cursor < (int)((char*)g_0x00611220 + 888); cursor += 8, index++) {   // 0x00611420; 0x00611598
                if (*cursor == iniValue[0]) {
                    result += ((int*)((char*)g_0x00611220 + 516))[index * 2];   // 0x00611424
                    break;
                }
            }
            if (index == 0x2f) {
                result = 0xffffffff;
            }
        }
        else {
            for (index = 0, keyName = (char**)((char*)g_0x00611220 + 892); (int)keyName < (int)((char*)g_0x00611220 + 1324); keyName += 2, index++) {   // 0x0061159c; 0x0061174c
                if (_stricmp(*keyName, iniValue) == 0) {  // 0x005ca3d0
                    code = ((int*)((char*)g_0x00611220 + 888))[index * 2];   // 0x00611598
                    if (code == -1) {
                        result |= code;
                    }
                    else {
                        result += code;
                    }
                    break;
                }
            }
            if (index == 0x36) {
                result = 0xffffffff;
            }
        }
    }
    return result;
}
