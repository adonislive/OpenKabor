#include "CStmlWnd.h"
#include "CXSize.h"   // AppendSTML 0x00587090's result
#include "CChatWindow.h"
#include "CChatManager.h"
// 0x004139a2 CChatWindow_AddOutputText
// AppendSTML 0x00587090 returns an 8-byte struct with a constructor (CXSize, by value),
// NOT void(int* out, CXStr). The out slot is an sret return temp materialized late
// (reuses freed temp slots), so t1 keeps the deep -0x20 slot. Twin: CBazaarWnd::AddBazaarText.

#include "Interlocked.h"


#include "CXStr.h"




#include "CXPoint.h"   // CXPoint, which a call here returns
void CChatWindow::AddOutputText(CXStr text, short colorIdx)   // 0x004139a2
{
    CXStr local;
    char flag = 1;

    if (CWChatOutput) {
        if (CWChatOutput->VScrollPos != CWChatOutput->VScrollMax) {
            flag = 0;
        }

        int color = ChatMgr->GetRGBAFromIndex(colorIdx); // 0x004116b8
        ((CXStr*)(&local))->operator=(   // 0x00576140
            operator+(   // 0x00408208
                operator+((const char*)"<c ", (const CXStr&)CStmlWnd::MakeStmlColorTag(color)),   // 0x00581440; 0x00408195; 0x005fbb90
                (const char*)">"   // 0x005fbb8c
            )
        );
        ((CXStr*)(&local))->operator+=(*(CXStr*)&((*(CXStr*)&text))); // 0x005770d0
        ((CXStr*)(&local))->operator+=("</c><br>"); // 0x00577310; 0x005fbb80

        CWChatOutput->AppendSTML(*(CXStr*)&(local));   // 0x00587090

        if (flag == 1) {
            int arg = CWChatOutput->VScrollMax;
            CWChatOutput->SetVScrollPos(arg);
        }
    }
}
