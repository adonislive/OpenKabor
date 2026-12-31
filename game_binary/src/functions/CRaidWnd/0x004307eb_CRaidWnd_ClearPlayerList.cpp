#include <stdlib.h>  // _itoa (the real C runtime header)
#include "CRaidWnd.h"
#include "CLabel.h"
// 0x004307eb CRaidWnd_ClearPlayerList
// Pattern: __EH_prolog SEH + CXStr local (operator=) + CXStr by-value (LOCK INC) loop
// Twins: 0x004305fc RemovePlayerFromList (CXStr by-value), 0x004054e9 CBazaarSearchWnd_Init
//        (m_0x114 + SetWindowText at vtable 0xec), 0x0040f9c0 CCharacterSelect_UpdateButtonNames
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;
extern "C" int g_0x005fba28;

#include "CXStr.h"

#include "CListWnd.h"
#define VF virtual void
#undef VF

#define VF2 virtual void
#undef VF2


#pragma optimize("y", off)
void CRaidWnd::ClearPlayerList()   // 0x004307eb
{
    if ((int)SidlPiece) {
        CXStr str;
        PlayerList->DeleteAll();
        NotInGroupPlayerList->DeleteAll();
        int groupNum = 1;
        int counter = 0;
        for (int row = 0; row < 0x53; row++) {
            if (counter == 6) {
                AddSeparator(); // 0x00430946
                groupNum++;
                counter = 0;
            } else {
                char numBuf[20];
                PlayerList->AddString((const char*)&g_0x0062ffe0, -1, 0, 0); // 0x005797a0
                _itoa(groupNum, numBuf, 10);  // 0x005d65ab
                str = (const char*)numBuf;
                PlayerList->SetItemText(row, 0, str); // 0x00579dc0
                PlayerList->SetItemText(row, 1, (const char*)"empty"); // 0x00579dc0; 0x005fe1e4
                PlayerList->SetItemColor(row, 1, 0xff808080); // 0x00579eb0
                counter++;
            }
        }
        PlayerCountLabel->SetWindowTextA((const char*)&g_0x005fba28);
    }
}
#pragma optimize("y", on)
