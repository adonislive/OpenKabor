// 0x004a28b0 CDisplay_HandleMaterial

#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include "CDisplay.h"

union TexVal {
    int dw;
    struct { short lo; short hi; } w;
};

#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQ_Equipment.h"



// 0x004a28b0
void CDisplay::HandleMaterial(EQ_PC* self, short equipSlot, EQ_Equipment* oldItem, EQ_Equipment* newItem)
{
    TexVal oldTex;
    int oldMat;
    TexVal newTex;
    int newMat;

    if (equipSlot < 0x16 && self != 0 && (int)self->SpawnInfo != 0) {
        switch (equipSlot) {
        case 2:  equipSlot = 0; break;
        case 7:  equipSlot = 2; break;
        case 9:
        case 10: equipSlot = 3; break;
        case 12: equipSlot = 4; break;
        case 17: equipSlot = 1; break;
        case 18: equipSlot = 5; break;
        case 19: equipSlot = 6; break;
        default: return;
        }

        if (oldItem == 0) {
            oldTex.dw = 0;
            oldMat = 0;
        } else {
            oldTex.w.lo = oldItem->Material;
            oldMat = oldItem->Color;
        }

        if (newItem == 0) {
            newTex.dw = 0;
            newMat = 0;
        } else {
            newTex.w.lo = newItem->Material;
            newMat = newItem->Color;
        }

        if (equipSlot == 0) {
            char* sa;
            if (oldItem != 0 && (sa = oldItem->IDFile) != 0 && strlen(sa) > 2) {  // 0x005c69d0
                int va = atoi(oldItem->IDFile + 2);  // 0x005c67f6
                if (va >= 0xf0) {
                    oldTex.dw = va;
                }
            }
            char* sb;
            if (newItem != 0 && (sb = newItem->IDFile) != 0 && strlen(sb) > 2) {  // 0x005c69d0
                int vb = atoi(newItem->IDFile + 2);  // 0x005c67f6
                if (vb >= 0xf0) {
                    newTex.dw = vb;
                }
            }
        }

        if (newTex.w.lo != oldTex.w.lo || newMat != oldMat) {
            EQPlayer* pe = self->SpawnInfo;
            if (((char)(pe)->Texture != -1 || self->Unknown0CA3 != -1)
                && (char)(pe)->Type == 0) {
                self->Unknown0CA3 = -1;
                if (pe->LegalPlayerRace(-1) != 0) { // 0x0050bd9d
                    *(char*)&((EQPlayer*)(int)self->SpawnInfo)->Texture = -1;   // a signed-char store on purpose (measured): as Texture = 0xff or |= 0xff, through this chain or SpawnInfo directly, the code differs
                }
            }
            HandleMaterialEx((EQPlayer*)((int)self->SpawnInfo), equipSlot,
                               oldTex.dw, newTex.dw, oldMat, 0);
        }
    }
}
