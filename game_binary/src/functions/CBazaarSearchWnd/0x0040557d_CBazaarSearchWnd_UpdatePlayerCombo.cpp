#include "EQPlayer.h"
#include <stdlib.h>  // qsort (the real C runtime header)
#include "CBazaarSearchWnd.h"
#include "CComboWnd.h"
// 0x0040557d CBazaarSearchWnd_UpdatePlayerCombo - t3: while(1)+break to defeat rotation

#include <string.h>  // strlen (the real C runtime header)
extern "C" char* strcpy(char* dst, const char* src);
extern "C" int compareStrings(const void*, const void*);  // 0x00404de7; compareStrings comparator

#include "CXStr.h"
#include "EQPMInfo.h"



void CBazaarSearchWnd::UpdatePlayerCombo()   // 0x0040557d
{
    char traderNames[500][64];

    // Zero-init each name slot's first byte
    {
        char* p = traderNames[0];
        int i = 500;
        do {
            *p = 0;
            p += 64;
        } while (--i != 0);
    }

    int n = 0;
    EQPlayer* e = g_pEntityList;
    if (e != 0) {
        char* dst = traderNames[0];
        do {
            EQPlayer* next = e->Next;
            EQPMInfo* trader = e->ActorInfo;
            if (trader != 0 && trader->IsTrader != 0) {
                strcpy(dst, e->Name);
                ++n;
                dst += 64;
            }
            e = next;
        } while (e != 0);
    }

    qsort(traderNames, n, 64, compareStrings);  // 0x00404de7; 0x005c6a4b

    if ((void*)PlayersCombobox != 0) {
        PlayersCombobox->DeleteAll(); // 0x005a18e0
        PlayersCombobox->InsertChoice("All Traders"); // 0x005a1750; 0x005fb778
        PlayersCombobox->SetChoice(0); // 0x005a1860
        if (strlen(traderNames[0]) > 0) {  // 0x005c69d0
            int idx = 0;
            char* p = traderNames[0];
            while (1) {
                if (idx >= 500) break;
                PlayersCombobox->InsertChoice(p); // 0x005a1750
                p += 64;
                ++idx;
                if (strlen(p) <= 0) break;  // 0x005c69d0
            }
        }
    }

    UpdatePlayerUpdateButton(0); // 0x0040556d
}
