
// 0x004979bc EQ_HSlider_AutoHelp
// Class method on EQ_HSlider, this in ECX

#include <string.h>  // strcpy (the real C runtime header)
#include "EQMisc.h"   // mouse_client_x, mouse_client_y
#include "EQ_Main.h"
typedef long LONG;
typedef int WINBOOL;

struct tagPOINT { LONG x; LONG y; };
typedef struct tagPOINT POINT;

struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT* LPRECT;

extern "C" __declspec(dllimport) WINBOOL __stdcall PtInRect(LPRECT lprc, POINT pt);  // 0x005e32a8 PtInRect
extern int g_0x00798ad4;          // shadowsEnabled

extern "C" short g_0x00798580;        // mouse_client_x

#include "EQ_HSlider.h"
#include "EQ_Button.h"
void EQ_HSlider::AutoHelp()   // 0x004979bc
{
    char helpText[128];
    POINT pt;
    short hoveredId = -1;

    if (g_0x00798ad4 != 0 && g_pEQMain->HelpHoverFrames >= 3) {
        pt.x = (LONG)mouse_client_x;   // 0x00798580
        helpText[0] = '\0';
        pt.y = (LONG)mouse_client_y;   // 0x00798582

        if (Active != 0) {
            EQ_Button* button = Buttons;
            for (; button != 0; button = button->Next) {
                if (PtInRect((LPRECT)button->Rect, pt) != 0) { // 0x005e32a8
                    hoveredId = button->Id;
                    break;
                }
            }

            g_pEQMain->HoveredElementId = hoveredId;

            if (hoveredId != -1) {
                switch (hoveredId) {
                case 1: strcpy(helpText, "Finish quantity selection"); break;  // 0x005c63c0; 0x006021d8
                case 2: strcpy(helpText, "Decrease quantity"); break;  // 0x005c63c0; 0x006021f4
                case 3: strcpy(helpText, "Increase quantity"); break;  // 0x005c63c0; 0x00602208
                case 4: strcpy(helpText, "Dragable slider to choose quantity"); break;  // 0x005c63c0; 0x0060221c
                default:
                    g_pEQMain->HoveredElementId = (short)0xffff;
                    return;
                }
                g_pEQMain->DisplayAutoHelpText( // 0x004891d5
                    pt.x, pt.y + 0x14, helpText, 10);
            }
        }
    }
}
