#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x0040fdcb CCharacterSelect_SetRoomLocationByIndex
// A float literal used TWICE in a block is CSE'd into a pinned x87 value:
//   fld [K]; fld [mem]; fadd st(1); fstp [mem]; fld [mem2]; fadd st(1); ...; fstp st(0)
// A single-use literal instead folds as the F-op memory operand (fadd [K]).
// Crib: pack_physics 0x004f224e (`pos->x + 0.5f` / `pos->y + 0.5f`).
// The three/two branches then tail-merge into one shared update block.


#include "CDisplay.h"



#include "CCharacterSelect.h"
void CCharacterSelect::SetRoomLocationByIndex(int characterSlotIndex, EQPlayer* entity)   // 0x0040fdcb
{
    SetLocationByClass(entity, 0, g_pSelf->Class);   // 0x0040fa3a (the class's own member)
    entity->Z = entity->Z + 4.0f;
    switch (characterSlotIndex) {
    case 0:
        if (g_pSelf->Class == CLASS_MAGICIAN) {
            entity->Y = entity->Y + 15.0f;
            entity->X = entity->X + 15.0f;
        } else if (g_pSelf->Class == CLASS_NECROMANCER) {
            entity->Y = entity->Y + 12.0f;
            entity->X = entity->X + 12.0f;
        } else {
            entity->Y = entity->Y + 20.0f;
            entity->X = entity->X + 20.0f;
        }
        break;
    case 1:
        entity->Y = entity->Y + 20.0f;
        break;
    case 2:
        if (g_pSelf->Class == CLASS_MAGICIAN) {
            entity->Y = entity->Y + 15.0f;
            entity->X = entity->X - 15.0f;
        } else {
            entity->Y = entity->Y + 20.0f;
            entity->X = entity->X - 20.0f;
        }
        break;
    case 3:
        entity->X = entity->X - 20.0f;
        break;
    case 4:
        if (g_pSelf->Class == CLASS_MAGICIAN) {
            entity->Y = entity->Y - 15.0f;
            entity->X = entity->X - 15.0f;
        } else {
            entity->Y = entity->Y - 20.0f;
            entity->X = entity->X - 20.0f;
        }
        break;
    case 5:
        entity->Y = entity->Y - 20.0f;
        break;
    case 6:
        if (g_pSelf->Class == CLASS_MAGICIAN) {
            entity->Y = entity->Y - 15.0f;
            entity->X = entity->X + 15.0f;
        } else {
            entity->Y = entity->Y - 20.0f;
            entity->X = entity->X + 20.0f;
        }
        break;
    }
    entity->FacePlayer(g_pSelf); // 0x00508120
    entity->PositionOnFloor(); // 0x0050c1a9
    g_pDisplay->UpdatePlayerActor(entity); // 0x004af76e
}
