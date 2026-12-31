// 0x00537b23 ConvertNameToLocal  __cdecl(char* nameString)
#include <string.h>  // strlen, strncpy, strcmp, strncmp (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char strings_EqOptions1[];   // 0x00612978 (the block; uses below at offsets into it)
extern "C" {
}

void __cdecl ConvertNameToLocal(char* nameString)   // 0x00537b23
{
    char tempBuffer[64];
    char baseName[64];
    char* suffix;

    if (nameString == 0) {
        return;
    }
    suffix = nameString + strlen(nameString) - 10;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 240) == 0) {  // 0x005c6940; 0x00612a68
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM(nameString, (int)(STR_S_FAMILIAR), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    suffix = nameString + strlen(nameString) - 8;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 228) == 0) {  // 0x005c6940; 0x00612a5c
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM(nameString, (int)(STR_S_MOUNT), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    suffix = nameString + strlen(nameString) - 9;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 216) == 0) {  // 0x005c6940; 0x00612a50
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM(nameString, (int)(STR_S_WARDER), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    suffix = nameString + strlen(nameString) - 0xd;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 200) == 0) {  // 0x005c6940; 0x00612a40
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM((char*)(tempBuffer), (int)(STR_PET), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM(nameString, (int)(STR_S_CORPSE), (char*)(tempBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    suffix = nameString + strlen(nameString) - 9;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 188) == 0) {  // 0x005c6940; 0x00612a34
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM(nameString, (int)(STR_S_CORPSE), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    suffix = nameString + strlen(nameString) - 4;  // 0x005c69d0
    if (suffix > nameString && strcmp(suffix, strings_EqOptions1 + 180) == 0) {  // 0x005c6940; 0x00612a2c
        *suffix = 0;
        strncpy(baseName, nameString, 0x3f);  // 0x005c6f90
        build_token_string_PARAM(nameString, (int)(STR_PET), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (strncmp(nameString, strings_EqOptions1 + 172, 7) != 0) {  // 0x005c87b0; 0x00612a24
        return;
    }
    strncpy(baseName, nameString + 7, 0x3f);  // 0x005c6f90
    build_token_string_PARAM(nameString, (int)(STR_EYE_OF), (char*)(baseName), 0, 0, 0, 0, 0, 0, 0, 0);
}
