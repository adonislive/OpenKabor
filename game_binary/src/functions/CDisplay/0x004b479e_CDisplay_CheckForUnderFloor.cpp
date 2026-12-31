#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // the message records this file sends
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
// 0x004b479e CDisplay::CheckForUnderFloor(EQPlayer*)

#include "CDisplay.h"
extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); CEverQuest_data.cpp
    extern int g_0x00806154;   // CEverQuest_data.cpp
    extern int g_0x008060d4;   // CItemDisplayWnd_data.cpp
    extern int g_0x008060f4;   // EQMisc_data.cpp
    __declspec(selectany) int g_0x005fc0cc = 0xa;
}

extern "C" void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10


#include "CEverQuest.h"





#include "EQWorldData.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
// 0x004b479e
void CDisplay::CheckForUnderFloor(EQPlayer* self)
{
    char  messageBuffer[512];
    char  zoneNameBuffer[80];
    msgCorpseXYZ pkt;   // message 0x4024: our safe point (the wire x is EQPlayer::Y)

    float adjustedZ    = self->Z - self->ModelHeightOffset;
    float actorZ       = self->ActorInfo->FloorZ;

    if (adjustedZ < actorZ) {
        if ((char)self->ActorInfo->BodyEnvironment == 0 && self->Race != RACE_INVISIBLE_MAN
            && self->MovementSpeedZ + self->MovementSpeedZ <= -2.5f) {
            self->PlaySoundA(0x72); // 0x0050c23e
        }
        if (self->MovementSpeedZ <= -2.5f) {
            float fallRaw = self->MovementSpeedZ - -2.5f;
            float fallImpactForce = (fallRaw < 0.0f) ? -fallRaw : fallRaw;
            if (self->Type == 0) {
                self->IHaveFallen(fallImpactForce);
            } else if (self->ActorInfo != 0) {
                EQPlayer* rider = self->ActorInfo->Rider;
                if (rider != 0)
                    rider->IHaveFallen(fallImpactForce);
            }
        }
        self->MovementSpeedZ = 0.0f;
        self->Z  = actorZ + self->ModelHeightOffset;
        self->ActorInfo->UnderFloorZ = -1e+27f;
    } else {
        if (adjustedZ > actorZ && self->MovementSpeedZ < 0.0f
            && self->ActorInfo->UnderFloorZ == -1e+27f) {
            self->ActorInfo->UnderFloorZ = self->Z;
        }
    }

    float underFloor = self->Z - self->ModelHeightOffset;
    if (underFloor < g_ZoneInfo.Floor) {   // 0x0079897C
        if (self == g_pSelf
            || self->ActorInfo->Rider == g_pSelf) {
            if (StartWorldDisplayZoneIndex != 0x47   // 0x007b9648
                || !DoTeleport(self, " ", 0xb)) {   // 0x005fbefc
                pkt.id = self->SpawnId;
                pkt.x       = self->Y;
                pkt.y       = self->X;
                pkt.z       = self->Z;

                send_message(&g_world, OP_SafePoint, &pkt, sizeof(pkt), 1);   // 0x0054e51a
                sprintf((char*)&g_0x00806154, "%.3f",(double)pkt.x);  // 0x005c5f6c; 0x00605430
                sprintf((char*)&g_0x008060d4, "%.3f",(double)pkt.y);  // 0x005c5f6c; 0x00605430
                sprintf((char*)&g_0x008060f4, "%.3f",(double)pkt.z);  // 0x005c5f6c; 0x00605430

                g_pEQWorldData->GetFullZoneName(self->ZoneId, zoneNameBuffer); // 0x00523e49

                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_PLAYER_IS_BENEATH_THE_WORLD_IN), (char*)(zoneNameBuffer), (char*)&g_0x00806154, (char*)&g_0x008060d4, (char*)&g_0x008060f4, 0, 0, 0, 0, 0);

                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd

                fdebug(messageBuffer);   // 0x00564b10
                fdebug((const char*)(&g_0x005fc0cc));   // 0x00564b10
                fdebug((const char*)("hp = %f,%f, nfh = %f, soh = %f, cp = %x\n"),   // 0x00564b10; 0x00605404
                             (double)self->Heading,
                             (double)self->Pitch,
                             (double)underFloor,
                             (double)self->ModelHeightOffset,
                             self);
                MoveLocalPlayerToSafeCoords();
                fdebug((const char*)("finished MoveLocalPlayerToSafeCoords.\n"));   // 0x00564b10; 0x006053dc
            }
        }
    }
}
