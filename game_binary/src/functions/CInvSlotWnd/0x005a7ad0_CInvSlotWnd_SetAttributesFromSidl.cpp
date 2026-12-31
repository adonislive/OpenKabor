#include "CParamInvSlot.h"   // the parameter's class
#include "CInvSlotWnd.h"
// 0x005a7ad0 CInvSlotWnd::SetAttributesFromSidl (Mac, MMOBUGS EQClasses.h:2510): CXWnd's (0x00574f60), then, for an InvSlot parameter (class 0x1A), the
// background animation by its id (CSidlManager::FindAnimation 0x0059b270)

#pragma optimize("t", on)

#include "CSidlManager.h"




void CInvSlotWnd::SetAttributesFromSidl(CParamScreenPiece* tpl)   // 0x005a7ad0
{
    CXWnd::SetAttributesFromSidl(tpl); // 0x00574f60
    if (((CParamInvSlot*)tpl)->ClassIdx == 0x1a) {
        Background = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamInvSlot*)tpl)->Background)); // 0x00809dbc; 0x0059b270
    }
}
#pragma optimize("", on)
