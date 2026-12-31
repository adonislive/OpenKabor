#include "COptionsWnd.h"
#include "dinput.h"   // the DIK_ scan codes
#include "CXStr.h"
#include "CListWnd.h"
// 0x0042c4fb COptionsWnd_KeyboardPageHandleKeyboardMsg
#include "EQMisc.h"   // g_PrimaryKeyMap, g_AlternateKeyMap
extern "C" int g_0x007cd84c[];
extern "C" int g_0x007cdc4c[];
#include "CDisplay.h"

#include "StringTable.h"

#include "CEverQuest.h"
CXStr __cdecl GetKeypressDescription(int keyCode);   // the definer's declaration (?GetKeypressDescription@@YA?AVCXStr@@H@Z, 0x00501eaa)
extern "C" int __cdecl writeKeyMapToIni(int idx, int keyCode, int isPrimary);   // the definer's declaration (_writeKeyMapToIni, 0x0052505a, a C name)
#pragma optimize("y", off)
int COptionsWnd::KeyboardPageHandleKeyboardMsg(unsigned int keyCode, unsigned int modifierKeys, int)   // 0x0042c4fb
{
    while (1) {
        if (KeyAssignmentRow == -1) break;
        if (KeyAssignmentColumn == -1) break;
        if (!(int)KeyboardAssignmentList) break;
        int kc = keyCode;
        int index = KeyboardAssignmentList->GetItemData(KeyAssignmentRow); // 0x00578e80
        if (index > 0x74) {
            KeyboardPageCancelKeypressAssignment(); // 0x0042c6a3
            break;
        }
        int valid = g_pEverQuest->IsValidKeyMap(kc); // 0x00524e4c
        if (!valid && kc != 1) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THAT_KEY_IS_USED_BY_EVERQUEST, 0), // 0x007f9490; 0x00550efe
                0xf, 1);
            if (KeyAssignmentColumn == 1)
                kc = g_PrimaryKeyMap[index];   // 0x007cd84c
            else if (KeyAssignmentColumn == 2)
                kc = g_AlternateKeyMap[index];   // 0x007cdc4c
        } else {
            switch (kc) {
            case DIK_LCONTROL: case DIK_LSHIFT: case DIK_RSHIFT: case DIK_LMENU: case DIK_RCONTROL: case DIK_RMENU:
                return -1;
            }
            if (kc == 1) {
                kc = -1;
            } else {
                if ((unsigned char)modifierKeys & 2) kc |= 0x20000000;
                if ((unsigned char)modifierKeys & 1) kc |= 0x10000000;
                if ((unsigned char)modifierKeys & 4) kc |= 0x40000000;
            }
        }
        if (KeyAssignmentColumn == 1) {
            g_PrimaryKeyMap[index] = kc;   // 0x007cd84c
            KeyboardAssignmentList->SetItemText(KeyAssignmentRow, 1,   // 0x00579dc0
                GetKeypressDescription(kc));   // 0x00501eaa
            writeKeyMapToIni(index, kc, 0);   // 0x0052505a
            g_pDisplay->KeyMapUpdated(); // 0x004a7ca5
        } else if (KeyAssignmentColumn == 2) {
            g_AlternateKeyMap[index] = kc;   // 0x007cdc4c
            KeyboardAssignmentList->SetItemText(KeyAssignmentRow, 2,   // 0x00579dc0
                GetKeypressDescription(kc));   // 0x00501eaa
            writeKeyMapToIni(index, kc, 1);   // 0x0052505a
            g_pDisplay->KeyMapUpdated(); // 0x004a7ca5
        }
        KeyAssignmentRow = -1;
        KeyAssignmentColumn = -1;
        break;
    }
    return 0;
}
#pragma optimize("", on)
