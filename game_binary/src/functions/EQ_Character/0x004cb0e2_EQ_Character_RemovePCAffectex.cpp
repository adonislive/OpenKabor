#include "EQ_Spell.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "SpellManager.h"
// 0x004cb0e2 EQ_Character_RemovePCAffectex (RemoveBuff)

#include <string.h>  // memcpy, strlen (the real C runtime header)
#include "EQ_Main.h"
#include "EQMisc.h"   // camera_view
extern "C" int  g_0x0063be68;   // camera_view
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" bool  IsValidSpellIndex(int idx);                 // 0x004d79ea; IsValidSpellIndex
extern "C" void  send_message(void*, int, void*, int, int);      // 0x0054e51a; send_message/OpCode

#include "EQPlayer.h"





#include "CEverQuest.h"

#include "EQ_Character.h"


#include "CDisplay.h"
#include "EQPMInfo.h"
#include "Packets.h"   // msgChangePCAffect, message 0x4132 out
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
// 0x004cb0e2
void EQ_Character::RemovePCAffectex(_GAMEBUFFINFO* slot, int sendToServer)
{
    msgChangePCAffect pkt;   // message 0x4132: this buff, removed
    int buffSlotPtr;
    int oldSpellId;
    short movementModifier;
    EQ_Spell* spellData;
    EQPlayer* viewActor;
    if (slot == 0) goto done;

    if (!IsValidSpellIndex(slot->SpellId)) {   // 0x004d79ea
        spellData = 0;
    } else {
        int spellId = slot->SpellId;
        if (spellId < 0 || spellId >= 4000)
            spellData = g_pSpellManager->DefaultSpell;
        else
            spellData = g_pSpellManager->Spells[spellId];
        if (spellData != 0 && strlen(spellData->WearOff) > 0) {  // 0x005c69d0
            g_pEverQuest->dsp_chat(spellData->WearOff, 0x108, 1); // 0x00537f99
        }
    }

    for (buffSlotPtr = 0; buffSlotPtr < (int)((unsigned char)GetMaxBuffs()); buffSlotPtr++) {   // 0x004c4637
        if (slot == GetBuff(buffSlotPtr)) goto found;   // 0x004c465a
    }
    goto done;
found:

    if (spellData != 0 &&
        (spellData->Attrib[0] == 0x17 || spellData->Attrib[0] == 0x16 ||
         (char)spellData->SpellType == 0)) {
        GetBuffSourceID(buffSlotPtr);
    }

    oldSpellId = slot->SpellId;
    slot->BuffType = 0;
    slot->SpellId = -1;
    slot->CasterLevel = 0;
    slot->Ticks = 0;
    slot->Counters = 0;
    slot->Activated = 0;
    slot->Modifier = 0;
    SetBuffSourceID(buffSlotPtr, 0);   // 0x004c46bb

    if (spellData == 0) goto done;

    if (SpawnInfo != 0) {
        unsigned char* attributePtr = spellData->Attrib;   // steps over Attrib: an index changes the function's size (tried)
        int attributeCounter = 12;
        do {
            unsigned char attributeType = *attributePtr;
            switch (attributeType) {
            case 0x39:
                if (SpawnInfo != 0 && SpawnInfo->Levitating() == 0) { // 0x00520a85
                    SpawnInfo->LevitationState = 0;
                    SpawnInfo->ActorInfo->IsAffectedByGravity = 1;
                    SpawnInfo->ActorInfo->LevitationMovementCounter = -1;
                }
                break;
            case 3:
                SpawnInfo->ActorInfo->MovementSpeedModifier = 0.0f;
                movementModifier = TotalSpellAffects(0x63, 1, (short*)(0));
                if (movementModifier < 0) {
                    eqspa_movement_rate(movementModifier);
                } else {
                    movementModifier = TotalSpellAffects(3, 1, (short*)(0));
                    if (movementModifier == 0) break;
                    eqspa_movement_rate(movementModifier);
                }
                break;
            case 0xc:
            case 0x1c:
            case 0x1d:
                UpdateMyVisibleStatus();
                break;
            case 0xd:
                g_pDisplay->UpdatePlayerVisibility(0); // 0x004af894
                if (g_pTarget != 0 && g_pTarget != g_pSelf &&
                    g_pDisplay->IsInvisible(g_pSelf, g_pTarget) != 0) { // 0x004afa90
                    g_pTarget = 0;
                }
                break;
            case 0x14: {
                EQPlayer* ent14 = SpawnInfo;
                if (ent14 != 0)
                    ent14->ActorInfo->IsBlind = 0;
                if (g_pEQMain != 0)
                    g_pEQMain->NeedsRedraw = 1;
                break;
            }
            case 0x1f:
                UnStunMe(); // 0x004c0102
                break;
            case 0x41:
            case 0x42: {
                if (SpawnInfo != 0 && SpawnInfo->Type == 0) {
                    InitInnates(SpawnInfo->Race, (unsigned short)Class);
                    g_pDisplay->TurnInfravisionEffectOff(); // 0x004b1559
                }
                break;
            }
            case 0x43: {
                if (g_pControlledPlayer != 0) {
                    g_pControlledPlayer->headEnvironmentChange((char)g_pSelf->ActorInfo->HeadEnvironment); // 0x0050bcac
                }
                viewActor = SpawnInfo;
                if (viewActor->ActorInfo == 0) {
                    g_pControlledPlayer = viewActor;
                    goto set_view_actor;
                }
                if (viewActor->ActorInfo->Mount != 0) {
                    g_pControlledPlayer = viewActor->ActorInfo->Mount;
                    break;
                }
                g_pControlledPlayer = viewActor;
                goto set_view_actor;
            }
            case 0x49:
            set_view_actor:
                viewActor = SpawnInfo;
                g_pDisplay->SetViewActorByName(viewActor->Name); // 0x004b3527
                break;
            case 0x57: {
                long va = (long)g_Cameras[camera_view].viewAngle;   // 0x0079969C + camera_view*0x1C; 0x0063be68
                g_pDisplay->SetViewAngle((short)va); // 0x004acaa6
                break;
            }
            case 0x63:
                SpawnInfo->ActorInfo->MovementSpeedModifier = 0.0f;
                movementModifier = TotalSpellAffects(3, 1, (short*)(0));
                if (movementModifier == 0) break;
                eqspa_movement_rate(movementModifier);
                break;
            }
            attributePtr = attributePtr + 1;
            attributeCounter = attributeCounter - 1;
        } while (attributeCounter != 0);
    }

    if (sendToServer != 0 && buffSlotPtr != -1) {
        pkt.id = SpawnInfo->SpawnId;
        memcpy(&pkt.affect, GetBuff(buffSlotPtr), sizeof(pkt.affect));  // 0x004c465a; 0x005c6c50
        pkt.affect.SpellId = (short)oldSpellId;
        pkt.slot = buffSlotPtr;
        send_message(&g_world, OP_Buff, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
done:
    ;
}
