extern "C" unsigned char g_0x00798734[];   // container of the data around 0x00798734

// 0x0044fdb4 EQ_ItemData_Activate
// Mac (__ZN11EQ_ItemData8ActivateEv) and PPC (Activate__11EQ_ItemDataFv) name it as our code does; the file was named
// EQ_ItemData_dtor_next, after its place behind the destructor.
// Use intermediate inner pointer to encourage ADD-then-small pattern
#include "EQ_Main.h"

#include "EQ_ItemData.h"
#include "EQMisc.h"   // g_ScreenMode
// 0x0044fdb4
void EQ_ItemData::Activate()   // 0x0044fdb4 (EQ_Overlay slot 1)
{
    if (Active != 0) return;
    RedrawWinOnClose = 0;
    if (g_ScreenMode == 2) {
        InitializeOverlayProperties_t* inner = &g_pEQMain->ItemDataWin;
        inner->Changed = 1;
        inner->Visible = 1;
        RedrawWinOnClose = 1;
    }
    Unknown09C = 0;
    Active = 1;
    (*(unsigned char*)((unsigned char*)&g_0x00798734 + 0x2)) = 1;   // was g_0x00798736, left by address on purpose: only written, never read in our code, so it has no name
}
