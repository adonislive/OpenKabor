#include "CDisplay.h"
#include "Packets.h"   // Action_Struct, message 0x4046
#include "EQ_Item.h"
#include "EQSwitch.h"
#include "EQZoneInfo.h"   // EQZoneIndex
// 0x0050b7ac EQPlayer_TouchingSwitch (the player stands on ActorInfo->CurrentSwitch: traps, pressure plates, teleports)

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" int __cdecl DoesS3dZoneFileExist(EQZoneIndex);   // 0x004f2abd
extern "C" int __cdecl GetZoneNbrFromTableIndex(int);   // 0x004f2afa

#include "EQPlayer.h"
#include "EQ_Character.h"
#include "EQMisc.h"   // number_percent 0x004f36a8
#include "EQPMInfo.h"




#pragma optimize("y", off)

void EQPlayer::TouchingSwitch()   // 0x0050b7ac
{
    EQPMInfo*playerActor = ActorInfo;
    EQSwitch* pSwitch = playerActor->CurrentSwitch;
    unsigned char state = pSwitch->State;

    if (state == 4) {
        playerActor->CurrentSwitch = 0;
        return;
    }

    unsigned char type = pSwitch->SwitchType;

    if (type < 0x73) {
        if (type == 0x23) {
            unsigned int timer = g_pDisplay->GameTimeMs;
            if (timer - playerActor->LastSwitchTime <= 0x3e8)
                goto done;
            playerActor->LastSwitchTime = timer;
            if (number_percent() <= 0x32)
                goto done;
            pSwitch->UseSwitch(0, 0, 0); // 0x00521d91
            goto done;
        }

        if (type == 0x39) {
            unsigned int timer = g_pDisplay->GameTimeMs;
            if (timer - playerActor->LastSwitchTime <= 0x7d0)
                goto done;
            playerActor->LastSwitchTime = timer;
            if (Type != 0)
                goto done;
            if ((int)CharInfo == 0)
                goto done;
            EQ_Item* itemPtr = CharInfo->Inventory[0];
            int key = -1;
            if (itemPtr != 0) {
                *(short *)&key = itemPtr->ID;
            }
            int entry = GetZoneNbrFromTableIndex((int)pSwitch->Param);   // 0x004f2afa; for type 0x39 Param is the zone id
            if ((unsigned char)DoesS3dZoneFileExist((EQZoneIndex)entry) != 1)   // 0x004f2abd
                { ActorInfo->CurrentSwitch = 0; return; }
            EQTRACE((int)"Using Teleport switch.\n");   // 0x00402314; 0x0061035c
            pSwitch->UseSwitch(SpawnId, key, 0); // 0x00521d91
            goto done;
        }

        if (type != 0x32)
            goto done;
        if (Type != 0)
            goto done;
        if (state != 0) {
            unsigned int changeTime = pSwitch->RepopFrequency(); // 0x0052169e
            unsigned int timer2 = g_pDisplay->GameTimeMs;
            if (timer2 - ActorInfo->LastSwitchTime <= changeTime)
                goto done;
            pSwitch->State = 0;
            goto done;
        }
        EQTRACE((int)"Using pressure plate switch.\n");   // 0x00402314; 0x0061033c
        pSwitch->UseSwitch(SpawnId, -1, 0); // 0x00521d91
        goto updateTimer;
    }

    {
        int cooldown = 1000;
        unsigned int changeTime = pSwitch->RepopFrequency(); // 0x0052169e
        if (changeTime < 1000)
            cooldown = 0x190;

        if (g_pLastTrapSwitch == pSwitch) {
            unsigned int timer = g_pDisplay->GameTimeMs;
            if (timer - ActorInfo->LastSwitchTime < (unsigned int)cooldown)
                return;
        }
        g_pLastTrapSwitch = pSwitch;

        Action_Struct hitInfo;   // message 0x4046's record, for IWasHit: the trap's hit (was the local pack(1) struct _EQMissileHitinfo)
        hitInfo.target = SpawnId;
        hitInfo.source = 0;
        hitInfo.misc_info = 0;
        hitInfo.level = 0xc8;

        short damage = pSwitch->GetSwitchDamage(); // 0x005217ba
        hitInfo.base_damage = (int)damage;
        hitInfo.force = 0.0f;
        hitInfo.hit_heading = 0.0f;
        hitInfo.pushup_angle = 0.0f;
        hitInfo.type = 0xfd;
        hitInfo.spell_id_unused = 0;
        hitInfo.tap_amount = 0xc8;
        hitInfo.spell_lvl = 0;
        hitInfo.spell = (unsigned short)pSwitch->SwitchType;

        EQTRACE((int)"Trying to apply damage\n");   // 0x00402314; 0x00610324

        if (!IWasHit(&hitInfo)) // 0x0050b408
            { ActorInfo->CurrentSwitch = 0; return; }
    }

updateTimer:
    ActorInfo->LastSwitchTime = g_pDisplay->GameTimeMs;
    ActorInfo->CurrentSwitch = 0;
    return;

done:
    ActorInfo->CurrentSwitch = 0;
}





