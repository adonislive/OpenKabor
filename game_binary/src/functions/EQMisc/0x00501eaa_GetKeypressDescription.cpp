#include <ctype.h>  // toupper (the real C runtime header)
#include "dinput.h"   // the DIK_ scan codes
// 0x00501eaa GetKeypressDescription
// __cdecl returning CXStr by value (copy-into-sret + destruct, SEH __EH_prolog)
// hidden ret slot [EBP+8] + int keycode [EBP+0xc]

#include "Interlocked.h"


int __cdecl GetKeyCharacter(int scanCode);   // definer's C++ declaration; 0x00524f80

#include "CXStr.h"

CXStr __cdecl GetKeypressDescription(int keycode)   // 0x00501eaa
{
    CXStr str;
    unsigned int code = (unsigned int)keycode;
    char shift = 0;
    char ctrl = 0;
    char alt = 0;
    int scanCode = 0;

    if (code != 0xffffffff) {
        scanCode = code & 0xff;
        shift = (char)((code >> 0x1c) & 1);
        ctrl  = (char)((code >> 0x1d) & 1);
        alt   = (char)((code >> 0x1e) & 1);
    } else {
        ((CXStr*)(&str))->operator=("-------"); // 0x00576190; 0x0060e380
    }

    if (scanCode == 0)
        goto finalize;

    {
    if (shift && ctrl && alt)      ((CXStr*)(&str))->operator=("ShCtlAlt "); // 0x00576190; 0x00600e90
    else if (shift && ctrl)        ((CXStr*)(&str))->operator=("ShCtl "); // 0x00576190; 0x00600e88
    else if (shift && alt)         ((CXStr*)(&str))->operator=("ShAlt "); // 0x00576190; 0x00600e80
    else if (ctrl && alt)          ((CXStr*)(&str))->operator=("CtlAlt "); // 0x00576190; 0x00600e78
    else if (shift)                ((CXStr*)(&str))->operator=("Shift "); // 0x00576190; 0x00600e70
    else if (ctrl)                 ((CXStr*)(&str))->operator=("Ctrl "); // 0x00576190; 0x00600e68
    else if (alt)                  ((CXStr*)(&str))->operator=("Alt "); // 0x00576190; 0x00600e60

    char c = GetKeyCharacter(scanCode);   // 0x00524f80
    if (c != 0) {
        ((CXStr*)(&str))->operator+=((char)toupper(c));  // 0x005c950e; 0x00577430
    } else {
        switch (scanCode) {
            case DIK_BACK: ((CXStr*)(&str))->operator+=("BACKSPACE"); break; // 0x00577310; 0x00600e30
            case DIK_TAB: ((CXStr*)(&str))->operator+=("TAB"); break; // 0x00577310; 0x00600e3c
            case DIK_LCONTROL: ((CXStr*)(&str))->operator+=("LCTRL"); break; // 0x00577310; 0x00600e40
            case DIK_GRAVE: ((CXStr*)(&str))->operator+=("TILDE"); break; // 0x00577310; 0x00600e48
            case DIK_LSHIFT: ((CXStr*)(&str))->operator+=("LSHIFT"); break; // 0x00577310; 0x00600e50
            case DIK_RSHIFT: ((CXStr*)(&str))->operator+=("RSHIFT"); break; // 0x00577310; 0x00600e58
            case DIK_MULTIPLY: ((CXStr*)(&str))->operator+=("NPAD *"); break; // 0x00577310; 0x00600e28
            case DIK_LMENU: ((CXStr*)(&str))->operator+=("LALT"); break; // 0x00577310; 0x00600e00
            case DIK_SPACE: ((CXStr*)(&str))->operator+=("SPACE"); break; // 0x00577310; 0x00600e08
            case DIK_CAPITAL: ((CXStr*)(&str))->operator+=("CAPSLOCK"); break; // 0x00577310; 0x00600e10
            case DIK_F1: ((CXStr*)(&str))->operator+=("F1"); break; // 0x00577310; 0x00600e1c
            case DIK_F2: ((CXStr*)(&str))->operator+=("F2"); break; // 0x00577310; 0x00600e20
            case DIK_F3: ((CXStr*)(&str))->operator+=("F3"); break; // 0x00577310; 0x00600e24
            case DIK_F4: ((CXStr*)(&str))->operator+=("F4"); break; // 0x00577310; 0x00600dfc
            case DIK_F5: ((CXStr*)(&str))->operator+=("F5"); break; // 0x00577310; 0x00600df8
            case DIK_F6: ((CXStr*)(&str))->operator+=("F6"); break; // 0x00577310; 0x00600df4
            case DIK_F7: ((CXStr*)(&str))->operator+=("F7"); break; // 0x00577310; 0x00600df0
            case DIK_F8: ((CXStr*)(&str))->operator+=("F8"); break; // 0x00577310; 0x00600dec
            case DIK_F9: ((CXStr*)(&str))->operator+=("F9"); break; // 0x00577310; 0x00600de8
            case DIK_F10: ((CXStr*)(&str))->operator+=("F10"); break; // 0x00577310; 0x00600de4
            case DIK_NUMLOCK: ((CXStr*)(&str))->operator+=("NUMLOCK"); break; // 0x00577310; 0x00600ddc
            case DIK_NUMPAD4: ((CXStr*)(&str))->operator+=("NPAD 4"); break; // 0x00577310; 0x00600dd4
            case DIK_NUMPAD7: ((CXStr*)(&str))->operator+=("NPAD 7"); break; // 0x00577310; 0x00600dcc
            case DIK_NUMPAD8: ((CXStr*)(&str))->operator+=("NPAD 8"); break; // 0x00577310; 0x00600dc4
            case DIK_NUMPAD9: ((CXStr*)(&str))->operator+=("NPAD 9"); break; // 0x00577310; 0x00600dbc
            case DIK_SUBTRACT: ((CXStr*)(&str))->operator+=("NPAD -"); break; // 0x00577310; 0x00600db4
            case DIK_NUMPAD5: ((CXStr*)(&str))->operator+=("NPAD 5"); break; // 0x00577310; 0x00600dac
            case DIK_NUMPAD6: ((CXStr*)(&str))->operator+=("NPAD 6"); break; // 0x00577310; 0x00600d8c
            case DIK_ADD: ((CXStr*)(&str))->operator+=("NPAD +"); break; // 0x00577310; 0x00600d94
            case DIK_NUMPAD1: ((CXStr*)(&str))->operator+=("NPAD 1"); break; // 0x00577310; 0x00600d9c
            case DIK_NUMPAD2: ((CXStr*)(&str))->operator+=("NPAD 2"); break; // 0x00577310; 0x00600da4
            case DIK_NUMPAD3: ((CXStr*)(&str))->operator+=("NPAD 3"); break; // 0x00577310; 0x00600d84
            case DIK_NUMPAD0: ((CXStr*)(&str))->operator+=("NPAD 0"); break; // 0x00577310; 0x00600d6c
            case DIK_DECIMAL: ((CXStr*)(&str))->operator+=("NPAD ."); break; // 0x00577310; 0x00600d74
            case DIK_F11: ((CXStr*)(&str))->operator+=("F11"); break; // 0x00577310; 0x00600d7c
            case DIK_F12: ((CXStr*)(&str))->operator+=("F12"); break; // 0x00577310; 0x00600d80
            case DIK_NUMPADENTER: ((CXStr*)(&str))->operator+=("NPADENTER"); break; // 0x00577310; 0x00600d60
            case DIK_RCONTROL: ((CXStr*)(&str))->operator+=("RCTRL"); break; // 0x00577310; 0x00600d40
            case DIK_DIVIDE: ((CXStr*)(&str))->operator+=("NPAD /"); break; // 0x00577310; 0x00600d48
            case DIK_RMENU: ((CXStr*)(&str))->operator+=("RALT"); break; // 0x00577310; 0x00600d50
            case DIK_PAUSE: ((CXStr*)(&str))->operator+=("PAUSE"); break; // 0x00577310; 0x00600d58
            case DIK_HOME: ((CXStr*)(&str))->operator+=("HOME"); break; // 0x00577310; 0x00600d38
            case DIK_UP: ((CXStr*)(&str))->operator+=("UP"); break; // 0x00577310; 0x00600d24
            case DIK_PRIOR: ((CXStr*)(&str))->operator+=("PGUP"); break; // 0x00577310; 0x00600d28
            case DIK_LEFT: ((CXStr*)(&str))->operator+=("LEFT"); break; // 0x00577310; 0x00600d30
            case DIK_RIGHT: ((CXStr*)(&str))->operator+=("RIGHT"); break; // 0x00577310; 0x00600d1c
            case DIK_END: ((CXStr*)(&str))->operator+=("END"); break; // 0x00577310; 0x00600ce8
            case DIK_DOWN: ((CXStr*)(&str))->operator+=("DOWN"); break; // 0x00577310; 0x00600cec
            case DIK_NEXT: ((CXStr*)(&str))->operator+=("PGDOWN"); break; // 0x00577310; 0x00600cf4
            case DIK_INSERT: ((CXStr*)(&str))->operator+=("INSERT"); break; // 0x00577310; 0x00600cfc
            case DIK_DELETE: ((CXStr*)(&str))->operator+=("DELETE"); break; // 0x00577310; 0x00600d04
            case DIK_LWIN: ((CXStr*)(&str))->operator+=("LWIN"); break; // 0x00577310; 0x00600d0c
            case DIK_RWIN: ((CXStr*)(&str))->operator+=("RWIN"); break; // 0x00577310; 0x00600d14
        }
    }
    }

finalize:
    return str;
}
