extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15

// 0x0053767e CEverQuest::BeingIgnored
#include "CEverQuest.h"
#include "EQMisc.h"   // g_IgnoreList
int CEverQuest::BeingIgnored(char* name)   // 0x0053767e
{
    char* entry = g_IgnoreList[0];
    while ((int)entry < (int)g_IgnoreList[30]) {
        if (*entry) {
            if (UTF8_stricmp(name, entry) == 0)   // 0x00555d15
                return 1;
        }
        entry += 0x40;
    }
    return 0;
}
