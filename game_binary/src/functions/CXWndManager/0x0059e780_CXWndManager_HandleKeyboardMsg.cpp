#include "CXWnd.h"
#include "dinput.h"   // the DIK_ scan codes
// 0x0059e780 CXWndManager::HandleKeyboardMsg (Mac, MMOBUGS EQClasses.h:5093 int HandleKeyboardMsg(unsigned int, bool), eqgame.h:261 0x59E780):
// keeps the shift, control, alt and caps-lock states and the key and its time (for the repeat), and passes the key to the focus
// window, then to its parent when the window does not take it
// Source shape: ret is set to -1 at the start and to 0 on the way out (two definitions), so it is kept in memory, as in eqgame

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);   // 0x005e3118 GetTickCount IAT

static void noop() {}


// Source shape: the pad below is compiled before HandleKeyboardMsg 0x0059e780. As the file's first function, it would copy its
// 21-byte SEH epilogue to every return; after another function it jumps to one, as eqgame's does.
extern "C" void g_ctx_pad_CXWndManager_HandleKeyboardMsg(void) { }   // 0x0059e780; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#include "ArrayClass2.h"   // the real ArrayClass2<int>
#pragma optimize("t", on)

#include "CXWndManager.h"

int CXWndManager::HandleKeyboardMsg(unsigned int keyCode, bool isKeyPressed)   // 0x0059e780
{
    int ret = -1;
    bool flag = false;

    int savedState = CursorMode;
    if (savedState != 0 && savedState != 0x14)
        return 0;

    switch (keyCode) {
    case DIK_LSHIFT:
    case DIK_RSHIFT:
        ShiftKeyState = (char)isKeyPressed;
        flag = true;
        break;
    case DIK_LCONTROL:
    case DIK_RCONTROL:
        ControlKeyState = (char)isKeyPressed;
        flag = true;
        break;
    case DIK_RMENU:
        RightAltKeyState = (char)isKeyPressed;
        flag = true;
        break;
    case DIK_LMENU:
        AltKeyState = (char)isKeyPressed;
        flag = true;
        break;
    case DIK_CAPITAL:
        if (isKeyPressed)
            CapsLockState = (CapsLockState == 0);
        flag = true;
        break;
    }

    if (isKeyPressed) {
        LastKeyCode = keyCode;
        LastKeyTime = GetTickCount(); // 0x005e3118
        KeyRepeatCount = 1;
        if (!flag)
            CursorMode = 0x14;
    } else if (savedState == 0x14) {
        CursorMode = 0;
    }

    if (FocusWnd) {
        int result = FocusWnd->HandleKeyboardMsg(keyCode, GetKeyboardFlags(), isKeyPressed);
        if (result != 0) {
            CXWnd* parent = FocusWnd->ParentWnd;
            if (parent != 0)
                result = parent->HandleKeyboardMsg(keyCode, GetKeyboardFlags(), isKeyPressed);
            if (result < 0)
                goto done;
        }
    } else {
        ArrayClass2<int> temp(0x20);   // the real ArrayClass2<int> (ArrayClass2.h) -- its dtor copy is the binary's 0x00580b70
        if (temp.PageCount)
            noop();
    }
    ret = 0;
done:
    return ret;
}

// the file ends under "t", so the ~ArrayClass2<int> copy instantiated at its end takes the binary's form (0x00580b70)
