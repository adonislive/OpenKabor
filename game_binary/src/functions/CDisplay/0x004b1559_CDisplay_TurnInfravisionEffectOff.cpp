#include "EQPlayer.h"

// 0x004b1559 CDisplay_TurnInfravisionEffectOff

#include "CDisplay.h"

// Left on purpose: RGB_stub is T3D_RGB, the t3d colour SetPlayerConstantAmbient takes, built here as a 4-byte local
// (its bytes in the type's R, G, B order, as CDisplay.h's InfravisionRed / Green / Blue, plus a pad byte); no file of ours defines
// T3D_RGB (see the note in CDisplay.h).
#pragma pack(push, 1)
struct RGB_stub { char Red; char Green; char Blue; char pad; };
#pragma pack(pop)



// 0x004b1559
int CDisplay::TurnInfravisionEffectOff() {
    RGB_stub color;
    color.Blue = 0;
    color.Green = 0;
    color.Red = 0;
    EQPlayer* e = g_pEntityList;
    InfravisionOn = 0;
    while (e) {
        SetPlayerConstantAmbient(e, (T3D_RGB*)(&color));
        e = e->Next;
    }
    return 1;
}
