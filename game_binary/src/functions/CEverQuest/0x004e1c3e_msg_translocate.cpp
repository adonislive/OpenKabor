#include "EQ_Requestor.h"
#include "Packets.h"   // translocateMsg, message 0x4206
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CConfirmationDialog.h"
#include "CDisplay.h"
// 0x004e1c3e msg_translocate

extern "C" unsigned char g_0x008092d8;  // is_new_ui


#include "EQWorldData.h"
#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
extern "C" char string_ZoneCommand[];   // 0x006093e0



#define SELF (g_pSelf)   // LocalPlayer

#pragma optimize("y", off)

extern "C" void __cdecl msg_translocate(translocateMsg* msg)   // 0x004e1c3e; message 0x4206
{
    char messageBuffer[512];
    char zoneNameBuffer[128];

    if (msg->is_ok != 1) {
        int spellId = msg->trans_spell;
        if (spellId == 0x58e || spellId == 0x536 || spellId == 0xcab) {
            char* s = g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_BE_TRANSLOCATED, 0); // 0x007f9490; 0x00550efe
            strcpy(messageBuffer, s);  // 0x005c63c0
        } else {
            g_pEQWorldData->GetFullZoneName(msg->zoneid, zoneNameBuffer); // 0x00523e49
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_ARE_YOU_SURE_YOU_WISH_TO_BE), (char*)(g_pEverQuest->trimName((char*)(msg->caster))), (char*)(zoneNameBuffer), 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        }

        if (g_bNewUI != 0) {
            if (g_pConfirmationDialog->Activated != 0) {   // 0x0063d5d4
                g_pConfirmationDialog->ProcessNo(0x19);   // 0x0063d5d4; 0x00416070 (a member call on the dialog pointer already in ECX)
            } else {
                g_pConfirmationDialog->Activate(0x19, 0x36ee80, messageBuffer); // 0x0063d5d4; 0x00415a80
            }
        } else {
            if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
                g_pHSlider2->Deactivate();
            if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                g_pHSlider->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
            strcpy(g_pRequestor->Message, messageBuffer);  // 0x005c63c0
            g_pRequestor->RequestType = 0x19;
            g_pRequestor->Activate();
            g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x36ee80;
        }
    } else {
        SELF->ActorInfo->AttachedEntity = (EQPlayer*)(0);
        g_pCharInfo->VehicleName[0] = 0;

        int spellId = msg->trans_spell;
        if (spellId == 0x536 || spellId == 0x58e || spellId == 0xcab) {
            SELF->Y = g_pCharInfo->BindY[0];
            g_pCharInfo->ZoneEnterY = SELF->Y;
            SELF->X = g_pCharInfo->BindX[0];
            g_pCharInfo->ZoneEnterX = SELF->X;
            SELF->Z = g_pCharInfo->BindZ[0];
        } else {
            SELF->Y = msg->dest_x;   // the wire x is EQPlayer::Y
            g_pCharInfo->ZoneEnterY = SELF->Y;
            SELF->X = msg->dest_y;
            g_pCharInfo->ZoneEnterX = SELF->X;
            SELF->Z = msg->dest_z;
        }
        g_pCharInfo->ZoneEnterZ = SELF->Z;
        SELF->MovementSpeedY = 0.0f;
        SELF->MovementSpeedX = 0.0f;
        SELF->MovementSpeedZ = 0.0f;
        SELF->MovementSpeedHeading = 0.0f;
        SELF->MovementSpeedPitch = 0.0f;
        SELF->MovementSpeed = 0.0f;
        g_pSelf->PlaySoundA(0x89); // 0x0050c23e

        if (msg->zoneid == SELF->ZoneId) {
            float fh = (g_pDisplay->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (CDisplay.h: (int, int, float, float, char); the caller's argument types kept)
                (int)g_pSelf, SELF->Y, SELF->X, SELF->Z + 1.0f, 1);
            if (fh != -1e27f) {
                SELF->ActorInfo->FloorZ = fh;
                SELF->Z = fh + SELF->ModelHeightOffset;
            }
            g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
        } else if (msg->caster[0] == 0) {
            g_pEverQuest->MoveToZone(msg->zoneid, string_ZoneCommand, 0, 4); // 0x00546081; 0x006093e0
        } else {
            g_pEverQuest->MoveToZone(msg->zoneid, string_ZoneCommand, 0, 8); // 0x00546081; 0x006093e0
        }
    }
}

#pragma optimize("", on)
