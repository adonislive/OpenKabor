// 0x0052505a writeKeyMapToIni
// Mac __Z17_writeKeyMapToIniiii, PPC _writeKeyMapToIni__Fiii, spelled without their leading _, as readKeyMapFromIni 0x00525520 is (with
// it the file would have __); ours was _writeKeyMapToIni (C name __writeKeyMapToIni).

#include <string.h>  // strcpy, strlen, strcat (the real C runtime header)
#include "dinput.h"   // the DIK_ scan codes



int __cdecl GetKeyCharacter(int scanCode);   // definer's C++ declaration; 0x00524f80
extern char* g_0x00611220[]; // BindList

#pragma optimize("y", off)

extern "C" int writeKeyMapToIni(int keyIndex, int keyCode, int alternate)   // 0x0052505a
{
    char iniKey[256];
    char iniValue[256];
    int keyChar;

    strcpy(iniKey, "KEYMAP_");  // 0x005c63c0; 0x00611fdc
    strcat(iniKey, g_0x00611220[keyIndex]);  // 0x005c63d0
    if (alternate == 1)
        strcat(iniKey, "_2");  // 0x005c63d0; 0x00611fd8
    iniValue[0] = 0;
    if (keyCode == -1) {
        strcpy(iniValue, "NOKEY");  // 0x005c63c0; 0x00600ce0
    } else {
        if (keyCode & 0x10000000)
            strcat(iniValue, "SHIFT+");  // 0x005c63d0; 0x00611fd0
        if (keyCode & 0x20000000)
            strcat(iniValue, "CONTROL+");  // 0x005c63d0; 0x00611fc4
        if (keyCode & 0x40000000)
            strcat(iniValue, "ALT+");  // 0x005c63d0; 0x00611fbc
        keyCode &= 0xff;
        keyChar = GetKeyCharacter(keyCode);   // 0x00524f80
        if (keyChar != 0 && keyCode != DIK_SPACE) {
            iniValue[strlen(iniValue) + 1] = 0;  // 0x005c69d0
            iniValue[strlen(iniValue)] = (char)keyChar;  // 0x005c69d0
        } else {
            switch (keyCode) {
                case DIK_BACK: strcat(iniValue, "BACKSPACE"); break;  // 0x005c63d0; 0x00600e30
                case DIK_TAB: strcat(iniValue, "TAB"); break;  // 0x005c63d0; 0x00600e3c
                case DIK_LCONTROL: strcat(iniValue, "LCONTROL"); break;  // 0x005c63d0; 0x006118ac
                case DIK_GRAVE: strcat(iniValue, "TILDE"); break;  // 0x005c63d0; 0x00600e48
                case DIK_LSHIFT: strcat(iniValue, "LSHIFT"); break;  // 0x005c63d0; 0x00600e50
                case DIK_RSHIFT: strcat(iniValue, "RSHIFT"); break;  // 0x005c63d0; 0x00600e58
                case DIK_MULTIPLY: strcat(iniValue, "NUMPAD*"); break;  // 0x005c63d0; 0x006118d8
                case DIK_LMENU: strcat(iniValue, "LALT"); break;  // 0x005c63d0; 0x00600e00
                case DIK_SPACE: strcat(iniValue, "SPACE"); break;  // 0x005c63d0; 0x00600e08
                case DIK_CAPITAL: strcat(iniValue, "CAPSLOCK"); break;  // 0x005c63d0; 0x00600e10
                case DIK_F1: strcat(iniValue, "F1"); break;  // 0x005c63d0; 0x00600e1c
                case DIK_F2: strcat(iniValue, "F2"); break;  // 0x005c63d0; 0x00600e20
                case DIK_F3: strcat(iniValue, "F3"); break;  // 0x005c63d0; 0x00600e24
                case DIK_F4: strcat(iniValue, "F4"); break;  // 0x005c63d0; 0x00600dfc
                case DIK_F5: strcat(iniValue, "F5"); break;  // 0x005c63d0; 0x00600df8
                case DIK_F6: strcat(iniValue, "F6"); break;  // 0x005c63d0; 0x00600df4
                case DIK_F7: strcat(iniValue, "F7"); break;  // 0x005c63d0; 0x00600df0
                case DIK_F8: strcat(iniValue, "F8"); break;  // 0x005c63d0; 0x00600dec
                case DIK_F9: strcat(iniValue, "F9"); break;  // 0x005c63d0; 0x00600de8
                case DIK_F10: strcat(iniValue, "F10"); break;  // 0x005c63d0; 0x00600de4
                case DIK_NUMLOCK: strcat(iniValue, "NUMLOCK"); break;  // 0x005c63d0; 0x00600ddc
                case DIK_NUMPAD4: strcat(iniValue, "NUMPAD4"); break;  // 0x005c63d0; 0x00611908
                case DIK_NUMPAD7: strcat(iniValue, "NUMPAD7"); break;  // 0x005c63d0; 0x006118f0
                case DIK_NUMPAD8: strcat(iniValue, "NUMPAD8"); break;  // 0x005c63d0; 0x006118e8
                case DIK_NUMPAD9: strcat(iniValue, "NUMPAD9"); break;  // 0x005c63d0; 0x006118e0
                case DIK_SUBTRACT: strcat(iniValue, "NUMPAD-"); break;  // 0x005c63d0; 0x006118c8
                case DIK_NUMPAD5: strcat(iniValue, "NUMPAD5"); break;  // 0x005c63d0; 0x00611900
                case DIK_NUMPAD6: strcat(iniValue, "NUMPAD6"); break;  // 0x005c63d0; 0x006118f8
                case DIK_ADD: strcat(iniValue, "NUMPAD+"); break;  // 0x005c63d0; 0x006118d0
                case DIK_NUMPAD1: strcat(iniValue, "NUMPAD1"); break;  // 0x005c63d0; 0x00611920
                case DIK_NUMPAD2: strcat(iniValue, "NUMPAD2"); break;  // 0x005c63d0; 0x00611918
                case DIK_NUMPAD3: strcat(iniValue, "NUMPAD3"); break;  // 0x005c63d0; 0x00611910
                case DIK_NUMPAD0: strcat(iniValue, "NUMPAD0"); break;  // 0x005c63d0; 0x00611928
                case DIK_DECIMAL: strcat(iniValue, "NUMPAD."); break;  // 0x005c63d0; 0x006118c0
                case DIK_F11: strcat(iniValue, "F11"); break;  // 0x005c63d0; 0x00600d7c
                case DIK_F12: strcat(iniValue, "F12"); break;  // 0x005c63d0; 0x00600d80
                case DIK_NUMPADENTER: strcat(iniValue, "NPADENTER"); break;  // 0x005c63d0; 0x00600d60
                case DIK_RCONTROL: strcat(iniValue, "RCONTROL"); break;  // 0x005c63d0; 0x006118a0
                case DIK_DIVIDE: strcat(iniValue, "NUMPAD/"); break;  // 0x005c63d0; 0x006118b8
                case DIK_RMENU: strcat(iniValue, "RALT"); break;  // 0x005c63d0; 0x00600d50
                case DIK_PAUSE: strcat(iniValue, "PAUSE"); break;  // 0x005c63d0; 0x00600d58
                case DIK_HOME: strcat(iniValue, "HOME"); break;  // 0x005c63d0; 0x00600d38
                case DIK_UP: strcat(iniValue, "UP"); break;  // 0x005c63d0; 0x00600d24
                case DIK_PRIOR: strcat(iniValue, "PGUP"); break;  // 0x005c63d0; 0x00600d28
                case DIK_LEFT: strcat(iniValue, "LEFT"); break;  // 0x005c63d0; 0x00600d30
                case DIK_RIGHT: strcat(iniValue, "RIGHT"); break;  // 0x005c63d0; 0x00600d1c
                case DIK_END: strcat(iniValue, "END"); break;  // 0x005c63d0; 0x00600ce8
                case DIK_DOWN: strcat(iniValue, "DOWN"); break;  // 0x005c63d0; 0x00600cec
                case DIK_NEXT: strcat(iniValue, "PGDOWN"); break;  // 0x005c63d0; 0x00600cf4
                case DIK_INSERT: strcat(iniValue, "INSERT"); break;  // 0x005c63d0; 0x00600cfc
                case DIK_DELETE: strcat(iniValue, "DELETE"); break;  // 0x005c63d0; 0x00600d04
                case DIK_LWIN: strcat(iniValue, "LWIN"); break;  // 0x005c63d0; 0x00600d0c
                case DIK_RWIN: strcat(iniValue, "RWIN"); break;  // 0x005c63d0; 0x00600d14
            }
        }
    }
    return WritePrivateProfileStringA("KeyMaps", iniKey, iniValue, ".\\eqclient.ini");  // 0x005e3224; 0x00611fb4; 0x005fb6d8
}
