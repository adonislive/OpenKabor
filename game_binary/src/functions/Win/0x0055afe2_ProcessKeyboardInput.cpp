#include "COptionsWnd.h"
extern int g_0x00799738; // _SHIFT shadow
extern int g_0x0079973c; // _CTRL shadow
extern int g_0x00799740; // _ALT shadow
extern int g_0x00799744; // LastKeyPressed
extern int g_0x00799748; // _2ndtoLastKeyPressed
extern int g_0x0080931c; // SHIFTisPressed
extern int g_0x00809320; // CTRLisPressed
extern int g_0x00809324; // CAPSLOCKisEnabled
extern int g_0x00809328; // NUMLOCKisEnabled
extern int g_0x0080932c; // ALTisPressed
#include "CXWndManager.h"
// 0x0055afe2 ProcessKeyboardInput
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e0;  // DirectInputDeviceKeyboard
extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" char g_0x0079856c;  // InChatMode

void __cdecl ProcessKeyDown(int scanCode);   // definer's C++ declaration; 0x00525b04
void __cdecl ProcessKeyUp(int keyCode);   // definer's C++ declaration; 0x0052462a

#include "CXWnd.h"
#include "CEditBaseWnd.h"
#include "EQMisc.h"   // g_bNewUI

int __cdecl ProcessKeyboardInput()   // 0x0055afe2
{
    char buffer[0x280];
    DWORD count;
    unsigned int i;

    char* kb = buffer;
    count = 0x20;
    IDirectInputDevice8A* obj = g_DI8Keyboard;   // 0x008092e0
    if (obj->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), (DIDEVICEOBJECTDATA*)kb, &count, 0) != DI_OK) {
        IDirectInputDevice8A* obj2 = g_DI8Keyboard;   // 0x008092e0
        if (FAILED(obj2->Acquire()))
            return 1;
    }

    for (i = 0; i < count; i++) {
        DIDEVICEOBJECTDATA* ev = (DIDEVICEOBJECTDATA*)buffer + i;
        unsigned int key = ev->dwOfs;
        if (ev->dwData & 0x80) {
            switch (key) {
            case DIK_LCONTROL: g_0x00809320 = 1; break;
            case DIK_LSHIFT: g_0x0080931c = 1; break;
            case DIK_RSHIFT: g_0x0080931c = 1; ev->dwOfs = DIK_LSHIFT; break;
            case DIK_LMENU: g_0x0080932c = 1; break;
            case DIK_RCONTROL: g_0x00809320 = 1; ev->dwOfs = DIK_LCONTROL; break;
            case DIK_RMENU: g_0x0080932c = 2; ev->dwOfs = DIK_LMENU; break;
            }
            g_0x00799738 = g_0x0080931c;
            g_0x0079973c = g_0x00809320;
            g_0x00799740 = g_0x0080932c;
            g_0x00799748 = g_0x00799744;
            g_0x00799744 = ev->dwOfs;
            if (g_bNewUI != 0) {
                char handled = 0;
                char hasFocus = 0;
                CXWnd* fw = g_pCXWndManager->GetFocusWnd(); // 0x00809db4; 0x005a07c0
                if (fw != 0 && fw->IsType(2) != 0 && fw->IsReallyVisible() != 0 // 0x00573c30 // 0x00571300
                    && ((CEditBaseWnd*)fw)->Editable != 0) {
                    handled = 1;
                    hasFocus = 1;
                }
                key = ev->dwOfs;
                if ((key == DIK_LEFT || key == DIK_RIGHT || key == DIK_UP || key == DIK_DOWN
                     || key == DIK_ESCAPE || key == DIK_DELETE) && g_0x0080931c == 0) {
                    handled = 0;
                }
                if (g_pOptionsWnd != 0 && g_pOptionsWnd->Activated != 0
                    && g_pOptionsWnd->KeyAssignmentRow != -1
                    && g_pOptionsWnd->KeyAssignmentColumn != -1) {
                    handled = 1;
                }
                if (g_pCXWndManager != 0) {   // 0x00809db4
                    g_pCXWndManager->HandleKeyboardMsg(key, 1); // 0x00809db4; 0x0059e780
                }
                if (hasFocus == 1 && (ev->dwOfs == DIK_RETURN || ev->dwOfs == DIK_NUMPADENTER)) {
                    handled = 1;
                }
                if (!handled || g_0x0079856c == 0) {
                    ProcessKeyDown(ev->dwOfs);   // 0x00525b04
                }
            } else {
                ProcessKeyDown(ev->dwOfs);   // 0x00525b04
            }
        } else {
            switch (key) {
            case DIK_LCONTROL: g_0x00809320 = 0; break;
            case DIK_LSHIFT: g_0x0080931c = 0; break;
            case DIK_RSHIFT: g_0x0080931c = 0; ev->dwOfs = DIK_LSHIFT; break;
            case DIK_LMENU: g_0x0080932c = 0; break;
            case DIK_CAPITAL: g_0x00809324 = (g_0x00809324 != 1); break;
            case DIK_NUMLOCK: g_0x00809328 = (g_0x00809328 != 1); break;
            case DIK_RCONTROL: g_0x00809320 = 0; ev->dwOfs = DIK_LCONTROL; break;
            case DIK_RMENU: g_0x0080932c = 0; ev->dwOfs = DIK_LMENU; break;
            }
            g_0x00799738 = g_0x0080931c;
            g_0x0079973c = g_0x00809320;
            g_0x00799740 = g_0x0080932c;
            if (g_bNewUI != 0) {
                ProcessKeyUp(ev->dwOfs);   // 0x0052462a
                if (g_pCXWndManager != 0) {   // 0x00809db4
                    g_pCXWndManager->HandleKeyboardMsg(ev->dwOfs, 0); // 0x00809db4; 0x0059e780
                }
            } else {
                ProcessKeyUp(ev->dwOfs);   // 0x0052462a
            }
        }
    }
    return count;
}
