// 0x00574ea0 CXWnd::HandleKeyboardMsg -- Mac HandleKeyboardMsg(unsigned int, unsigned int, bool), vtable slot 26:
// forwards to TranslateKeyboardMsg (slot 25), whose bool& out is this function's own key-down parameter.
// Was the stand-in stub_hkm::g_0x00574ea0(int, int, int) with a 26-slot local vtable (and a copied block of unused declarations).
#include "CXWnd.h"

#pragma optimize("gty", on)
int CXWnd::HandleKeyboardMsg(unsigned int msg, unsigned int flags, bool down)   // 0x00574ea0
{
    return TranslateKeyboardMsg(msg, flags, down, down);
}
#pragma optimize("s", on)
