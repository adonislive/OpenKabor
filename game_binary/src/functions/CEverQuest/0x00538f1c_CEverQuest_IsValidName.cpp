#include "EQ_CharCreateS.h"
#include <string.h>  // strncmp, strlen (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
// 0x00538f1c CEverQuest::IsValidName
// Source shape: explicit length checks; it returns 1 only through a goto (no fall-through).

int IsEnglishLower(char*);                             // 0x00538ed4
int IsEnglishUpper(char*);                             // 0x00538ef8
extern "C" int UTF8_charSize(char*);              // 0x00555a2a; UTF8_charSize (1 arg)
extern "C" unsigned char g_0x008092d8;                    // is_new_ui


#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
int CEverQuest::IsValidName(char* name)   // 0x00538f1c
{
    int len = strlen(name);  // 0x005c69d0
    int i;
    int off;
    char* p;

    if (g_bNewUI != 0) {
        // new UI
        for (i = 0; i < len; i++) {
            if (name[i] == ' ')
                goto ret0;
        }
        if (g_LocaleIndex == 0) {
            if (len < 4)
                goto ret0;
            if (len > 15)
                goto ret0;
            if (strncmp(name, (const char *)((void*)"type"), (size_t)(4)) != 0)  // 0x005c87b0; 0x00612abc
                goto ret1;
            goto ret0;
        }
        if (len > 0x2d)
            goto ret0;
        if (strncmp(name, (const char *)((void*)"type"), (size_t)(4)) == 0)  // 0x005c87b0; 0x00612abc
            goto ret0;
        if (IsEnglishLower(name) != 0)   // 0x00538ed4
            goto ret0;
        off = UTF8_charSize(name);   // 0x00555a2a
        do {
            if (name[off] == 0)
                goto ret1;
            p = name + off;
            if (IsEnglishUpper(p) != 0)   // 0x00538ef8
                goto ret0;
            off += UTF8_charSize(p);   // 0x00555a2a
        } while (1);
    } else {
        // old UI
        if (len < 4)
            goto setflag;
        if (len > 15)
            goto setflag;
        for (i = 0; i < len; i++) {
            if (name[i] == ' ')
                goto setflag;
        }
        if (strncmp(name, (const char *)((void*)"type"), (size_t)(4)) != 0)  // 0x005c87b0; 0x00612abc
            goto ret1;
        goto setflag;
    }
ret1:
    return 1;
setflag:
    g_pCharCreateS->CreationState = 1;
ret0:
    return 0;
}
