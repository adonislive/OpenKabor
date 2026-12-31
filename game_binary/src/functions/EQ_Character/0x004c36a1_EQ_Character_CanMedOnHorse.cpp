#include "EQMisc.h"   // g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

// 0x004c36a1 EQ_Character_CanMedOnHorse
// MMOBUGS's list names it (EQClasses.cpp:4165, between FindItemQty 0x004c358d and ExpendItemCharge 0x004c36dc, as here); Mac and
// PPC have none. Ours was IsCharacterMeditating. It returns 1 when the character isn't auto-attacking and sits on a Mount that
// isn't moving. Caller: DoMeditation 0x004c3def.
#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::CanMedOnHorse()
{
    EQPlayer* spawn = SpawnInfo;
    if (!spawn)
        return 0;
    EQPMInfo* ptr = spawn->ActorInfo;
    if (!ptr)
        return 0;
    if (g_EverQuestinfo.AutoAttack != 0)   // 0x007f6ffe
        return 0;
    EQPlayer* sub = ptr->Mount;
    if (!sub)
        return 0;
    if (sub->MovementSpeed == 0.0f)   // 0x005e6f4c
        return 1;
    return 0;
}
