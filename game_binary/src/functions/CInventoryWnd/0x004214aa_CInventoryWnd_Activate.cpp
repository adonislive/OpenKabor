#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CInventoryWnd.h"
#include "CTextureAnimation.h"
// 0x004214aa CInventoryWnd_Activate


#include "CXWnd.h"
#include "CSidlManager.h"
#include "CStaticAnimationTemplate.h"


#pragma optimize("y", off)
void CInventoryWnd::Activate()   // 0x004214aa
{
    char buf[64];
    if (ClassAnim != 0 && ClassAnim->Animation != 0 && g_pSelf != 0) {   // ClassAnim: the class animation piece
        int charByte = (int)g_pSelf->Class;
        sprintf(buf, "A_ClassAnim%02d", charByte);  // 0x005c5f6c; 0x005fd380
        CTextureAnimation* item = g_pSidlManager->FindAnimation((const char*)buf); // 0x00809dbc; 0x0059b290
        if (item != 0) {
            *ClassAnim->Animation = *item; // 0x00404079 CTextureAnimation::operator=
            ClassAnim->Animation->Cycle = 0;
        }
    }
    UpdateMoneyDisplay(); // 0x004219dc
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    Activated = 1;
}
#pragma optimize("y", on)
