
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x0059e6f0 CXWndManager::GetKeyboardFlags (Mac, MMOBUGS EQClasses.h:5118 unsigned int GetKeyboardFlags() const, eqgame.h:260 0x59E6F0): the
// modifier keys held, as bits: 1 shift, 2 control, 4 alt, 8 right alt
#pragma optimize("t", on)
#include "CXWndManager.h"
unsigned int CXWndManager::GetKeyboardFlags() const {   // 0x0059e6f0
    unsigned int flags = 0;
    if (ShiftKeyState) flags = 1;
    if (ControlKeyState) flags |= 2;
    if (AltKeyState) flags |= 4;
    if (RightAltKeyState) flags |= 8;
    return flags;
}
#pragma optimize("", on)
