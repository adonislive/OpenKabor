#include "EQ_Container.h"
#include "CSidlScreenWnd.h"
#include "CContainerWnd.h"
#include "CInvSlotWnd.h"
#include "CTextureAnimation.h"
// 0x0041717d CContainerWnd::SetContainer(EQ_Container*, int)
// __thiscall this=EBX, __EH_prolog SEH (local CXStr str), 10-slot loop, param2 range cascade


#include "CXStr.h"

struct CRect {
    int left, top, right, bottom;
};

#include "CXWnd.h"




void CContainerWnd::SetContainer(EQ_Container* container, int type)   // 0x0041717d
{
    pContainerInfo = container;
    if (container == 0) {
        if ((CXWnd*)ContainerCombine) ((CXWnd*)ContainerCombine)->Show(0, 1);
        if (DoneButton) DoneButton->Show(0, 1);
        int k = 0;
        int n = 10;
        do {
            if (ContainerSlot[k]) {
                ContainerSlot[k]->EQType = -1;
                ContainerSlot[k]->Show(0, 1);
            }
            k++;
            n--;
        } while (n);
        Resize(0, 0);
        return;
    }

    int slotStart;
    // Left on purpose (measured): pSlot, the ContainerSlot walker below, shares its stack slot with vOffset through this union,
    // as eqgame's frame has it; written ContainerSlot[i] (the union kept) the code changes (same size, different bytes).
    union { int vOffset; CInvSlotWnd** pSlot; } vu;
    int& vOffset = vu.vOffset;
    CInvSlotWnd**& pSlot = vu.pSlot;
    int hDelta = 0;
    int i;
    CRect bnd;
    slotStart = -1;
    CanCombine = 0;
    CXStr str("Bag");   // 0x005fcb88
    vOffset = 0;
    if (type != -1) {
        int base;
        if (type < 0x16 || 0x1d < type) {
            if (type < 2000 || type >= 0x7ee) {
                if (type < 3000 || type >= 0xbd6) {
                    if (type >= 4000 && type < 0xfbe) {
                        str.PrintString("BagWorld%d", type - 3999);   // 0x005fcb58
                        slotStart = type;
                        CanCombine = 1;
                        vOffset = type * 3 - 12000;
                        hDelta = (4000 - type) * 2;
                        goto LAB_3b6;
                    }
                    if (type < 9000 || type >= 0x2346) {
                        if (type < 10000 || type >= 0x272e) goto LAB_3b6;
                        slotStart = (type * 5 - 0xafb9) * 2;
                        str.PrintString("BagViewPCBank%d", type - 9999);   // 0x005fcb3c
                        base = 10000;
                    } else {
                        slotStart = (type * 5 - 0x9e25) * 2;
                        str.PrintString("BagViewPC%d", type - 8999);   // 0x005fcb4c
                        base = 9000;
                    }
                } else {
                    slotStart = (type * 5 - 0x34ad) * 2;
                    str.PrintString("BagTrade%d", type - 2999);   // 0x005fcb64
                    base = 3000;
                }
                vOffset = (base - type) * 5;
                hDelta = (base - type) * 2;
            } else {
                slotStart = (type * 5 - 0x2319) * 2;
                str.PrintString("BagBank%d", type - 1999);   // 0x005fcb70
                hDelta = type * 2 - 4000;
                vOffset = (2000 - type) * 5;
            }
        } else {
            CanCombine = 1;
            slotStart = (type * 5 + 0xf) * 2;
            str.PrintString("BagInv%d", type - 21);   // 0x005fcb7c
            vOffset = type * 5 - 0x6e;
            hDelta = type * 2 - 0x2c;
        }
    }
LAB_3b6:
    {
    char* s = str.operator char*();   // 0x00577e80
    ((CSidlScreenWnd*)(this))->EnableIniStorage(0x19, s); // 0x00570250
    CXRect wr = GetRelativeRect();
    int vo = *(volatile int*)&vOffset;
    wr.top += hDelta;
    wr.bottom += hDelta;
    wr.left += vo;
    wr.right += vo;
    MoveAndInvalidate(wr);
    LoadIniInfo();
    if ((CXWnd*)ContainerLabel) {
        ((CContainerWnd*)(CXWnd*)ContainerLabel)->SetWindowTextA(CXStr(pContainerInfo->Name));
    }
    if (A_DragItem) {
        A_DragItem->SetCurCell(pContainerInfo->IconID - 500);
    }
    bnd.bottom = 0; bnd.right = 0; bnd.top = 0; bnd.left = 0;
    if ((CXWnd*)ContainerLabel != 0 && (CXWnd*)ContainerIcon != 0) {
        CRect* p;
        // Left on purpose: ExpandRectangle is a rect method filed on CContainerWnd (the reason is on its declaration, include/CContainerWnd.h);
        // its this is a rect, so the label's rect goes in as the "window" (here and for bnd below).
        CRect* e = &(((CContainerWnd*)((CRect*)&((CXWnd*)ContainerLabel)->GetRelativeRect()))->*(CRect (CContainerWnd::*)(CRect))&CContainerWnd::ExpandRectangle)(*(p = (CRect*)&((CXWnd*)ContainerIcon)->GetRelativeRect()));   // 0x004176ec, called by value (its definer still spells the out pointer)
        bnd.left = e->left; bnd.top = e->top; bnd.right = e->right;
        bnd.bottom = e->bottom;
    }
    i = 0;
    pSlot = ContainerSlot;
    do {
        if (*pSlot != 0) {
            if (slotStart == -1 || i >= (int)pContainerInfo->Capacity) {
                (*pSlot)->EQType = -1;
                (*pSlot)->Show(0, 1);
            } else {
                (*pSlot)->EQType = i + slotStart;
                (*pSlot)->Show(1, 1);
                CRect* p2 = (CRect*)&(*pSlot)->GetRelativeRect();
                // Left on purpose: bnd is the "window" of the rect method ExpandRectangle (reason on its declaration, include/CContainerWnd.h)
                CRect* e2 = &(((CContainerWnd*)&bnd)->*(CRect (CContainerWnd::*)(CRect))&CContainerWnd::ExpandRectangle)(*p2);   // 0x004176ec, called by value (its definer still spells the out pointer)
                bnd.left = e2->left; bnd.top = e2->top; bnd.right = e2->right;
                bnd.bottom = e2->bottom;
            }
        }
        i++;
        pSlot++;
    } while (i < 10);

    unsigned char ct = pContainerInfo->Combine;
    if (ct < 9 || ct == 0x33) {
        if ((CXWnd*)ContainerCombine) { ((CXWnd*)ContainerCombine)->Show(0, 1); }
    } else {
        if ((CXWnd*)ContainerCombine) {
            int wsub = ((CXWnd*)ContainerCombine)->Location.bottom - ((CXWnd*)ContainerCombine)->Location.top;
            bnd.bottom = bnd.bottom + 4 + wsub;
            int yW = (((CXWnd*)ContainerCombine)->Location.top - ((CXWnd*)ContainerCombine)->Location.bottom) + bnd.bottom;
            int halfW = (((CXWnd*)ContainerCombine)->Location.right - ((CXWnd*)ContainerCombine)->Location.left) / 2;
            { CXPoint mp((bnd.right - bnd.left) / 2 - halfW, yW); ((CXWnd*)ContainerCombine)->Move(mp); }
            ((CXWnd*)ContainerCombine)->Show(1, 1);
        }
    }
    if (DoneButton) {
        int bb2 = (bnd.bottom = bnd.bottom + 4 + (DoneButton->Location.bottom - DoneButton->Location.top));
        int xMove2 = (bnd.right - bnd.left) / 2 - (DoneButton->Location.right - DoneButton->Location.left) / 2;
        int dy2 = DoneButton->Location.top - DoneButton->Location.bottom;
        { CXPoint mp(xMove2, dy2 + bb2); DoneButton->Move(mp); }
        DoneButton->Show(1, 1);
    }
    if (bnd.top < bnd.bottom && bnd.left < bnd.right) {
        Resize((bnd.right - bnd.left) + 0xe, (bnd.bottom - bnd.top) + 0x24);
    }
    }
}
