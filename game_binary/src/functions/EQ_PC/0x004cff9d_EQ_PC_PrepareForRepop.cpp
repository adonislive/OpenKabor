#include "EQ_Container.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
// 0x004cff9d EQ_PC_PrepareForRepop
// __thiscall, this=ESI, RET 4, 1 stack param (killerType)

extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
#include "EQ_Main.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (object)


extern "C" void send_message(int, int, int, int, int); // 0x0054e51a; send_message (cdecl)




#include "EQ_PC.h"
#include "CDisplay.h"
#include "CRaid.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupLeader
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
// 0x004cff9d

void EQ_PC::PrepareForRepop(int* killerType)
{
    EQ_PC* self = this;

    self->VehicleName[0] = 0;
    self->ZoneEnterY = self->BindY[0];
    self->ZoneEnterHeading = 0.0f;
    self->ZoneEnterX = self->BindX[0];
    self->ZoneEnterZ = self->BindZ[0];
    self->ZoneId = self->BindZoneId[0];

    g_pDisplay->SetViewAngle((int)g_Cameras[camera_view].viewAngle); // 0x0079969C + camera_view*0x1C; 0x0063be68; 0x004acaa6
    g_pDisplay->SetGenericEnvironment(); // 0x004aa8ea

    if (g_GroupLeader[0] != 0) {
        g_InvitePending = 0;   // 0x007f6afa
        EQPMInfo* actor = g_pSelf->ActorInfo;
        actor->GroupIndex = -1;
        g_pSelf->SetInvited(0); // 0x0050c216
    }

    CRaid* raid = &g_RaidInfo;
    if (raid->IsInRaid() != 0) { // 0x0049d260
        raid->SetTargetRaidPlayer(0); // 0x0049d2c2
        raid->ResetFromDeath(); // 0x0049d277
    }

    if (g_pEQMain != 0) {
        g_pEQMain->NeedsRedraw = 1;
    }

    int index = 0;
    while (index < (int)(unsigned char)((unsigned char)GetMaxBuffs())) {   // 0x004c4637
        _GAMEBUFFINFO* buffPtr = GetBuff(index);   // 0x004c465a
        buffPtr->SpellId = -1;
        buffPtr->BuffType = 0;
        buffPtr->Modifier = 0;
        buffPtr->CasterLevel = 0;
        buffPtr->Ticks = 0;
        buffPtr->Counters = 0;
        index++;
    }

    RefreshMe((int)killerType);   // 0x004cff43
    self->Drunkness = 0;
    if ((unsigned char)(char)(self)->Level > 9 || self->Unknown0D14 != 0) {
        self->Platinum = 0;
        self->Gold = 0;
        self->Silver = 0;
        self->Copper = 0;
        self->CursorPlatinum = 0;
        self->CursorGold = 0;
        self->CursorSilver = 0;
        self->CursorCopper = 0;
    }

    {
        short* p = self->MemorizedSpell;
        for (int i = 0; i < 8; i++) p[i] = -1;
    }
    {
        int* p = self->SpellGemCanUseOffset;
        for (int i = 0; i < 10; i++) p[i] = 0;
    }

    killerType = (int*)0;
    int* armorPtr = self->EquipmentMaterialColor;
    do {
        SetArmorType((int)killerType, 0);
        killerType = (int*)((int)killerType + 1);
        *armorPtr = 0;
        armorPtr++;
    } while ((int)killerType < 9);

    if ((unsigned char)(char)(self)->Level > 9 || self->Unknown0D14 != 0) {
        EQ_Item** inv = self->Inventory;
        int remainingItems = 0x1e;
        do {
            EQ_Container* container = (EQ_Container*)*inv;
            if (container != 0) {
                int itemIndex;
                if (container->Type == 1 && (itemIndex = 0, container->Capacity > 0)) {
                    EQ_Item** itemDataPtr = &container->items[0];
                    do {
                        if (*itemDataPtr != 0) {
                            ::operator delete((void*)*itemDataPtr);  // 0x005c63b3
                            *itemDataPtr = 0;
                        }
                        itemIndex++;
                        itemDataPtr++;
                    } while (itemIndex < (int)container->Capacity);
                }
                ::operator delete((void*)*inv);  // 0x005c63b3
                *inv = 0;
            }
            inv++;
            remainingItems--;
        } while (remainingItems != 0);
    }

    killerType = (int*)0;
    armorPtr = self->EquipmentMaterialColor;
    do {
        SetArmorType((int)killerType, 0);
        killerType = (int*)((int)killerType + 1);
        *armorPtr = 0;
        armorPtr++;
    } while ((int)killerType < 9);

    if (g_pCorpse != 0) {
        send_message((int)&g_world, OP_EndLootRequest, (int)&g_pCorpse->SpawnId, 2, 1);   // 0x0054e51a
    }
}
