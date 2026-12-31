#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Main.h"
#include "EQ_HSlider.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CInvSlotMgr.h"
#include "Packets.h"   // disarmMsg, message 0x40AA in and out; nameInt, 0x41B2 out
#include "EQ_PC.h"

extern "C" {
    // each "extern" line below that names a data file is defined there
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); CEverQuest_data.cpp
    extern unsigned char g_0x008092d8;   // CEverQuest_data.cpp
    __declspec(selectany) int  g_0x005fba28 = 0x30;


    void  __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a

}
#include "EQMisc.h"

#include "CDisplay.h"


#include "StringTable.h"

#include "CEverQuest.h"



extern "C" void __cdecl msg_disarm(unsigned char messageId, unsigned char opCode, disarmMsg* msg)   // 0x004dfc2a; message 0x40AA
{
    int slotIndex;
    short difficultyCheck;
    EQ_PC* characterInfo;
    int skillId;
    int randomRoll;
    EQ_Container* object;
    char* targetName;
    EQ_Equipment* targetCharacter;
    unsigned short skillValue;
    EQ_Item** slotPtr;
    int count;
    unsigned char srcQty;
    char messageBuffer[256];
    nameInt ns;
    disarmMsg r;
    struct { EQ_Item** inventorySlotPtr; int targetSlotId; int slotId; int sourceSlotType; } L;
    unsigned short sourceId;

    char disarmByte = msg->status;
    slotIndex = 0;
    L.targetSlotId = 0;
    skillValue = 0;
    if (disarmByte == -1) {

    msg->status = 0;
    characterInfo = g_pCharInfo;
    if (g_pCharInfo->Inventory[13] != 0) {
        L.sourceSlotType = 0xd;
        targetCharacter = (EQ_Equipment*)(g_pCharInfo->Inventory[13]);
    } else if (g_pCharInfo->Inventory[14] != 0) {
        L.sourceSlotType = 0xe;
        targetCharacter = (EQ_Equipment*)(g_pCharInfo->Inventory[14]);
    } else if (g_pCharInfo->Inventory[11] != 0) {
        L.sourceSlotType = 0xb;
        targetCharacter = (EQ_Equipment*)(g_pCharInfo->Inventory[11]);
    } else {
        goto reply_zero;
    }

    if (targetCharacter->Type == 0) {
        skillId = g_pSelf->SkillUsed(targetCharacter->Skill); // 0x0050ba7e
        skillValue = (unsigned short)g_pCharInfo->Skills[skillId];
    }

    randomRoll = RandNbr() % 100;
    difficultyCheck = (unsigned short)msg->skill - skillValue + 10;
    randomRoll = (short)(randomRoll + 1);
    if (difficultyCheck < 5) difficultyCheck = 5;
    if (difficultyCheck > 0x14) difficultyCheck = 0x14;
    if (randomRoll > difficultyCheck) goto reply;

    msg->status = 1;
    if (g_bNewUI == 0) {
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
    }

    L.slotId = 0x16;
    L.inventorySlotPtr = &g_pCharInfo->Inventory[22];
    do {
        object = (EQ_Container*)*L.inventorySlotPtr;
        if (object == 0) {
            L.targetSlotId = L.slotId;
            goto check;
        }
        if (object->Type != 1) goto next;
        count = object->Capacity;
        if (!(0 < count)) goto next;
        slotIndex = 0;
        slotPtr = &object->items[0];
        for (; slotIndex < count; ) {
            if (*slotPtr != 0 ||
                g_pCharInfo->Inventory[(short)L.sourceSlotType]->Size >
                object->SizeCapacity) {
                if (slotIndex < count) { if (count != slotIndex) { slotIndex++; } else { slotIndex++; } } else { slotIndex++; }
                slotPtr++;
            } else {
                L.targetSlotId = slotIndex + (L.slotId * 5 + 0xf) * 2;
                goto check;
            }
        }
        goto next;
    check:
        if ((short)L.targetSlotId != 0) goto domove;
    next:
        L.slotId++;
        L.inventorySlotPtr++;
    } while (L.slotId < 0x1e);

    if (g_pCharInfo->Inventory[0] != 0) {
        strcpy(ns.name, g_pCharInfo->Name);  // 0x005c63c0
        ns.value = (short)L.sourceSlotType;
        send_message((int)&g_world, OP_DeleteItemReply, ns.name, 0x44, 1);   // 0x0054e51a
        goto cdisplay;
    }

domove:
    if (g_bNewUI != 0)
        g_pInvSlotMgr->MoveItem((short)L.sourceSlotType, (short)L.targetSlotId, 0, 1);   // 0x0063d6b4
    else
        g_pEQMain->MoveItem((short)L.sourceSlotType, (short)L.targetSlotId, 0, 1); // 0x0047db86

cdisplay:
    if ((short)L.sourceSlotType == 0xd)
        g_pDisplay->UpdateItemSlot(g_pSelf, 7, (int)&g_0x005fba28); // 0x004a9e55
    else if ((short)L.sourceSlotType == 0xe || (short)L.sourceSlotType == 0xb)
        g_pDisplay->UpdateItemSlot(g_pSelf, 8, (int)&g_0x005fba28); // 0x004a9e55

    UpdateLight(g_pCharInfo);
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_HAVE_BEEN_DISARMED, 0), 0x111, 1); // 0x007f9490; 0x00550efe
    goto reply;

reply_zero:
    msg->status = 0;
reply:
    r.status = msg->status;
    r.target = msg->source;   // the reply swaps the two ids
    r.source = msg->target;
    send_message((int)&g_world, OP_Disarm, (char*)&r, 8, 1);   // 0x0054e51a

    } else {
        if (disarmByte > 0) {
            sourceId = msg->source;
            if (sourceId > 0 && sourceId < 5000)
                object = (EQ_Container*)g_EntityArray[sourceId];
            else
                object = 0;
            if (object != 0) {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_DISARMED), (char*)(g_pEverQuest->trimName(((EQPlayer*)object)->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                g_pEverQuest->dsp_chat(messageBuffer, 0x10e, 1); // 0x00537f99
            }
            g_pCharInfo->CheckSkillImprove(SKILL_DISARM, 1.0f); // 0x004d0c0e
            return;
        }
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOUR_ATTEMPT_TO_DISARM_FAILED, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
    }
}
