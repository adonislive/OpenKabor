#include "CXPoint.h"
#include "CContextMenuManager.h"
// 0x00417f32 CContextMenuManager_WndNotification

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"
#include "CListWnd.h"
#include "CContextMenu.h"
struct CXRect_ev { int left, top, right, bottom; int pad_10; int my; };





int CContextMenuManager::WndNotification(CXWnd* windowId, unsigned int eventType, void* eventData)   // 0x00417f32
{
    if (ActiveMenu != 0) {
        if (eventType == 0x1e) {
            if (ActiveMode == 0xb)
                ActiveMenu->BGTint = (int)((int*)eventData);
        } else if (eventType == 0x1d) {
            int v = (*((int*)eventData) * 0xff + 0x80) / 100;
            if (v > 0xff)
                v = 0xff;
            if (ActiveMode == 0xc) {
                ActiveMenu->UnfadedAlpha = (char)v;
            } else if (ActiveMode == 0xd) {
                ActiveMenu->FadedAlpha = (char)v;
                ActiveMenu->Fades = 1;
                ActiveMenu->Refade(); // 0x00573550
            }
        }
        ActiveMenu = 0;
        ActiveMode = -1;
        return 0;
    }

    CXRect_ev rect;
    int mx;
    CContextMenu** cur;
    int j;
    {
    if (ActiveOpenIndex <= -1)
        goto done;
    int i = OpenCount;
    if (i <= -1)
        goto done;
    cur = &OpenMenus[i];
    do {
        if ((int)windowId != (int)*cur) {
            i--;
            cur--;
        } else {
            goto found;
        }
    } while (i > -1);
    goto done;
found:
    cur = &OpenMenus[i];
    unsigned int itemData = OpenMenus[i]->GetItemData((int)((int*)eventData)); // 0x00578e80

    if (eventType == 2) {
        if (itemData == 0)
            goto done;
        if ((itemData & 0xc0000000) != 0)
            goto done;
        NotifyWnd->WndNotification(windowId, 0x13, (void*)itemData);   // slot 33
        Flush(); // 0x00418325
        goto done;
    }

    if (eventType != 0x14)
        goto done;


    CXRect_ev* pr = &rect;
    int ai0 = ActiveOpenIndex;
    CContextMenu** p0 = &OpenMenus[ai0];
    if ((int)windowId != (int)*p0) {
        CXWndManager* pMgr = *g_ppCXWndManager;   // 0x00809c34
        CXPoint pt = pMgr->AbsMouse;
        mx = pt.x;
        rect.my = pt.y;
        CXRect_ev* r = (CXRect_ev*)(((*p0)->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)(pr))); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        if (mx >= r->left && mx < r->right && rect.my >= r->top && rect.my < r->bottom)
            goto done;
    }

    int activeIndex = ActiveOpenIndex;
    int nextMenu = (int)OpenMenus[activeIndex + 1];
    CContextMenu** p1 = &OpenMenus[activeIndex + 1];
    if (nextMenu != 0 && (int)windowId != nextMenu) {
        CXWndManager* pMgr = *g_ppCXWndManager;   // 0x00809c34
        CXPoint pt = pMgr->AbsMouse;
        mx = pt.x;
        rect.my = pt.y;
        CXRect_ev* r = (CXRect_ev*)(((*p1)->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)(&rect))); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        if (mx >= r->left && mx < r->right && rect.my >= r->top && rect.my < r->bottom)
            goto done;
    }

    int cnt = OpenCount;
    int k = 0;
    if (cnt > 0) {
        do {
            if ((int)OpenMenus[k] != (int)windowId) {
                k++;
            } else {
                goto setai;
            }
        } while (k < cnt);
        goto afterk;
setai:
        ActiveOpenIndex = k;
afterk: ;
    }

    {
        int nx = ActiveOpenIndex + 1;
        if (nx < cnt) {
            int jj = nx;
            do {
                OpenMenus[jj]->Deactivate();   // slot 34
                OpenMenus[jj] = 0;
                jj++;
            } while (jj < OpenCount);
            OpenCount = ActiveOpenIndex + 1;
        }
    }

    if ((itemData & 0x80000000) != 0 &&
        (int)(itemData & 0x7fffffff) < MenuCount) {
        CContextMenu** pSlot = &Menus[itemData & 0x7fffffff];
        if (*pSlot != 0) {
            int c2 = OpenCount;
            int m;
            for (m = 0; m < c2; m++) {
                if (OpenMenus[m] == *pSlot)
                    goto done;
            }
            if (c2 < 8) {
                int ih = (*cur)->GetItemHeight(0); // 0x0057b6d0
                int yv = ih * (int)((int*)eventData);
                yv += ((*cur)->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)(&rect))->top; // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                int rightv = ((*cur)->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)(&rect))->right; // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                OpenMenus[OpenCount] = *pSlot;
                OpenMenus[OpenCount]->Activate( // 0x00417bf1
                    rightv, yv,
                    (*cur)->Location.right - (*cur)->Location.left,
                    OpenCount);
                OpenCount = OpenCount + 1;
            }
        }
    }
    }
done:
    return 0;
}
