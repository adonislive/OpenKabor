#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CDisplay.h"

// 0x004b150d CDisplay_TurnInfravisionEffectOn
// MMOBUGS's list (EQClasses.cpp:3634, right before TurnInfravisionEffectOff 0x004b1559, as here) names it; Mac's and PPC's
// strings have no name for it. Ours was SetPlayerConstantAmbient2. It sets InfravisionOn and gives every living player the
// infravision colour as constant ambient: the counterpart of TurnInfravisionEffectOff.

// 0x004b150d
int CDisplay::TurnInfravisionEffectOn() {
    EQPlayer* e = g_pEntityList;
    InfravisionOn = 1;
    while (e) {
        int bt = e->BodyType;
        if (bt != 8 && bt != BODYTYPE_UNDEAD && bt != BODYTYPE_CONSTRUCT && bt != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            SetPlayerConstantAmbient(e, (T3D_RGB*)&InfravisionRed);
        e = e->Next;
    }
    return 1;
}
