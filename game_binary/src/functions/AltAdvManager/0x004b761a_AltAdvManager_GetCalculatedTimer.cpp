// 0x004b761a AltAdvManager_GetCalculatedTimer
// MMOBUGS's list, Mac (__ZN13AltAdvManager18GetCalculatedTimerEP5EQ_PCs) and PPC name it as our code does; the label had an
// address name.
// __thiscall, ECX=this, args (EQ_PC* character, short abilityId), RET 0x8
// 488B switch dispatch

#include "EQ_PC.h"
#include "EQPlayer.h"

#include "AltAdvEntry.h"
#include "AltAdvManager.h"
unsigned int AltAdvManager::GetCalculatedTimer(EQ_PC* character, short abilityId)   // 0x004b761a
{
    unsigned int baseTimer = Abilities[abilityId]->ReuseTimer;
    if (baseTimer <= 0) goto end;
    if (character == 0) goto end;
    if (character->SpawnInfo == 0) goto end;
    if (character->SpawnInfo->ActorInfo == 0) goto end;

    {
        int level;

        switch (abilityId) {
            case 0x27: level = character->GetAbility(0x9a); break;
            case 0x28: level = character->GetAbility(0x9b); break;
            case 0x29: level = character->GetAbility(0x9c); break;
            case 0x2b: level = character->GetAbility(0x9f); break;
            case 0x32: level = character->GetAbility(0x9e); break;
            case 0x39: level = character->GetAbility(0x9d); break;
            case 0x3a: {
                int lvl = character->GetAbility(0xa1);
                if (lvl == 1) baseTimer -= 0x21c;
                else if (lvl == 2) baseTimer -= 0x438;
                else if (lvl == 3) baseTimer -= 0x654;
                goto end;
            }
            case 0x42: level = character->GetAbility(0xa2); break;
            case 0x49: {
                int lvl = character->GetAbility(0xc4);
                if (lvl == 1) baseTimer -= 7;
                else if (lvl == 2) baseTimer -= 0xe;
                else if (lvl == 3) baseTimer -= 0x15;
                goto end;
            }
            case 0x56:
            case 0x57: {
                int lvl = character->GetAbility(0xc9);
                if (lvl == 1) baseTimer -= 0x2d0;
                else if (lvl == 2) baseTimer -= 0x5a0;
                else if (lvl == 3) baseTimer -= 0x870;
                goto end;
            }
            case 0x62: level = character->GetAbility(0xa5); break;
            case 0x66: level = character->GetAbility(0xa6); break;
            case 0x6b: level = character->GetAbility(0xa7); break;
            case 0x6d: level = character->GetAbility(0xa4); break;
            case 0x6e: level = character->GetAbility(0xa3); break;
            case 0x75: level = character->GetAbility(0xa0); break;
            default: goto end;
        }

        unsigned int pct;
        if (level == 1) pct = 10;
        else if (level == 2) pct = 20;
        else if (level == 3) pct = 30;
        else goto end;

        baseTimer -= (pct * baseTimer) / 100;
    }
end:
    return baseTimer;
}
