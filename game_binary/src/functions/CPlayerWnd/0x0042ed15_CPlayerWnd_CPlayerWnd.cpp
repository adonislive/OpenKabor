#include "CPlayerWnd.h"
// 0x0042ed15 CPlayerWnd_CPlayerWnd
// Twin: CExploreModeWnd_CExploreModeWnd (0x00419cbb) — same pattern + Style|=fld60|0x800


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0042ed15
CPlayerWnd::CPlayerWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("PlayerWindow"), -1, 0)   // 0x005fdf0c
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        int* item = (int*)GetChildItem(CXStr("PetHP"));   // 0x005fdf04
        Activated = 0;
        PetHP = (CXWnd*)item;
        ShowPetHP = 1;
        CreateLocalMenu();
        Init();   // 0x0042edb8
    }
}
