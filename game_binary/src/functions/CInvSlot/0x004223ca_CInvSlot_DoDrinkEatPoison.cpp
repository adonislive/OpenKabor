#include "EqSoundManager.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004223ca CInvSlot::DoDrinkEatPoison(EQ_Item* item, int idx)
// member function, ECX=this (UNUSED), RET 8 cleans 2 stack args

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void __cdecl send_message(int world, int op, int buf, int size, int flag); // 0x0054e51a; send_message

#include "EQ_Character.h"

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQPMInfo.h"


#include "CInvSlot.h"

struct Frame {
    moveItem del;     // -0x20 .. -0x18: message 0x4147
    foodItem consume; // -0x14 .. -0x8: message 0x4156
    int amt;          // -0x4
};

void CInvSlot::DoDrinkEatPoison(EQ_Item* item, int idx)   // 0x004223ca
{
    char message[256];
    Frame f;
    int value;
    EQ_Equipment* p;
    int zero = 0;
    EQ_Equipment* it = (EQ_Equipment*)item;
    char stackCount;
    unsigned char* skill = &((EQ_Equipment*)item)->Skill;

    if (it->Skill == '*') {
        g_pEverQuest->ApplyPoison(it->InstanceId); // 0x00545c08
        return;
    }
    if (it->Skill == 0xe) {
        if (g_pCharInfo->Hunger >= 0x1770) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_EAT_ANY, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        build_token_string_PARAM((char*)(message), (int)(STR_YOU_TAKE_A_BITE_OUT_OF), it->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
        g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
        g_pCharInfo->Hunger += (it->CastTime * 100) / 2;
        if (g_pCharInfo->Hunger > 0x1770)
            g_pCharInfo->Hunger = 0x1770;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AHHH_THAT_WAS_TASTY, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        value = idx;
        f.consume.qty = -1;
        f.consume.from = value;
        f.consume.to = 0x3e7;
        f.consume.foodwater = 1;
        send_message((int)&g_world, OP_Consume, (int)&f.consume, sizeof(f.consume), 1);   // 0x0054e51a
        stackCount = it->StackCount;
        if (stackCount == 1) {
            ::operator delete((void *)(g_pCharInfo->Inventory[value]));  // 0x005c63b3
            g_pCharInfo->Inventory[value] = (EQ_Item*)zero;
            return;
        }
        it->StackCount = stackCount - 1;
        return;
    }
    if (it->Skill == 0xf) {
        if (g_pCharInfo->Thirst >= 0x1770) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_DRINK_ANY, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        build_token_string_PARAM((char*)(message), (int)(STR_YOU_TAKE_A_DRINK_FROM_AN), it->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
        g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
        g_pCharInfo->Thirst += (it->CastTime * 100) / 2;
        if (g_pCharInfo->Thirst > 0x1770)
            g_pCharInfo->Thirst = 0x1770;
        g_pEqSoundManager->WavePlay(0x95, (void*)(zero)); // 0x004d518b
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AHHH_THAT_WAS_REFRESHING, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        value = idx;
        f.consume.qty = -1;
        f.consume.from = value;
        f.consume.to = 0x3e7;
        f.consume.foodwater = 2;
        send_message((int)&g_world, OP_Consume, (int)&f.consume, sizeof(f.consume), 1);   // 0x0054e51a
        stackCount = it->StackCount;
        if (stackCount == 1) {
            ::operator delete((void *)(g_pCharInfo->Inventory[value]));  // 0x005c63b3
            g_pCharInfo->Inventory[value] = (EQ_Item*)zero;
            return;
        }
        it->StackCount = stackCount - 1;
        goto done;
    }
    if (it->Skill == '&') {
        if (g_pCharInfo->Drunkness >= 0xc8) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_COULD_NOT_POSSIBLY_CONSUME_MORE, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        build_token_string_PARAM((char*)(message), (int)(STR_GLUG_GLUG_GLUG_YOU_TAKE_A), it->Name, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero);
        g_pEverQuest->dsp_chat(message, 0x111, 1); // 0x00537f99
        f.amt = 0x28;
        if (g_pCharInfo->HasSkill(SKILL_ALCOHOL_TOLERANCE) != 0) { // 0x004b9f08
            g_pCharInfo->CheckSkillImprove(SKILL_ALCOHOL_TOLERANCE, 1.0f); // 0x004d0c0e
            value = RandNbr() % 100 + 1;
            if (value <= g_pCharInfo->Skills[SKILL_ALCOHOL_TOLERANCE] && value < 0x60) {
                f.amt = (value * 0x28) / g_pCharInfo->Skills[SKILL_ALCOHOL_TOLERANCE];
            }
        }
        g_pCharInfo->Drunkness += (short)f.amt;
        if (g_pCharInfo->Drunkness > 0xc8)
            g_pCharInfo->Drunkness = 0xc8;
        f.del.to = -1;
        f.del.qty = -1;
        f.del.from = idx;
        send_message((int)&g_world, OP_DeleteCharge, (int)&f.del, sizeof(f.del), 1);   // 0x0054e51a
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AHHH_THAT_WAS_REFRESHING, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        stackCount = it->StackCount;
        if (stackCount == 1) {
            ::operator delete((void *)(g_pCharInfo->Inventory[idx]));  // 0x005c63b3
            g_pCharInfo->Inventory[idx] = (EQ_Item*)zero;
            return;
        }
        it->StackCount = stackCount - 1;
        goto done;
    }
    {
        if ((unsigned char)it->EffectBuffType < 2)
            return;
        unsigned char t = (unsigned char)it->EffectType;
        if (t < 1)
            return;
        if ((char)g_pCharInfo->Class == CLASS_BARD
            && (t == 2 || t == 4 || t == 1)
            && g_pSelf->ActorInfo->CastingSpellId != -1) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_MUST_STOP_SINGING_TO_CAST, 0), 0x108, 1); // 0x007f9490; 0x00550efe
            goto done;
        }
        if (t == 2)
            return;
        if (g_pSelf->ActorInfo->CastingSpellId != -1)
            return;
        g_pCharInfo->CastSpell(0xa, zero, (void** )(&item), (short)idx); // 0x004c483b
        if (*skill != 0x15)
            return;
        g_pEqSoundManager->WavePlay(0x95, (void*)(zero)); // 0x004d518b
    }
done: ;
}
