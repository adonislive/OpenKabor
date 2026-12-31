
// 0x00498ab7 EQ_HSlider2_Deactivate
#include "EQ_Main.h"
#include "EQ_HSlider2.h"   // the real class (includes EQ_Overlay.h)
void EQ_HSlider2::Deactivate() {   // 0x00498ab7
    EQ_Main* v = g_pEQMain;
    if(v) v->NeedsRedraw = 1;
    Unknown1D8 = 0; HouseBankMove = 0; HouseBankSlot = 0;
    EQ_Overlay::Deactivate(); // 0x0046a4f9
}
