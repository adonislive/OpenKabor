#include "EQ_Requestor.h"
#include "Packets.h"   // resurrectMsg, message 0x41EC
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQ_Character.h"
#include "CDisplay.h"
#include "CConfirmationDialog.h"
// 0x004e212b msg_resurrect_complete
#include "EQ_Main.h"
extern "C" unsigned char g_0x008092d8;  // is_new_ui


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI

#pragma optimize("s", on)
extern "C" void __cdecl msg_resurrect_complete(resurrectMsg* msg)   // 0x004e212b; message 0x41EC
{
    if (msg->consent == 1) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_BEING_RESURRECTED, 0), 0x108, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99

        int i = 0;
        while (i < (int)g_pCharInfo->GetMaxBuffs()) {   // 0x004c4637
            _GAMEBUFFINFO* buffSlot = g_pCharInfo->GetBuff(i); // 0x004c465a
            buffSlot->SpellId = (short)0xffff;
            buffSlot->BuffType = 0;
            buffSlot->Modifier = 0;
            buffSlot->CasterLevel = 0;
            buffSlot->Ticks = 0;
            buffSlot->Counters = 0;
            i++;
        }

        if (msg->percentback < 0x64) {
            _GAMEBUFFINFO* buffSlot = g_pCharInfo->GetBuff(0); // 0x004c465a
            g_pCharInfo->Mana = 0;
            int hp = g_pCharInfo->Max_HP(0); // 0x004b92ec
            g_pCharInfo->CurHPWithoutItems = (short)(hp / 3);
            short race = g_pCharInfo->Race;
            if (race == RACE_OGRE || race == RACE_TROLL || race == RACE_BARBARIAN || race == RACE_DWARF) {
                buffSlot->SpellId = 0x2f5;
            } else {
                buffSlot->SpellId = 0x2f4;
            }
            buffSlot->Ticks = 0x28;
            buffSlot->Counters = 0;
            buffSlot->BuffType = 2;
            buffSlot->Modifier = 0;
            buffSlot->CasterLevel = 0x34;
        } else {
            int mana = (g_pCharInfo->*(int (EQ_Character::*)())&EQ_Character::Max_Mana)();   // 0x004b9483 (definer returns short; the caller's int kept)
            g_pCharInfo->Mana = (short)mana;
            int hp = g_pCharInfo->Max_HP(0); // 0x004b92ec
            g_pCharInfo->CurHPWithoutItems = (short)hp;
        }

        if (g_pEQMain != 0) {
            g_pEQMain->NeedsRedraw = 1;
        }
        g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);
        g_pCharInfo->VehicleName[0] = 0;

        if (g_bNewUI) {
            g_pSelf->Y = g_pConfirmationDialog->ResurrectPacket.x;   // 0x0063d5d4; the wire x is EQPlayer::Y
            g_pSelf->X = g_pConfirmationDialog->ResurrectPacket.y;   // 0x0063d5d4
            g_pSelf->Z = g_pConfirmationDialog->ResurrectPacket.z;   // 0x0063d5d4
        } else {
            g_pSelf->Y = g_pRequestor->ResurrectPacket.x;   // the wire x is EQPlayer::Y
            g_pSelf->X = g_pRequestor->ResurrectPacket.y;
            g_pSelf->Z = g_pRequestor->ResurrectPacket.z;
        }
        g_pSelf->MovementSpeedY = 0.0f;
        g_pSelf->MovementSpeedX = 0.0f;
        g_pSelf->MovementSpeedZ = 0.0f;
        g_pSelf->MovementSpeedHeading = 0.0f;
        g_pSelf->MovementSpeedPitch = 0.0f;
        g_pSelf->MovementSpeed = 0.0f;

        int targetZoneId;
        float floorHeight;
        if (g_bNewUI) {
            targetZoneId = g_pConfirmationDialog->ResurrectPacket.zoneid;   // 0x0063d5d4
            if (targetZoneId != (int)g_pSelf->ZoneId) {
                g_pEverQuest->MoveToZone(targetZoneId, "resurrect player", 0, 9); // 0x00546081; 0x006093f0
            } else {
                goto flr1;
            }
        } else {
            targetZoneId = g_pRequestor->ResurrectPacket.zoneid;
            if (targetZoneId != (int)g_pSelf->ZoneId) {
                g_pEverQuest->MoveToZone(targetZoneId, "resurrect player", 0, 9); // 0x00546081; 0x006093f0
                goto moveDone;
            } else {
                goto flr2;
            }
        }
moveDone:
        return;

flr1:
        floorHeight = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (CDisplay.h: (int, int, float, float, char); the caller's types kept)
            (int)g_pSelf,
            g_pSelf->Y,
            g_pSelf->X,
            g_pSelf->Z + 1.0f,
            1);
        if (floorHeight != -1e27f) {
            g_pSelf->ActorInfo->FloorZ = floorHeight;
            g_pSelf->Z = floorHeight + g_pSelf->ModelHeightOffset;
        }
        g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
        return;

flr2:
        floorHeight = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (CDisplay.h: (int, int, float, float, char); the caller's types kept)
            (int)g_pSelf,
            g_pSelf->Y,
            g_pSelf->X,
            g_pSelf->Z + 1.0f,
            1);
        if (floorHeight != -1e27f) {
            g_pSelf->ActorInfo->FloorZ = floorHeight;
            g_pSelf->Z = floorHeight + g_pSelf->ModelHeightOffset;
        }
        g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
        return;
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_RESURRECT_FAILED_UNABLE_TO_FIND_CORPSE, 0), 0x108, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }
}
