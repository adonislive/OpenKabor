#include "COptionsWnd.h"
#include "CXStr.h"
#include "CListWnd.h"
// 0x0042c6a3 COptionsWnd_KeyboardPageCancelKeypressAssignment
#include "EQMisc.h"   // g_PrimaryKeyMap, g_AlternateKeyMap
extern "C" int g_0x007cd84c[];
extern "C" int g_0x007cdc4c[];
CXStr __cdecl GetKeypressDescription(int keyCode);   // the definer's declaration (?GetKeypressDescription@@YA?AVCXStr@@H@Z, 0x00501eaa)
void COptionsWnd::KeyboardPageCancelKeypressAssignment()   // 0x0042c6a3
{
    if (KeyAssignmentRow == -1)
        return;
    if (KeyAssignmentColumn == -1)
        return;
    if (!(int)KeyboardAssignmentList)
        return;
    int data = KeyboardAssignmentList->GetItemData(KeyAssignmentRow); // 0x00578e80
    int col = KeyAssignmentColumn;
    if (col == 1) {
        ((CListWnd*)(int)KeyboardAssignmentList)->SetItemText(KeyAssignmentRow, 1,   // 0x00579dc0
            GetKeypressDescription(g_PrimaryKeyMap[data]));   // 0x007cd84c; 0x00501eaa
    }
    else if (col == 2) {
        ((CListWnd*)(int)KeyboardAssignmentList)->SetItemText(KeyAssignmentRow, 2,   // 0x00579dc0
            GetKeypressDescription(g_AlternateKeyMap[data]));   // 0x007cdc4c; 0x00501eaa
    }
    KeyAssignmentRow = -1;
    KeyAssignmentColumn = -1;
    ClrFocus(); // 0x005722c0
}
