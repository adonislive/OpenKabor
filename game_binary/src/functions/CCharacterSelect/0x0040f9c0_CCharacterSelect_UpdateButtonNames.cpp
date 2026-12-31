#include "CEverQuest.h"
#include "CCharacterSelect.h"
// 0x0040f9c0 CCharacterSelect_UpdateButtonNames
// Pattern: CXStr temp passed by value to virtual SetWindowText (vtable+0xec)

#include "CXStr.h"



#include "StringTable.h"




#pragma optimize("y", off)
void CCharacterSelect::UpdateButtonNames()   // 0x0040f9c0
{
    int buttonIndex = 0;
    do {
        if (CharButton[buttonIndex]) {
            if (IsEmptyCharacterSlot(buttonIndex)) {   // 0x0040f4c6
                CharButton[buttonIndex]->SetWindowTextA(CXStr((const char*)((int)g_pStringTable->getString(STR_CREATE_A_NEW_CHARACTER, 0)))); // 0x007f9490; 0x00550efe
            } else {
                CharButton[buttonIndex]->SetWindowTextA(CXStr(g_pEverQuest->CharNames[buttonIndex]));
            }
        }
        buttonIndex++;
    } while (buttonIndex < 8);
}
#pragma optimize("y", on)
