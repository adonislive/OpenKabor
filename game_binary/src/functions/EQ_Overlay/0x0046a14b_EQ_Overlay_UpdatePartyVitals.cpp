
// 0x0046a14b EQ_Overlay_UpdatePartyVitals
// Our code's name, kept. Mac (__ZN10EQ_Overlay11drawPartialEP7tagRECTS1_i) and PPC (drawPartial__10EQ_OverlayFP7tagRECTP7tagRECTi)
// call it drawPartial, the 3-argument overload of drawPartial 0x0046a173. Declared as that overload it raises MainThread
// 0x005589d1's SEH scope-table name from $T5879 to $T5880 (link_facts/scope_tables.txt:3), and the build reads 0 of 4
// (built twice). It draws part of the overlay's own image while the overlay is active; nothing in it
// is about party vitals.
#include "EQ_Overlay.h"
#include "CDisplay.h"
void EQ_Overlay::UpdatePartyVitals(int a,int b,int c) {   // 0x0046a14b
    if(IsActive()) g_pDisplay->DrawOverlay(OverlayHandle,(tagRECT*)(a),(tagPOINT*)(b),1); } // 0x004a9b9b
