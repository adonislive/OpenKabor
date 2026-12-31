#include "EQ_CharSelS.h"
#include "CCharacterSelect.h"
// 0x0053b7dc CEverQuest::SetPlayerAppearanceFromPInfo
// Mac sig: CEverQuest::SetPlayerAppearanceFromPInfo(EQPlayer*, int, bool)
// member function, RET 0xc (3 stack args + ECX=this)

#include <stdio.h>  // sprintf (the real C runtime header)

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

#include "EQPlayer.h"




#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" char strings_TextIOIsNULLCanTClearRawTextBuffer[];   // 0x00612b84 (the block; uses below at offsets into it)
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" unsigned char g_0x008092d8;   // g_bNewUI (EQMisc.h)
void CEverQuest::SetPlayerAppearanceFromPInfo(EQPlayer* player, int characterIndex, bool updateModel)   // 0x0053b7dc
{
    char buf[0x200];

    if (player == 0) {
        return;
    }
    if (characterIndex < 0 || characterIndex > 7) {
        EQTRACE(strings_TextIOIsNULLCanTClearRawTextBuffer + 76);   // 0x00402314; 0x00612bd0
        return;
    }

    player->BeardStyle = CharBeardStyles[characterIndex];
    player->BeardColor = CharBeardColors[characterIndex];
    player->HairStyle = CharHairStyles[characterIndex];
    player->HairColor = CharHairColors[characterIndex];
    player->EyeColor1 = CharEyeColors1[characterIndex];
    player->EyeColor2 = CharEyeColors2[characterIndex];

    if (updateModel) {
        if (g_bNewUI != 0) {
            union { void (__stdcall* f)(EQPlayer*, unsigned char, short, unsigned char, unsigned char); void (CCharacterSelect::*m)(EQPlayer*, unsigned char, short, unsigned char, unsigned char); } u;   // 0x0040ff15: the definer's static stdcall member CCharacterSelect::SwitchModel, called with g_0x0063d5d8 in ECX as before
            u.f = &CCharacterSelect::SwitchModel;
            (g_pCharacterSelect->*u.m)(
                player,
                CharGenders[characterIndex],
                (short)(CharRaces[characterIndex] - 1),
                0,
                CharClasses[characterIndex]);
        } else {
            g_pCharSelS->SwitchModel(   // 0x00448875
                CharGenders[characterIndex],
                (short)(CharRaces[characterIndex] - 1),
                0,
                CharClasses[characterIndex]);
        }
    }

    int slot = 0;
    unsigned int* matPtr = player->EquipmentMaterialColor;
    do {
        player->SetArmorType(slot, 0); // 0x0052003c
        *matPtr = 0;
        slot++;
        matPtr++;
    } while (slot < 9);

    int s = 0;
    
    do {
        g_pDisplay->HandleMaterialEx( // 0x004a2a7a
            player,
            s,
            (unsigned short)(short)CharArmorMaterials[characterIndex][s],
            (unsigned short)player->GetArmorType(s), // 0x00520020
            CharArmorColors[characterIndex][s],
            1);
        s++;
        
    } while (s < 9);

    g_pDisplay->SwapFace( // 0x004a0e67
        player,
        (unsigned int)CharFaces[characterIndex],
        (unsigned int)player->Face);

    int item1 = CharPrimaryModels[characterIndex];
    if (item1 > 0) {
        sprintf(buf, (char const*)(int)"IT%d", item1);  // 0x005c5f6c; 0x00603bd4
        g_pDisplay->UpdateItemSlot(player, 7, buf, 1); // 0x004a9eb3
    } else {
        g_pDisplay->UpdateItemSlot(player, 7, g_0x005fba28, 1); // 0x004a9eb3; 0x005fba28
    }

    int item2 = CharSecondaryModels[characterIndex];
    if (item2 > 0) {
        sprintf(buf, (char const*)(int)"IT%d", item2);  // 0x005c5f6c; 0x00603bd4
        g_pDisplay->UpdateItemSlot(player, 8, buf, 1); // 0x004a9eb3
    } else {
        g_pDisplay->UpdateItemSlot(player, 8, g_0x005fba28, 1); // 0x004a9eb3; 0x005fba28
    }
}
#pragma optimize("y", on)
