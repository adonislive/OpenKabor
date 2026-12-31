#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "CSidlManager.h"
// 0x00421b94 CInvSlot::SetInvSlotWnd

class CTextureAnimation;
class CInvSlotWnd;

#include "CXStr.h"

#include "CTextureAnimation.h"





// 0x00421b94 CInvSlot::SetInvSlotWnd
void CInvSlot::SetInvSlotWnd(void* wnd)   // 0x00421b94
{
    InvSlotWnd = (CInvSlotWnd*)wnd;
    if (((CInvSlotWnd*)wnd)) {
        if (TextureAnimation == 0) {
            CTextureAnimation* found = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr("A_DragItem")));   // 0x00809dbc
            TextureAnimation = new CTextureAnimation;
            *TextureAnimation = *found;
            TextureAnimation->SetCurCell(-1);
        }
        InvSlotWnd->SubTexture = TextureAnimation;
    }
}
