#include "EqSoundManager.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00485653 EQ_Main_DoDrinkEatPoison
// Mac (__ZN7EQ_Main16DoDrinkEatPoisonEP12EQ_EquipmentP7EQ_Items) and PPC (DoDrinkEatPoison__7EQ_MainFP12EQ_EquipmentP7EQ_Items)
// name it; ours: DoDrinkEatPoison_or_Consume. It applies a poison (CEverQuest::ApplyPoison 0x00545c08), or eats or
// drinks the item. Callers: ProcessButton 0x00471a6a (twice), ProcessButton 0x00476f70, doHotButtonRightClick 0x00495404.
// Signature idiom confirmed from twin 0x004c0f62 EQ_Character_ProcessHungerandThirst
// (byte-exact sibling): getString(id,0) 2-arg, dsp_chat(msg,color,rel) 3-arg.
#include <string.h>  // strcpy (the real C runtime header)
#pragma optimize("y", off)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World object base

extern "C" void  send_message(int world, int opcode, void* data, int size, int flag); // 0x0054e51a; send_message
#include "EQMisc.h"

#include "EQ_Main.h"
#include "CEverQuest.h"
#include "StringTable.h"


#include "EQ_Character.h"
#include "EQPMInfo.h"
void EQ_Main::DoDrinkEatPoison(EQ_Equipment* Item, EQ_Item* unused, short slotId)   // 0x00485653
{
    char messageBuffer[256];
    char itemName[36];
    struct { moveItem del; foodItem food; } packetData;   // message 0x4147 (del) and 0x4156 (food), side by side as in the original's frame
    int  slotIndex;
    unsigned char sc;
    unsigned char eff;
    int amount;
    int r;
    short tol;

    strcpy(itemName, Item->Name);  // 0x005c63c0
    unsigned char t = ((EQ_Equipment*)((EQ_Item*)Item))->Skill;

    if (t == 0x2a) {
        g_pEverQuest->ApplyPoison(Item->InstanceId); // 0x00545c08
        return;
    }

    if (0) {
L_case_f:
        if (g_pCharInfo->Thirst >= 6000) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_DRINK_ANY, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_TAKE_A_DRINK_FROM_AN), (char*)(Item->Name), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
        g_pCharInfo->Thirst += (((EQ_Equipment*)((EQ_Item*)Item))->CastTime * 100) / 2;
        if (6000 < g_pCharInfo->Thirst) g_pCharInfo->Thirst = 6000;
        g_pEqSoundManager->WavePlay(0x95, 0); // 0x004d518b
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_AHHH_THAT_WAS_REFRESHING, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        slotIndex = slotId;
        packetData.food.qty = -1; packetData.food.from = slotIndex; packetData.food.to = 0x3e7; packetData.food.foodwater = 2;
        send_message((int)&g_world, OP_Consume, &packetData.food, sizeof(packetData.food), 1);   // 0x0054e51a
        sc = ((EQ_Equipment*)((EQ_Item*)Item))->StackCount;
        if (sc == 1) {
            ::operator delete(((void*)g_pCharInfo->Inventory[slotIndex]));  // 0x005c63b3
            g_pCharInfo->Inventory[slotIndex] = 0;
            goto L_end;
        } else {
            ((EQ_Equipment*)((EQ_Item*)Item))->StackCount = sc - 1;
            return;
        }
    }

    if (t == 0xe) {
        if (g_pCharInfo->Hunger >= 6000) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_EAT_ANY, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_TAKE_A_BITE_OUT_OF), (char*)(Item->Name), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
        g_pCharInfo->Hunger += (((EQ_Equipment*)((EQ_Item*)Item))->CastTime * 100) / 2;
        if (6000 < g_pCharInfo->Hunger) g_pCharInfo->Hunger = 6000;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_AHHH_THAT_WAS_TASTY, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        slotIndex = slotId;
        packetData.food.qty = -1; packetData.food.from = slotIndex; packetData.food.to = 0x3e7; packetData.food.foodwater = 1;
        send_message((int)&g_world, OP_Consume, &packetData.food, sizeof(packetData.food), 1);   // 0x0054e51a
        sc = ((EQ_Equipment*)((EQ_Item*)Item))->StackCount;
        if (sc == 1) {
            ::operator delete(((void*)g_pCharInfo->Inventory[slotIndex]));  // 0x005c63b3
            g_pCharInfo->Inventory[slotIndex] = 0;
            goto L_end;
        } else {
            ((EQ_Equipment*)((EQ_Item*)Item))->StackCount = sc - 1;
            return;
        }
    }

    if (t == 0xf) goto L_case_f;

    if (0) {
L_defmsg:
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_STOP_SINGING_TO_CAST, 0), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    if (t == 0x26) {
        if (g_pCharInfo->Drunkness >= 200) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_CONSUME_MORE, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_GLUG_GLUG_GLUG_YOU_TAKE_A), (char*)(Item->Name), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
        amount = 0x28;
        if (g_pCharInfo->HasSkill(SKILL_ALCOHOL_TOLERANCE) != 0) { // 0x004b9f08
            g_pCharInfo->CheckSkillImprove(SKILL_ALCOHOL_TOLERANCE, 1.0f); // 0x004d0c0e
            r = RandNbr() % 100 + 1;
            tol = g_pCharInfo->Skills[SKILL_ALCOHOL_TOLERANCE];
            if (r <= tol && r < 0x60) {
                amount = (r * 0x28) / tol;
            }
        }
        g_pCharInfo->Drunkness = g_pCharInfo->Drunkness + (short)amount;
        if (200 < g_pCharInfo->Drunkness) g_pCharInfo->Drunkness = 200;
        packetData.del.from = slotId; packetData.del.to = -1; packetData.del.qty = -1;
        send_message((int)&g_world, OP_DeleteCharge, &packetData.del, sizeof(packetData.del), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_AHHH_THAT_WAS_REFRESHING, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        sc = ((EQ_Equipment*)((EQ_Item*)Item))->StackCount;
        if (sc == 1) {
            slotIndex = slotId;
            ::operator delete(((void*)g_pCharInfo->Inventory[slotIndex]));  // 0x005c63b3
            g_pCharInfo->Inventory[slotIndex] = 0;
            return;
        } else {
            ((EQ_Equipment*)((EQ_Item*)Item))->StackCount = sc - 1;
            goto L_end;
        }
    }

    // default
    if (((EQ_Equipment*)((EQ_Item*)Item))->EffectBuffType < 2) return;
    eff = ((EQ_Equipment*)((EQ_Item*)Item))->EffectType;
    if (eff < 1) return;
    if ((char)g_pCharInfo->Class == CLASS_BARD &&
        (eff == 2 || eff == 4 || eff == 1) &&
        g_pSelf->ActorInfo->CastingSpellId != -1) {
        goto L_defmsg;
    }
    if (eff == 2) return;
    if (g_pSelf->ActorInfo->CastingSpellId != -1) return;
    g_pCharInfo->CastSpell(0xa, 0, (void** )((void*)&unused), slotId); // 0x004c483b
    if (((EQ_Equipment*)((EQ_Item*)Item))->Skill != 0x15) return;
    g_pEqSoundManager->WavePlay(0x95, 0); // 0x004d518b
L_end:
    ;
}
