#include "EQ_Note.h"   // the book's note (+0x571c)
#include "EQMisc.h"   // mouse_client_x, mouse_client_y
// 0x0043f382 EQ_Book_AutoHelp  __thiscall, this=EDI, 0 stack params
// 0x88 frame = char[128] + POINT(8). pt passed BY VALUE to PtInRect.

#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Main.h"
struct POINT_s { long x; long y; };

extern "C" short g_0x00798580;   // mouse_client_x
extern int   g_0x00798ad4;   // g_shadowsEnabled

extern "C" __declspec(dllimport) int __stdcall PtInRect(void* rect, POINT_s pt);  // 0x005e32a8 PtInRect (IAT)



#include "EQ_Book.h"
#include "EQ_Button.h"
void EQ_Book::AutoHelp()   // 0x0043f382
{
    char helpText[128];
    POINT_s pt;
    short hoveredId = -1;

    if (g_0x00798ad4 == 0)
        return;
    if (g_pEQMain->HelpHoverFrames < 3)
        return;
    pt.x = mouse_client_x;   // 0x00798580
    helpText[0] = 0;
    pt.y = mouse_client_y;   // 0x00798582
    if (Active == 0)
        return;
    for (EQ_Button* node = Buttons; node != 0; node = node->Next) {
        if (PtInRect(node->Rect, pt) != 0) { // 0x005e32a8
            hoveredId = node->Id;
            break;
        }
    }
    g_pEQMain->HoveredElementId = hoveredId;
    if (hoveredId == -1)
        return;
    if (Item->IsBook != 0) {
        switch (hoveredId) {
        case 0:
            strcpy(helpText, "Previous page");  // 0x005c63c0; 0x005feb1c
            break;
        case 1:
            strcpy(helpText, "Next page");  // 0x005c63c0; 0x005feb2c
            break;
        case 2:
            strcpy(helpText, "Close book");  // 0x005c63c0; 0x005feb38
            break;
        default:
            g_pEQMain->HoveredElementId = -1;
            return;
        }
    }
    else if (hoveredId == 0) {
        strcpy(helpText, "Close note");  // 0x005c63c0; 0x005feb10
    }
    g_pEQMain->DisplayAutoHelpText(pt.x, pt.y + 0x14, (char*)((int)helpText), 10); // 0x004891d5
}
