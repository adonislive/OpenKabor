#include <string.h>  // strlen, strcat (the real C runtime header)
#include "dinput.h"   // the DIK_ scan codes
extern int g_0x0063d3b4; // FontArial15
// 0x0046a5df renderKeyBindingText
// __cdecl, EQ class (TU EQ_Overlay.cpp). switch(scanCode) monster + modifier prefix.

#include "EQ_TextO.h"

#include "EQ_Main.h"
#include "EQMisc.h"   // g_PrimaryKeyMap, g_AlternateKeyMap
extern "C" int g_0x007cd84c[];   // ptr_PrimaryKeyMap
extern "C" int g_0x007cdc4c[];   // ptr_AlternateKeyMap

int __cdecl GetKeyCharacter(int scanCode);   // definer's C++ declaration; 0x00524f80


void __cdecl renderKeyBindingText(int slotIndex, int keyBindIndex, int isAlternateBinding)   // 0x0046a5df
{
    char keyBindText[128];
    int* xp = (int*)(keyBindText + 128);
    int scanCode;
    int yPos;
    char shift, ctrl, alt;
    int uiPosition = slotIndex + g_pEQMain->CurrentScreen * 600;   // the flat [screen][slot] index; the yPos reads use ScreenRects[0][uiPosition] on purpose: ScreenRects[CurrentScreen][slotIndex] there gives 0 of 4 (measured)
    ((int*)keyBindText)[32] = g_pEQMain->ScreenRects[g_pEQMain->CurrentScreen][slotIndex][0] + 8;

    unsigned int keyMapValue;
    if (isAlternateBinding == 0) {
        if ((keyMapValue = g_PrimaryKeyMap[keyBindIndex]) != 0xffffffff) {   // 0x007cd84c
            scanCode = keyMapValue & 0xff;
            yPos = g_pEQMain->ScreenRects[0][uiPosition][1] - 1;
        } else {
            yPos = g_pEQMain->ScreenRects[0][uiPosition][1] - 1;
            g_pTextO->WriteTextHD("NOKEY", (*xp), yPos, 7, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c; 0x00600ce0
            return;
        }
    } else {
        if ((keyMapValue = g_AlternateKeyMap[keyBindIndex]) != 0xffffffff) {   // 0x007cdc4c
            scanCode = keyMapValue & 0xff;
            yPos = g_pEQMain->ScreenRects[0][uiPosition][1] + 0xd;
        } else {
            yPos = g_pEQMain->ScreenRects[0][uiPosition][1] + 0xd;
            g_pTextO->WriteTextHD("NOKEY", (*xp), yPos, 7, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c; 0x00600ce0
            return;
        }
    }

    shift = (char)((keyMapValue >> 28) & 1);
    ctrl  = (char)((keyMapValue >> 29) & 1);
    alt   = (char)((keyMapValue >> 30) & 1);
    if (scanCode == 0)
        return;

    {
    int keyCharacter = GetKeyCharacter(scanCode);   // 0x00524f80
    keyBindText[0] = '\0';

    if (shift && ctrl && alt)      strcat(keyBindText, "ShCtlAlt ");  // 0x005c63d0; 0x00600e90
    else if (shift && ctrl)        strcat(keyBindText, "ShCtl ");  // 0x005c63d0; 0x00600e88
    else if (shift && alt)         strcat(keyBindText, "ShAlt ");  // 0x005c63d0; 0x00600e80
    else if (ctrl && alt)          strcat(keyBindText, "CtlAlt ");  // 0x005c63d0; 0x00600e78
    else if (shift)                strcat(keyBindText, "Shift ");  // 0x005c63d0; 0x00600e70
    else if (ctrl)                 strcat(keyBindText, "Ctrl ");  // 0x005c63d0; 0x00600e68
    else if (alt)                  strcat(keyBindText, "Alt ");  // 0x005c63d0; 0x00600e60

    if (keyCharacter == 0 || scanCode == DIK_SPACE) {
        switch (scanCode) {
        case DIK_BACK:  strcat(keyBindText, "BACKSPACE"); break;  // 0x005c63d0; 0x00600e30
        case DIK_TAB:  strcat(keyBindText, "TAB"); break;  // 0x005c63d0; 0x00600e3c
        case DIK_LCONTROL: strcat(keyBindText, "LCTRL"); break;  // 0x005c63d0; 0x00600e40
        case DIK_GRAVE: strcat(keyBindText, "TILDE"); break;  // 0x005c63d0; 0x00600e48
        case DIK_LSHIFT: strcat(keyBindText, "LSHIFT"); break;  // 0x005c63d0; 0x00600e50
        case DIK_RSHIFT: strcat(keyBindText, "RSHIFT"); break;  // 0x005c63d0; 0x00600e58
        case DIK_MULTIPLY: strcat(keyBindText, "NPAD *"); break;  // 0x005c63d0; 0x00600e28
        case DIK_LMENU: strcat(keyBindText, "LALT"); break;  // 0x005c63d0; 0x00600e00
        case DIK_SPACE: strcat(keyBindText, "SPACE"); break;  // 0x005c63d0; 0x00600e08
        case DIK_CAPITAL: strcat(keyBindText, "CAPSLOCK"); break;  // 0x005c63d0; 0x00600e10
        case DIK_F1: strcat(keyBindText, "F1"); break;  // 0x005c63d0; 0x00600e1c
        case DIK_F2: strcat(keyBindText, "F2"); break;  // 0x005c63d0; 0x00600e20
        case DIK_F3: strcat(keyBindText, "F3"); break;  // 0x005c63d0; 0x00600e24
        case DIK_F4: strcat(keyBindText, "F4"); break;  // 0x005c63d0; 0x00600dfc
        case DIK_F5: strcat(keyBindText, "F5"); break;  // 0x005c63d0; 0x00600df8
        case DIK_F6: strcat(keyBindText, "F6"); break;  // 0x005c63d0; 0x00600df4
        case DIK_F7: strcat(keyBindText, "F7"); break;  // 0x005c63d0; 0x00600df0
        case DIK_F8: strcat(keyBindText, "F8"); break;  // 0x005c63d0; 0x00600dec
        case DIK_F9: strcat(keyBindText, "F9"); break;  // 0x005c63d0; 0x00600de8
        case DIK_F10: strcat(keyBindText, "F10"); break;  // 0x005c63d0; 0x00600de4
        case DIK_NUMLOCK: strcat(keyBindText, "NUMLOCK"); break;  // 0x005c63d0; 0x00600ddc
        case DIK_NUMPAD4: strcat(keyBindText, "NPAD 4"); break;  // 0x005c63d0; 0x00600dd4
        case DIK_NUMPAD7: strcat(keyBindText, "NPAD 7"); break;  // 0x005c63d0; 0x00600dcc
        case DIK_NUMPAD8: strcat(keyBindText, "NPAD 8"); break;  // 0x005c63d0; 0x00600dc4
        case DIK_NUMPAD9: strcat(keyBindText, "NPAD 9"); break;  // 0x005c63d0; 0x00600dbc
        case DIK_SUBTRACT: strcat(keyBindText, "NPAD -"); break;  // 0x005c63d0; 0x00600db4
        case DIK_NUMPAD5: strcat(keyBindText, "NPAD 5"); break;  // 0x005c63d0; 0x00600dac
        case DIK_NUMPAD6: strcat(keyBindText, "NPAD 6"); break;  // 0x005c63d0; 0x00600d8c
        case DIK_ADD: strcat(keyBindText, "NPAD +"); break;  // 0x005c63d0; 0x00600d94
        case DIK_NUMPAD1: strcat(keyBindText, "NPAD 1"); break;  // 0x005c63d0; 0x00600d9c
        case DIK_NUMPAD2: strcat(keyBindText, "NPAD 2"); break;  // 0x005c63d0; 0x00600da4
        case DIK_NUMPAD3: strcat(keyBindText, "NPAD 3"); break;  // 0x005c63d0; 0x00600d84
        case DIK_NUMPAD0: strcat(keyBindText, "NPAD 0"); break;  // 0x005c63d0; 0x00600d6c
        case DIK_DECIMAL: strcat(keyBindText, "NPAD ."); break;  // 0x005c63d0; 0x00600d74
        case DIK_F11: strcat(keyBindText, "F11"); break;  // 0x005c63d0; 0x00600d7c
        case DIK_F12: strcat(keyBindText, "F12"); break;  // 0x005c63d0; 0x00600d80
        case DIK_NUMPADENTER: strcat(keyBindText, "NPADENTER"); break;  // 0x005c63d0; 0x00600d60
        case DIK_RCONTROL: strcat(keyBindText, "RCTRL"); break;  // 0x005c63d0; 0x00600d40
        case DIK_DIVIDE: strcat(keyBindText, "NPAD /"); break;  // 0x005c63d0; 0x00600d48
        case DIK_RMENU: strcat(keyBindText, "RALT"); break;  // 0x005c63d0; 0x00600d50
        case DIK_PAUSE: strcat(keyBindText, "PAUSE"); break;  // 0x005c63d0; 0x00600d58
        case DIK_HOME: strcat(keyBindText, "HOME"); break;  // 0x005c63d0; 0x00600d38
        case DIK_UP: strcat(keyBindText, "UP"); break;  // 0x005c63d0; 0x00600d24
        case DIK_PRIOR: strcat(keyBindText, "PGUP"); break;  // 0x005c63d0; 0x00600d28
        case DIK_LEFT: strcat(keyBindText, "LEFT"); break;  // 0x005c63d0; 0x00600d30
        case DIK_RIGHT: strcat(keyBindText, "RIGHT"); break;  // 0x005c63d0; 0x00600d1c
        case DIK_END: strcat(keyBindText, "END"); break;  // 0x005c63d0; 0x00600ce8
        case DIK_DOWN: strcat(keyBindText, "DOWN"); break;  // 0x005c63d0; 0x00600cec
        case DIK_NEXT: strcat(keyBindText, "PGDOWN"); break;  // 0x005c63d0; 0x00600cf4
        case DIK_INSERT: strcat(keyBindText, "INSERT"); break;  // 0x005c63d0; 0x00600cfc
        case DIK_DELETE: strcat(keyBindText, "DELETE"); break;  // 0x005c63d0; 0x00600d04
        case DIK_LWIN: strcat(keyBindText, "LWIN"); break;  // 0x005c63d0; 0x00600d0c
        case DIK_RWIN: strcat(keyBindText, "RWIN"); break;  // 0x005c63d0; 0x00600d14
        }
        g_pTextO->WriteTextHD(keyBindText, (*xp), yPos, 7, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
    } else {
        keyBindText[strlen(keyBindText) + 1] = '\0';  // 0x005c69d0
        keyBindText[strlen(keyBindText)] = (char)keyCharacter;  // 0x005c69d0
        g_pTextO->WriteTextHD(keyBindText, (*xp), yPos, 7, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
    }
    }
}
