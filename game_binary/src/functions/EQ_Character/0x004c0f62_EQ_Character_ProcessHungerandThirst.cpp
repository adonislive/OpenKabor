extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x004c0f62 EQ_Character_ProcessHungerandThirst
// Modeled on adjacent twin 0x004c0e32 ProcessEnvironment + chat pattern from 0x004f799f do_channel

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int g_0x007d0258;   // g_characterStatusEffect
#include "CEverQuest.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0


#include "StringTable.h"
          // getString
 // dsp_chat

#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c0f62

// It takes unsigned int, as Mac, PPC and MMOBUGS declare it (ours took int).
void EQ_Character::ProcessHungerandThirst(unsigned int currentTime)
{
    int isMounted = 0;
    EQPlayer* item = SpawnInfo;
    if (item != 0 && (char)(item)->Type == 0 && this != 0) {
        if ((char)(item)->IsGameMaster == 0 && ((EQ_PC*)this)->Deity != DEITY_MNPC) {
            unsigned int stringID;
            if (TotalSpellAffects(0x73, 1, (short*)(0)) != 0) {
                if (Thirst < 0xdac) Thirst = 0xdac;
                if (Hunger < 0xdac) Hunger = 0xdac;
            }
            EQPMInfo* actorInfo = SpawnInfo->ActorInfo;
            if (actorInfo != 0) {
                if (actorInfo->IsTrader != 0) return;
                EQPMInfo* actor = SpawnInfo->ActorInfo;
                if (actor != 0 && (int)(actor)->Mount != 0) isMounted = 1;
            }
            stringID = 46000;
            if (Class == CLASS_MONK) stringID = 92000;
            if (SpawnInfo != 0 && actorInfo != 0 && GetAbility(0xf) != 0) {
                int survivalBonus = 0;
                int t = GetAbility(0xf);
                if (t == 1) survivalBonus = 0x6e;
                else if (t == 2) survivalBonus = 0x7d;
                else if (t == 3) survivalBonus = 0x96;
                stringID = stringID + (survivalBonus * stringID) / 100;
            }
            int color = 0x111;
            int reliable = 1;
            int interval = 3000;
            if (passed_solo == 0 && passed_tutorial == 0 &&
                (unsigned)(currentTime - (int)SpawnInfo->ActorInfo->Unknown064) > stringID) {
                if (Thirst < interval && g_WaitingForNPC == 0 && g_WaitingForServerAck == 0 &&
                    AutoEat(0) == 0) {
                    if (*(volatile int*)&isMounted)
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_AND_YOUR_MOUNT_ARE_THIRSTY, 0), color, reliable); // 0x007f9490; 0x00550efe ; 0x00537f99
                    else
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_THIRSTY, 0), color, reliable); // 0x007f9490; 0x00550efe ; 0x00537f99
                }
                if (Hunger < interval && g_WaitingForNPC == 0 && g_WaitingForServerAck == 0 &&
                    AutoEat(1) == 0) {
                    if (*(volatile int*)&isMounted)
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_AND_YOUR_MOUNT_ARE_HUNGRY, 0), color, reliable); // 0x007f9490; 0x00550efe ; 0x00537f99
                    else
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_HUNGRY, 0), color, reliable); // 0x007f9490; 0x00550efe ; 0x00537f99
                }
                int currentGameTime = EqGetTime();
                SpawnInfo->ActorInfo->Unknown064 = currentGameTime;
                if (TotalSpellAffects(0x73, 1, (short*)(0)) == 0) {
                    short status = ((short)CheckFoodAndWater());   // 0x004c3bfa
                    switch (status) {
                    case 1:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_OUT_OF_FOOD, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 2:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_LOW_ON_FOOD, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 4:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_OUT_OF_DRINK, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 5:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_OUT_OF_FOOD_AND_DRINK, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 6:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_OUT_OF_DRINK_AND, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 8:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_LOW_ON_DRINK, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 9:  g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_OUT_OF_FOOD_AND_LOW, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    case 10: g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_LOW_ON_FOOD_AND, 0), color, reliable); break; // 0x007f9490; 0x00550efe ; 0x00537f99
                    }
                }
            }
        } else {
            Thirst = 0x7d00;
            Hunger = 0x7d00;
        }
    }
end:
    return;
}
