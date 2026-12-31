#include "CTrackingWnd.h"
#include "EQPlayer.h"
#include "CChatManager.h"
#include "EQMisc.h"   // g_GroupLeader

// 0x0043868b CTrackingWnd_GetTrackColor
// PPC (GetTrackColor__12CTrackingWndFi) and MMOBUGS's list (EQClasses.h:4600, unsigned long GetTrackColor(int);
// EQClasses.cpp:2828) name it; Mac has no such name. Ours: GetTrackingColorIndex. It picks a colour index from the
// entry's flags (a group member, else the con-colour bits) and returns that colour (CChatManager::GetRGBAFromIndex 0x004116b8).
// One caller: UpdateTrackingList 0x00438722.
extern "C" char g_0x0079140c[64];
int CTrackingWnd::GetTrackColor(int trackingIndex)   // 0x0043868b
{
    int flags = (int)Entries[trackingIndex].Flags;
    int colorIndex;
    if (!(flags & 2)) {
        if (flags & 0x100) {
            colorIndex = 14;
        } else if (flags & 0x80) {
            colorIndex = 16;
        } else if (flags & 0x200) {
            colorIndex = 18;
        } else if (flags & 0x40) {
            colorIndex = 10;
        } else if (flags & 0x20) {
            colorIndex = 15;
        } else {
            colorIndex = 13;
        }
    } else {
        char isInGroup = 0;
        if (g_GroupLeader[0]) {
            int* idPtr = (int*)g_GroupMembers;
            char* namePtr = g_GroupNames[0];   // 0x007912b5
            do {
                if (*namePtr && *idPtr && (EQPlayer*)*idPtr == Entries[trackingIndex].Entity) {
                    isInGroup = 1;
                }
                namePtr += 0x40;
                idPtr++;
            } while ((int)namePtr < (int)(g_GroupNames[0] + 0x140));   // 0x007912b5
        }
        if (isInGroup) {
            colorIndex = 12;
        } else {
            colorIndex = 7;
        }
    }
    return g_pChatManager->GetRGBAFromIndex(colorIndex); // 0x0063d5d0; 0x004116b8
}
