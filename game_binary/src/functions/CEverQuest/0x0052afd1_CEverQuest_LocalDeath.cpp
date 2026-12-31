#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x0052afd1 CEverQuest::LocalDeath
// PPC LocalDeath__10CEverQuestFP14_EQPlayerDeathUc (in this function's slot, between refreshVial 0x0052afb0 and PrepareLocalPCForRepop 0x0052b067);
// Mac has no such name (its ClearOutRentables 0x004ef891 is the EQMisc function this one calls). Ours was ReportDeath_ClearOutRentables.
#include "EQ_Main.h"
int __cdecl ClearOutRentables(EQ_PC* charInfo, int deleteItems);   // definer's C++ declaration; 0x004ef891
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "CEverQuest.h"
#include "EQ_Character.h"
#include "EQMisc.h"   // _EverQuestinfo, g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
// 0x0052afd1
void CEverQuest::LocalDeath(Death_Struct* deathInfoPacket, unsigned char isPlayerDead)   // 0x0052afd1; ReportDeath passes its 0x404A message (not read here) and its isPlayerDead
{
    g_EverQuestinfo.SetAutoAttack(0);
    g_pSelf->Level = (char)g_pCharInfo->Level;
    int hp = g_pCharInfo->Max_HP(0); // 0x004b92ec
    g_pSelf->HpMax = hp;
    if (g_pEQMain != 0 && g_pSelf != 0 && g_pCharInfo != 0
        && (char)g_pSelf->Type == 0) {
        g_pCharInfo->StunnedState = 4;
        camera_view = 1;   // 0x0063be68
        memset(g_GroupMembers, 0, 20);
        if (isPlayerDead == 0) {
            ClearOutRentables(g_pCharInfo, 1);   // 0x004ef891
        }
    }
}
