#include "CListWnd.h"



#include "CTextureFont.h"
// 0x005a18e0 CComboWnd::DeleteAll (Mac, MMOBUGS; Zeal): empties its list and sets ListHeight back to half the font height
#pragma optimize("t", on)
#include "CComboWnd.h"
void CComboWnd::DeleteAll()   // 0x005a18e0
{
    ListWnd->DeleteAll();
    ListHeight = FontPointer->GetHeight() / 2;
}
#pragma optimize("", on)
