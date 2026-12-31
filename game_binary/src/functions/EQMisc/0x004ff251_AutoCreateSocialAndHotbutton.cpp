#include "CDisplay.h"
#include "CCursorAttachment.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f6868[];   // container of the data around 0x007f6868
#include <string.h>  // strncpy, _stricmp (the real C runtime header)
// 0x004ff251 AutoCreateSocialAndHotbutton
// Mac __Z29_AutoCreateSocialAndHotbuttonPcS_ji, PPC _AutoCreateSocialAndHotbutton__FPcPcUii (in this function's slot,
// between do_targetgroupbuff 0x004ff181 and do_hotbutton 0x004ff36a), spelled without their leading _, as HandleHitsMode
// 0x00500e56 is (with it the file would have __); ours was registerHotButton. It makes a social and puts it on a hotbutton.
// __cdecl, EBP frame. BOTH loops as source-level `while` (test at top) -- c2 rotates them itself,
// which is what sinks the goto-target block below the epilogue.

#include "EQMisc.h"   // EQSOCIAL, g_Socials
extern "C" unsigned char g_0x008092d8;     // is_new_ui




int __cdecl AutoCreateSocialAndHotbutton(char* buttonName, char* buttonCommand, unsigned int buttonIndex, int slotId)   // 0x004ff251
{
    int rowIndex;
    int currentSlot;
    char* currentButtonName;
    int socialIndex;

    if (slotId < 0 || slotId >= 0x78) {
        slotId = 0;
    }
    currentSlot = slotId % 12;
    rowIndex = slotId / 12;
    while (rowIndex < 10) {
        while (currentSlot < 12) {
            currentButtonName = g_Socials[rowIndex * 12 + currentSlot].Name;
            if (*currentButtonName == 0) goto found;
            if (_stricmp(currentButtonName, buttonName) == 0) goto found;  // 0x005ca3d0
            currentSlot++;
        }
        currentSlot = 0;
        rowIndex++;
    }
    return -1;
found:
    socialIndex = currentSlot + rowIndex * 12;
    strncpy(g_Socials[socialIndex].Name, buttonName, 0xf);  // 0x005c6f90
    g_Socials[socialIndex].Name[0xf] = 0;
    g_Socials[socialIndex].Color = buttonIndex;
    strncpy(g_Socials[socialIndex].Line[0], buttonCommand, 0xff);  // 0x005c6f90
    g_Socials[socialIndex].Line[0][0xff] = 0;
    g_SocialDirty[rowIndex][currentSlot] = 1;
    if (slotId != 0) {
        return socialIndex;
    }
    if (g_bNewUI != 0) {
        g_pCursorAttachment->Activate(0, 4, socialIndex, -1);
        return socialIndex;
    }
    g_CursorHotButtonType = 4;   // 0x007f69f2
    g_CursorHotButtonIndex = (short)socialIndex;   // 0x007f69f4
    g_pDisplay->CursorHasHotButton = 1;
    return socialIndex;
}
