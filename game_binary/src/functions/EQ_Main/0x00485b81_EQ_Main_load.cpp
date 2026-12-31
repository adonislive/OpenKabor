// 0x00485b81 EQ_Main_load
// PPC's name (load__7EQ_MainFiP14T3D_tagOVERLAY); Mac has none. Ours: InitializeEQOverlay. It loads the overlay unless
// the new UI is on (EQ_Overlay::load 0x0046a1b6), then defines its images (DefineImages 0x00485ba1, slot 4). It hides
// EQ_Overlay::load inside EQ_Main, so this body calls that one through the cast. Caller: the constructor 0x0046bf09.
extern "C" unsigned char g_0x008092d8;
#include "EQ_Overlay.h"
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI
void EQ_Main::load(int a, int b)   // 0x00485b81
{
    if(!g_bNewUI) ((EQ_Overlay*)this)->load(1, 0); // 0x0046a1b6
    DefineImages();   // vtable[4]: 0x00485ba1
}
