#include "CStmlWnd.h"
#include "CItemDisplayWnd.h"
extern "C" int g_0x00799770; // languageId; C, decided for this address
// 0x00423331 CItemDisplayWnd_CItemDisplayWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX


extern "C" int strings_ASpellIcons;  // "A_SpellIcons"; 0x005fb6f4

#include "CXStr.h"

#include "CTextureAnimation.h"

#include "CSidlManager.h"   // FindAnimation 0x0059b290

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex


// 0x00423331 CItemDisplayWnd::CItemDisplayWnd
CItemDisplayWnd::CItemDisplayWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ItemDisplayWindow"))   // 0x005fd43c
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        ItemDescription = (CStmlWnd*)GetChildItem(CXStr("ItemDescription"));   // 0x005fd42c
        if (ItemDescription && g_LocaleIndex == 0) {
            ItemDescription->BaseOffset = 0xfffffffe;
        }
        IconButton = (CButtonWnd*)GetChildItem(CXStr("IconButton"));   // 0x005fd420
        SpellIcons = new CTextureAnimation();
        SpellIcons->operator=(*g_pSidlManager->FindAnimation(CXStr((const char*)&strings_ASpellIcons)));   // 0x00809dbc; 0x00404079; 0x005fb6f4
        DragItem = new CTextureAnimation();
        DragItem->operator=(*g_pSidlManager->FindAnimation(CXStr((const char*)"A_DragItem")));   // 0x00809dbc; 0x00404079; 0x005fcb00
        DisplayText.BlankPreAllocate(0x400);
        WindowTitle.BlankPreAllocate(0x100);
        DisplayText += "Error: Item description not set";   // 0x005fd400
        WindowTitle += "Item Display";   // 0x005fd3f0
        SetZLayer(100);
        ItemValid = 0;
        IsActivated = 0;
    }
}
