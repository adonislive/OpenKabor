#include "CButtonWnd.h"
#include "CContainerWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlManager.h"
// 0x00416ae1 CContainerWnd::CContainerWnd (CXWnd* parent)
// Twin: CBuffWindow::CBuffWindow (0x00408d3a) — same CSidlScreenWnd + per-slot CTextureAnimation pattern
// This: this=ESI (/Os), SEH, multi-CXStr temps, 10-slot loop

#pragma optimize("s", on)



#include "CXStr.h"

#include "CTextureAnimation.h"


#include "CSidlScreenWnd.h"   // the real bases (were local stand-ins of CXWnd / CSidlScreenWnd whose only virtual was the dtor, so this file's vtable had 1 slot)
#include "CControlTemplate.h"


// 0x00416ae1 CContainerWnd::CContainerWnd
CContainerWnd::CContainerWnd(CXWnd* parent)
    : CSidlScreenWnd(parent, CXStr("ContainerWindow"))   // 0x005fcb2c
{
    Activated = 0;
    if (SidlPiece) {
        unsigned long styleBits = ((CControlTemplate*)SidlPiece)->Style;
        LockEnable = 0;
        WindowStyleFlags |= styleBits;
        CreateChildren();
        ContainerLabel = (CLabel*)GetChildItem(CXStr("Container_Label"));   // 0x005fcb1c
        ContainerIcon = (CButtonWnd*)GetChildItem(CXStr("Container_Icon"));   // 0x005fcb0c
        CTextureAnimation* found = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr((const char*)"A_DragItem")));   // 0x00809dbc; 0x005fcb00
        A_DragItem = new CTextureAnimation();
        if (A_DragItem) {
            *A_DragItem = *found;
            A_DragItem->SetCurCell(-1);
        }
        if (ContainerIcon) ContainerIcon->ButtonTemplate.NormalDecal = A_DragItem;
        for (int i = 0; i < 10; i++) {
            char buf[0x80];
            sprintf(buf, "ContainerSlot%d", i + 1);  // 0x005c5f6c; 0x005fcaf0
            ContainerSlot[i] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }
        ContainerCombine = (CButtonWnd*)GetChildItem(CXStr("Container_Combine"));   // 0x005fcadc
        DoneButton = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        pContainerInfo = 0;
        CanCombine = 0;
        SetZLayer(100);
        BorderOn = 1;
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    }
}
