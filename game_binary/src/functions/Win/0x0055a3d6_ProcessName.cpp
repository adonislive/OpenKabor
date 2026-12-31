#include "EQ_CharCreateS.h"
#include "CEverQuest.h"

// 0x0055a3d6 ProcessName

#include <string.h>  // strcpy, strlen (the real C runtime header)
#include <ctype.h>  // isalpha (the real C runtime header)
#include "EQ_Character.h"
extern "C" {
#pragma bss_seg(".datz$007f95a0")
extern "C" { EQ_CharCreateS* g_0x007f95a0; }   // 0x007f95a0 zero-fill: placed by its section name
#pragma bss_seg()
    extern char g_0x0062ffe0;   // defined in EQ_Main_data.cpp

}

void __cdecl ProcessName(int keyCode) {   // 0x0055a3d6
    if (g_pCharCreateS == 0) return;
    if (g_pCharCreateS->WaitingForApproval != 0) return;

    if (strlen(g_pCharCreateS->Character->Name) > 0xf) {  // 0x005c69d0
        strcpy(g_pCharCreateS->Character->Name, &g_0x0062ffe0);  // 0x005c63c0
    }

    if (keyCode != 8) {
        if (isalpha(keyCode) == 0) return;  // 0x005c854e
        if (strlen(g_pCharCreateS->Character->Name) >= 0xf) return;  // 0x005c69d0

        int len2 = (int)strlen(g_pCharCreateS->Character->Name);  // 0x005c69d0
        char character = (char)keyCode;
        if (len2 > 0) {
            if ((int)keyCode >= 0x41 && (int)keyCode <= 0x5a) {
                character += 0x20;
            }
        } else {
            if ((int)keyCode >= 0x61 && (int)keyCode <= 0x7a) {
                character -= 0x20;
            }
        }

        len2 = len2 + 1;
        g_pCharCreateS->Character->Name[len2 - 1] = character;
        g_pCharCreateS->Character->Name[len2] = 0;
        g_pEverQuest->TextIORedrawPending = 1;
    } else {
        unsigned int len = strlen(g_pCharCreateS->Character->Name);  // 0x005c69d0
        if (len != 0) {
            g_pEverQuest->TextIORedrawPending = 1;
            g_pCharCreateS->Character->Name[len - 1] = 0;
        }
    }
}
