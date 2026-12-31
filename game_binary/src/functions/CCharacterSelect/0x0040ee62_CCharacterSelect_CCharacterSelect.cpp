#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0040ee62 CCharacterSelect_CCharacterSelect


extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "CXStr.h"

#include "CSidlScreenWnd.h"

#include "CCharacterSelect.h"
#include "CExploreModeWnd.h"
#include "CControlTemplate.h"

// 0x0040ee62 CCharacterSelect::CCharacterSelect
CCharacterSelect::CCharacterSelect(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CharacterSelectWindow"))   // 0x005fc53c
{
    ExploreModeWnd = 0;
    Activated = 0;
    Explore = 0;
    memset(CharButton, 0, sizeof(CharButton));
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        ExploreButton = (CXWnd*)GetChildItem(CXStr("Explore_Button"));   // 0x005fc52c
        RotateButton = (CXWnd*)GetChildItem(CXStr("Rotate_Button"));   // 0x005fc410
        EnterWorldButton = (CXWnd*)GetChildItem(CXStr("Enter_World_Button"));   // 0x005fc518
        DeleteButton = (CXWnd*)GetChildItem(CXStr("Delete_Button"));   // 0x005fc508
        QuitButton = (CXWnd*)GetChildItem(CXStr("Quit_Button"));   // 0x005fc4fc
        int i = 0;
        do {
            char buf[256];
            sprintf(buf, "Char%d_Button", i + 1);  // 0x005c5f6c; 0x005fc4ec
            CharButton[i] = (CXWnd*)GetChildItem(CXStr(buf));
            i++;
        } while (i < 8);
        EnableIniStorage(0, 0);
        Init();   // 0x0040f068
        ExploreModeWnd = new CExploreModeWnd(0);
    }
}
