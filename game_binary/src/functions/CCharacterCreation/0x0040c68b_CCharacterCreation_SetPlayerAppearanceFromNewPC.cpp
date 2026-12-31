#include "CCharacterSelect.h"
#include "CCharacterCreation.h"
#include "EQ_PC.h"

// 0x0040c68b CCharacterCreation::SetPlayerAppearanceFromNewPC
// Mac sig: CCharacterCreation::SetPlayerAppearanceFromNewPC(EQPlayer*, EQ_PC*, bool)
// __thiscall, RET 0xc (3 stack args)

#include "EQPlayer.h"
#include "CDisplay.h"
extern "C" char g_0x005fba28[];   // 0x005fba28


#pragma optimize("y", off)
void CCharacterCreation::SetPlayerAppearanceFromNewPC(EQPlayer* playerEntity, EQ_PC* characterData, bool flag)
{
    if (playerEntity == 0) {
        return;
    }

    // Copy 6 appearance bytes from characterData to playerEntity (in original asm order)
    playerEntity->BeardStyle = (char)(characterData)->BeardStyle;
    playerEntity->BeardColor = (char)(characterData)->BeardColor;
    playerEntity->HairStyle = (char)(characterData)->HairStyle;
    playerEntity->HairColor = (char)(characterData)->HairColor;
    playerEntity->EyeColor1 = (char)(characterData)->EyeColor1;
    playerEntity->EyeColor2 = (char)(characterData)->EyeColor2;

    // SwitchModel(entity, gender, race-1, 0, class)
    union { void (__stdcall* f)(EQPlayer*, unsigned char, short, unsigned char, unsigned char); void (CCharacterSelect::*m)(EQPlayer*, unsigned char, short, unsigned char, unsigned char); } u;   // 0x0040ff15: the definer's static stdcall member CCharacterSelect::SwitchModel, called with g_0x0063d5d8 in ECX as before
    u.f = &CCharacterSelect::SwitchModel;
    (g_pCharacterSelect->*u.m)(
        playerEntity,
        (unsigned char)(characterData)->Gender,
        (short)(characterData->Race - 1),
        0,
        characterData->Class);

    // Loop 1: SetArmorType(slot, 0) and clear materialColor[slot]
    int slot = 0;
    unsigned int *matPtr = playerEntity->EquipmentMaterialColor;   // stepped over its 9 entries
    do {
        playerEntity->SetArmorType(slot, 0); // 0x0052003c
        *matPtr = 0;
        slot++;
        matPtr++;
    } while (slot < 9);

    // Loop 2: HandleMaterialEx for slots 0..8 (inline getter calls so compiler keeps args on stack)
    int s = 0;
    do {
        g_pDisplay->HandleMaterialEx( // 0x004a2a7a
            playerEntity,
            s,
            (unsigned short)(characterData)->GetArmorType(s), // 0x004d0c11
            (unsigned short)(playerEntity)->GetArmorType(s), // 0x00520020
            0,
            1);
        s++;
    } while (s < 9);

    // SwapFace
    g_pDisplay->SwapFace( // 0x004a0e67
        playerEntity,
        (int)(unsigned char)(characterData)->Face,
        (int)(playerEntity)->Face);

    // Two calls of UpdateItemSlot 0x004a9eb3, the 4-argument overload
    g_pDisplay->UpdateItemSlot(playerEntity, 7, g_0x005fba28, 1); // 0x004a9eb3; 0x005fba28
    g_pDisplay->UpdateItemSlot(playerEntity, 8, g_0x005fba28, 1); // 0x004a9eb3; 0x005fba28
}
#pragma optimize("y", on)
