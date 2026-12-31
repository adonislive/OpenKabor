#include "COptionsWnd.h"
#include "CLabel.h"
#include "CListWnd.h"
#include "CComboWnd.h"
// 0x0042b07b COptionsWnd_UpdateKeyboardAssignmentList
// Zeal's name at this address (game_ui.h:1123, "Maps the KeyMapPairs to keyboard page lists of rows and columns per
// category"; binds.cpp:97 calls it), and Mac's and PPC's. MMOBUGS's list calls it RefreshCurrentKeyboardAssignmentList
// (EQClasses.h:2996, EQClasses.cpp:2303), our name for a time; our earlier name: UpdateKeyboardCategoryList.
// It refills the key-assignment list with the key maps whose category matches the filter box's choice.
// Callers: InitKeyboardPage 0x0042a9b5, ResetKeysToDefault 0x0042b399, KeyboardPageWndNotification 0x0042c41c.

#include "Interlocked.h"

#include "CXStr.h"

// GetKeypressDescription: returns CXStr by value (__cdecl), built straight into caller slot
CXStr __cdecl GetKeypressDescription(int keycode);   // GetKeypressDescription -- the definer's C++ declaration; 0x00501eaa





#pragma optimize("y", off)
extern "C" int g_0x007cdc4c[];   // 0x007cdc4c
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
void COptionsWnd::UpdateKeyboardAssignmentList()   // 0x0042b07b
{
    if (KeyboardFilterCombobox) {
        int categoryMask;
        switch (KeyboardFilterCombobox->GetCurChoice()) { // 0x005a18a0
        case 0: categoryMask = 0x001; break;
        case 1: categoryMask = 0x002; break;
        case 2: categoryMask = 0x004; break;
        case 3: categoryMask = 0x008; break;
        case 4: categoryMask = 0x010; break;
        case 5: categoryMask = 0x020; break;
        case 6: categoryMask = 0x040; break;
        case 7: categoryMask = 0x080; break;
        case 9: categoryMask = 0x100; break;
        default: categoryMask = 0x0ff; break;
        }

        KeyboardAssignmentList->DeleteAll();   // CListWnd vtable slot 69

        int rowIndex = 0;
        int* keyMapPtr = g_0x007cdc4c;   // 0x007cdc4c
        int keyBindIndex = 0;
        int walkIdx = 0;
        keyBindIndex += (int)((char*)&categoryMask - (char*)&categoryMask);

        do {
            if (KeyMaps[walkIdx].category & categoryMask) {
                KeyboardAssignmentList->AddString(CXStr(g_0x0062ffe0), -1, 0, 0); // 0x005797a0; 0x0062ffe0
                KeyboardAssignmentList->SetItemText(rowIndex, 0, KeyMaps[walkIdx].name); // 0x00579dc0
                KeyboardAssignmentList->SetItemText(rowIndex, 1, GetKeypressDescription(*(keyMapPtr - 256))); // 0x00501eaa; 0x00579dc0
                KeyboardAssignmentList->SetItemText(rowIndex, 2, GetKeypressDescription(*keyMapPtr)); // 0x00501eaa; 0x00579dc0
                KeyboardAssignmentList->SetItemData(rowIndex, keyBindIndex); // 0x00579d70
                rowIndex++;
            }
            keyMapPtr++;
            keyBindIndex++;
            walkIdx++;
        } while ((int)keyMapPtr < (int)(g_0x007cdc4c + 256));   // 0x007ce04c
    }
}
#pragma optimize("", on)
