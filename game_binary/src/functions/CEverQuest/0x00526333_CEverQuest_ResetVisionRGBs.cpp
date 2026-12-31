extern int g_0x00798694; // best guess: g_keyBindForward
extern int g_0x00798698; // best guess: g_keyBindBackward
extern int g_0x0079869c; // best guess: g_keyBindTurnLeft
extern int g_0x007986a0; // best guess: g_keyBindTurnRight
extern int g_0x007986a4; // best guess: g_keyBindJump
extern int g_0x007986a8; // best guess: g_keyBindSpecialAction
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
// ============================================================================
// 0x00526333 CEverQuest::ResetVisionRGBs
// PPC ResetVisionRGBs__10CEverQuestFv (in this function's slot, between ProcessMouseEvent 0x00525db4 and GetMaxLightRadius 0x005263a1); Mac has no
// such name. Ours was EnterZone2_initializeZoneEnvironment.
#include "CEverQuest.h"
void CEverQuest::ResetVisionRGBs()   // 0x00526333
{
    if (StartWorldDisplayZoneIndex != 0x9e) {   // 0x007b9648
        g_0x00798694 = 0x4b;
        g_0x007986a0 = 0x52;
        g_0x00798698 = 0x26;
        g_0x0079869c = 0x26;
        g_0x007986a4 = 0x37;
        g_0x007986a8 = 0xa4;
    } else {
        g_0x007986a8 = 0x32;
        g_0x00798694 = 0x19;
        g_0x007986a0 = 0x19;
        g_0x00798698 = 0xd;
        g_0x0079869c = 0xd;
        g_0x007986a4 = 0x19;
    }
}
