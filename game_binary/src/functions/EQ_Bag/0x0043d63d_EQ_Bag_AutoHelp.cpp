#include "EQ_Button.h"
#include "EQMisc.h"   // mouse_client_x, mouse_client_y
// 0x0043d63d EQ_Bag_AutoHelp  (thiscall member, no params)

#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Main.h"
struct POINT { int x; int y; };

extern "C" short g_0x00798580;   // mouse_client_x
extern int g_0x00798ad4;     // shadowsEnabled

extern "C" __declspec(dllimport) int __stdcall PtInRect(void*, POINT);  // 0x005e32a8 PtInRect


#include "EQ_Bag.h"
void EQ_Bag::AutoHelp()   // 0x0043d63d
{
    short hoveredId = -1;
    if (g_0x00798ad4 == 0)
        return;
    if (g_pEQMain->HelpHoverFrames < 3)
        return;
    POINT pt;
    pt.x = (int)mouse_client_x;   // 0x00798580
    char helpText[128];
    helpText[0] = '\0';
    pt.y = (int)mouse_client_y;   // 0x00798582
    if (Active == 0)
        return;
    EQ_Button* node;
    for (node = Buttons; node != 0; node = node->Next) {
        if (PtInRect(node->Rect, pt)) { // 0x005e32a8
            hoveredId = node->Id;
            break;
        }
    }
    g_pEQMain->HoveredElementId = hoveredId;
    if (hoveredId == -1)
        return;
    int v = hoveredId;
    if (v >= 0) {
        if (v > 9) {
            if (v != 10) {
                if (v == 11) {
                    strcpy(helpText, "Try to combine items in container to fashion something new");  // 0x005c63c0; 0x005fead4
                    goto display;
                }
                goto invalid;
            }
            strcpy(helpText, "Close container");  // 0x005c63c0; 0x005feac4
            goto display;
        }
        strcpy(helpText, "Container item slot");  // 0x005c63c0; 0x005feab0
display:
        g_pEQMain->DisplayAutoHelpText(pt.x, pt.y + 0x14, helpText, 10); // 0x004891d5
        return;
    }
invalid:
    g_pEQMain->HoveredElementId |= 0xffff;
}
