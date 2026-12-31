#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CRaid.h"

// 0x0042fa76 CRaidOptionsWnd_WndNotification
// thiscall(this, sender, message, data) -> int, RET 0xc, ESI=this
// Frame: 0x10c locals, EBX/ESI/EDI callee-save (EDI conditional after early-return)
// EBX = zero cache, then loop counter


void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

// thiscall callees


#include "CRaidOptionsWnd.h"
#include "CColorPickerWnd.h"
#include "CButtonWnd.h"
#include "CSidlScreenWnd.h"
int CRaidOptionsWnd::WndNotification(CXWnd* sender, unsigned int message, void* data)   // 0x0042fa76
{
    int zero = 0;  // EBX zero cache, 4 uses
    if ((int)SidlPiece == zero) {
        return 0;
    }
    if (message == 1) {
        if ((int)sender == (int)RAIDOPTIONSSetLootTypeCombo) {
            if ((int)data >= zero && (int)data < 3) {
                char buf[12];
                _itoa((int)data + 1, buf, 10);  // 0x005d65ab
                g_RaidInfo.SetLootType(buf); // 0x0049e131
            }
        } else {
            int k = 0;
            int i = 15;
            do {
                if ((int)sender == (int)RAIDOPTIONSClassColor[k] && g_pColorPickerWnd != 0) {   // 0x0063d62c
                    g_pColorPickerWnd->Activate((int)this, RAIDOPTIONSClassColor[k]->TextColor);   // 0x0063d62c; 0x00414f2a
                    ColorPickButton = RAIDOPTIONSClassColor[k];
                }
                k++;
                i--;
            } while (i != 0);
        }
    } else if (message == 0x1e) {
        int i = zero;
        do {
            if (ColorPickButton == RAIDOPTIONSClassColor[i]) {
                char buf1[128];
                char buf2[128];
                _itoa((int)data, buf1, 10);  // 0x005d65ab
                sprintf(buf2, (const char*)"ClassColor%d", i);  // 0x005c5f6c; 0x005fe068
                SaveToUIIniFile((char*)((const char*)"RaidWindow"), buf2, buf1);   // 0x004374fa; 0x005fe05c
                RAIDOPTIONSClassColor[i]->TextColor = (int)data;
                g_RaidInfo.UpdateClassColor(i, (unsigned long)data); // 0x0049e46a
                ColorPickButton = 0;
            }
            i++;
        } while (i < 15);
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, message, data); // 0x0056e920
}
