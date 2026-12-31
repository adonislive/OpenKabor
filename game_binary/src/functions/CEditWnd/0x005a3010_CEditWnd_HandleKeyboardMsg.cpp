extern "C" unsigned char g_0x00809ff0[];   // container of the data around 0x00809ff0
#include "CEditWnd.h"
#include "dinput.h"   // the DIK_ scan codes
// 0x005a3010 CEditWnd::HandleKeyboardMsg (Mac, MMOBUGS; Zeal hooks it as EditWndHandleKey)

extern "C" {
    extern char g_0x0062ffe0;   // EmptyStringValue
}

#pragma optimize("t", on)

#include "CXStr.h"

#include "CXPoint.h"
// (local struct CXRect: now CXRect.h)

#include "CDIMap.h"   // CEditWnd::m_mapKeys's class (CDIMap::DIMapLookupChar 0x005c36d0)

// 0x005a3010 (the real virtual, so the vtable slot reaches it)
int CEditWnd::HandleKeyboardMsg(unsigned int keyCode, unsigned int flags, bool keyDown)   // 0x005a3010
{
    if (!Editable) return 0;

    int  retVal = -1;
    char consumed = 0;
    bool bAlt   = (flags >> 2) & 1;
    bool bCtrl  = (flags >> 3) & 1;
    bool bShift = flags & 1;
    int  result;
    short charCode;
    int  idx;
    int  el;
    int  inv;
    int* p;
    int* q;
    int* rp;
    char* pc;

    if (bAlt)
        return CXWnd::HandleKeyboardMsg(keyCode, flags, keyDown); // 0x00574ea0

    pc = (char*)&flags + 4;

    switch (keyCode) {
    case DIK_1: case DIK_2: case DIK_3: case DIK_4: case DIK_5: case DIK_6: case DIK_7: case DIK_8:
    case DIK_9: case DIK_0: case DIK_MINUS: case DIK_EQUALS:
    case DIK_Q: case DIK_W: case DIK_E: case DIK_R: case DIK_T: case DIK_Y:
    case DIK_U: case DIK_I: case DIK_O: case DIK_P: case DIK_LBRACKET: case DIK_RBRACKET:
    case DIK_A: case DIK_S: case DIK_D: case DIK_F: case DIK_G: case DIK_H:
    case DIK_J: case DIK_K: case DIK_L: case DIK_SEMICOLON: case DIK_APOSTROPHE: case DIK_GRAVE:
    case DIK_BACKSLASH: case DIK_Z: case DIK_X: case DIK_C: case DIK_V: case DIK_B:
    case DIK_N: case DIK_M: case DIK_COMMA: case DIK_PERIOD: case DIK_SLASH:
        consumed = 1;
        // Left on purpose: 0x00809ff1 is a one-byte static object (an empty class) with no symbol of its own, byte 1 of the zero-fill g_0x00809ff0 (CComboWnd_data.cpp); byte 0 is its one-time guard. Its initializer 0x005c35f0 loads keyboard.txt and CEditWnd::HandleKeyboardMsg 0x005a3010 calls the key-to-character lookup 0x005c36d0 on it. MMOBUGS and Mac name it CEditWnd::m_mapKeys, a static CDIMap (EQClasses.h:1643; __ZN8CEditWnd9m_mapKeysE).
        charCode = ((CDIMap*)((unsigned char*)&g_0x00809ff0 + 0x1))->DIMapLookupChar(keyCode, bShift, bCtrl);   // CDIMap::DIMapLookupChar 0x005c36d0
        goto shared_add;
    consumed_check:
        if (consumed) goto ensure_caret;
    default:
    do_v25:
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
    joined:
        if (result < 0) goto ret_neg;
    ensure_caret:
        EnsureCaretVisible(); // 0x005a44a0
        retVal = 0;
    ret_neg:
        return retVal;

    case DIK_MULTIPLY: case DIK_NUMPAD7: case DIK_NUMPAD8: case DIK_NUMPAD9: case DIK_SUBTRACT: case DIK_NUMPAD4:
    case DIK_NUMPAD5: case DIK_NUMPAD6: case DIK_ADD: case DIK_NUMPAD1: case DIK_NUMPAD2: case DIK_NUMPAD3:
    case DIK_NUMPAD0: case DIK_DECIMAL: case DIK_DIVIDE:
        consumed = 0;
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
        goto joined;

    case DIK_SPACE:
        consumed = 1;
        charCode = 0x20; if (((int)this >> 1) != (int)this) goto shared_add;   // both arms reach the same label on purpose: the test shapes VC6's block layout to eqgame's (measured: without it the code changes); this is only an opaque value, no field is read
        goto shared_add;

    case DIK_BACK:
        consumed = 1;
        if (!keyDown) { retVal = 0; goto ensure_caret; }
        if (Caret_Start <= 0 && Caret_End <= 0) goto ensure_caret;
        if (Caret_Start == Caret_End) {
            idx = 0;
            q = LinkStartIndex - 5;
            if (item_link_count > 0) {
                p = LinkEndIndex;
                rp = q;
                while (idx < item_link_count) {
                    inv = *rp;
                    if (inv == *p) {
                        result = LinkStartIndex[idx];
                        Caret_Start = result;
                        Caret_End = result;
                        goto case_d3;
                    }
                    idx++;
                    p++;
                    rp = q;
                }
            }
            result = (*q - 1 < 0) ? 0 : (*q - 1);
            Caret_Start = result;
            Caret_End = result;
            goto case_d3;
        }
        ReplaceSelection(CXStr(&g_0x0062ffe0), 1); // 0x005a3f00
        goto consumed_check;

    case DIK_DELETE:
    case_d3:
        consumed = 1;
        if (!keyDown) goto ensure_caret;
        if (bShift && keyCode == DIK_DELETE) {
            SetWindowTextA(CXStr(&g_0x0062ffe0));   // slot 59
            if (((int)this >> 1) != (int)this) goto d3_notify; goto d3_notify;   // both arms reach the same label on purpose: the test shapes VC6's block layout to eqgame's (measured: without it the code changes); this is only an opaque value, no field is read
        }
        if (Caret_Start == Caret_End) {
            idx = 0;
            if (item_link_count > 0) {
                while (p = &LinkStartIndex[idx], idx < item_link_count) {
                    if (Caret_Start == *p) {
                        InputText.Delete(LinkStartTagged[idx], LinkEndTagged[idx] - LinkStartTagged[idx]);
                        goto d3_proc;
                    }
                    idx++;
                }
            }
            InputText.Delete(ConvertIndexPrintableToTagged(Caret_Start), 1); // 0x005a4780
        d3_proc:
            ProcessText(); // 0x005a2a00
        d3_notify:
            if ((void*)ParentWnd) ParentWnd->WndNotification(this, 0xd, 0);   // slot 33
            goto consumed_check;
        }
        ReplaceSelection(CXStr(&g_0x0062ffe0), 1); // 0x005a3f00
        goto consumed_check;

    case DIK_RETURN:
        consumed = 1;
        if ((char)(WindowStyleFlags >> 0x12) & 1) {
            if (!keyDown) goto ensure_caret;
            charCode = 0xa;
            MouseInsideFlag = 0;
            goto shared_add;
        }
        if (!keyDown) goto ensure_caret;
        if (!(void*)ParentWnd) goto ensure_caret;
        ParentWnd->WndNotification(this, 6, 0);   // slot 33
        charCode = 0;
        goto shared_add;

    case DIK_LEFT:
        if (((char)(WindowStyleFlags >> 0x13) & 1) && bShift && *pc) {
            consumed = 1;
            idx = 0;
            q = LinkStartIndex - 5;
            if (item_link_count > 0) {
            p = LinkEndIndex;
            rp = q;
            while (idx < item_link_count) {
                inv = *rp;
                el = *p;
                if (inv == el) {
                    result = LinkStartIndex[idx];
                    Caret_Start = result;
                    Caret_End = result;
                    MouseInsideFlag = 0;
                    goto ensure_caret;
                }
                idx++;
                p++;
                rp = q;
            }
            }
            result = (*q - 1 < 0) ? 0 : (*q - 1);
            Caret_Start = result;
            Caret_End = result;
            MouseInsideFlag = 0;
            goto ensure_caret;
        }
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
        goto joined;

    case DIK_RIGHT:
        if (((char)(WindowStyleFlags >> 0x13) & 1) == 0) goto cd_fail;
        if (!bShift) goto cd_fail;
        if (!*pc) goto cd_fail;
        {
            consumed = 1;
            idx = 0;
            q = LinkStartIndex - 5;
            if (item_link_count > 0) {
            p = LinkStartIndex;
            rp = q;
            while (idx < item_link_count) {
                inv = *rp;
                el = *p;
                if (inv == el) {
                    result = LinkEndIndex[idx];
                    MouseInsideFlag = 1;
                    Caret_Start = result;
                    Caret_End = result;
                    goto ensure_caret;
                }
                idx++;
                p++;
                rp = q;
            }
            }
            {
                q = LinkStartIndex - 45;
                int c0 = Text.rep ? *(int*)(Text.rep + 8) : 0;
                int c1 = Caret_End + 1;
                if (c0 < c1) {
                    c1 = *q ? *(int*)((char*)(*q) + 8) : 0;
                }
                Caret_End = c1;
                Caret_Start = c1;
                MouseInsideFlag = 1;
            }
            if (((int)this >> 1) != (int)this + 1) goto ensure_caret;   // both arms reach the same label on purpose: the test shapes VC6's block layout to eqgame's (measured: without it the code changes); this is only an opaque value, no field is read
            goto ensure_caret;
        }
    cd_fail:
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
        goto joined;

    case DIK_UP:
    case DIK_DOWN:
        if (((char)(WindowStyleFlags >> 0x13) & 1) == 0) goto c8_fail;
        if (!bShift) goto c8_fail;
        if (!*pc) goto c8_fail;
        {
            consumed = 1;
            if (!(void*)ParentWnd) goto ensure_caret;
            CXPoint pt;
            pt.y = keyCode;
            pt.x = flags;
            result = ParentWnd->WndNotification(this, 0x15, &pt);   // slot 33
            if (result < 0) goto ret_neg;
            goto consumed_check;
        }
    c8_fail:
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
        goto joined;

    case DIK_HOME:
        if (((char)(WindowStyleFlags >> 0x13) & 1) && keyDown && bShift) {
            consumed = 1;
            CXPoint pt = GetCaretPt();   // slot 65
            CXRect rect = GetClientRect();   // slot 54
            pt.x = rect.left;
            result = SelectableCharFromPoint(pt);   // 0x005a2660
            if (((char)(WindowStyleFlags >> 0x10) & 1) == 0) result = 0;
            Caret_Start = result;
            Caret_End = result;
            MouseInsideFlag = 0;
            goto consumed_check;
        }
        result = TranslateKeyboardMsg(keyCode, flags, keyDown, *(bool*)&consumed);   // slot 25
        goto joined;

    case DIK_END:
        while (1) {
        if (((char)(WindowStyleFlags >> 0x13) & 1) && keyDown && bShift) {
            consumed = 1;
            result = Text.rep ? *(int*)(Text.rep + 8) : 0;
            if ((char)(WindowStyleFlags >> 0x10) & 1) {
                CXPoint pt = GetCaretPt();   // slot 65
                CXRect rect = GetClientRect();   // slot 54
                pt.x = rect.right;
                result = SelectableCharFromPoint(pt);   // 0x005a2660
            }
            Caret_Start = result;
            Caret_End = result;
            MouseInsideFlag = 1;
            goto consumed_check;
        }
        goto consumed_check;
        }

    shared_add:
        if (charCode != 0) {
            if (keyDown) ReplaceSelection((char)charCode, true);   // 0x005a41b0
        }
        goto consumed_check;

    }

}
