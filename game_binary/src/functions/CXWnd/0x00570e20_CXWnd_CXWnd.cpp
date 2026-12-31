#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x00570e20 CXWnd::CXWnd constructor
class CXWndManager;
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
class CXWndDrawTemplate;


#pragma optimize("t", on)



#include "CXPoint.h"

#include "CXWnd.h"
#include "CXWndManager.h"
#include "CXWndDrawTemplate.h"   // g_DefaultWindowDrawTemplate

CXWnd::CXWnd(CXWnd* parentWnd, unsigned int xmlIndex, CXRect rect)   // 0x00570e20
    : ParentWnd(parentWnd), XMLIndex(xmlIndex), Text(), ToolTipText(), BGTint(-1), XmlToolTipText(), DrawTemplate(&g_DefaultWindowDrawTemplate), RuntimeTypes()   // 0x00809990
{
    FirstChildWnd = 0;
    NextSiblingWnd = 0;
    ParentLink = 0;
    HasChildren = 0;
    HasSiblings = 0;
    Unknown070 = 0;
    Unknown074 = 0;
    IsVisible = 0;
    IsEnabled = 1;
    IsMinimized = 0;
    IsTiled = 0;
    IsMouseOver = 0;
    IsOpen = 1;
    ClipToParent = 0;
    WindowStyleFlags = 0;
    ResizeEdgeFlags = (char)0xff;
    CXRect* r30p = &Location;
    r30p->left = rect.left;
    r30p->top = rect.top;
    r30p->right = rect.right;
    r30p->bottom = rect.bottom;
    (*g_ppCXWndManager)->AddWnd(this);   // 0x00809c34; 0x0059e410
    CXPoint defSize;
    defSize.x = 100;
    defSize.y = 0;
    FontPointer = 0;
    TitlebarIcon = 0;
    *(CXPoint*)&HScrollMax = defSize;   // HScrollMax / HScrollPos and VScrollMax / VScrollPos each stored as one point on purpose
    *(CXPoint*)&VScrollMax = defSize;   // (measured: four field stores move the FontPointer store ahead of the 100 and change the code)
    TextColor = 0xff000000;
    TransitionType = 0;
    UnfadedAlpha = (char)0xff;
    FadeEndAlpha = (char)0xff;
    BGType = 1;
    TransitionDuration = 0;
    FontPointer = (*g_ppCXWndManager)->SystemFont;   // 0x00809c34
    LeftAnchorOffset = 0;
    TopAnchorOffset = 0;
    RightAnchorOffset = 0;
    BottomAnchorOffset = 0;
    LeftAnchorToLeft = 1;
    RightAnchorToLeft = 1;
    TopAnchorToTop = 1;
    BottomAnchorToTop = 1;
    ZLayer = 0;
    ValidCXWnd = 1;

    // RuntimeTypes gets CXWnd's type id 0 (the array's append, inlined: one more slot, new pages when needed)
    int* countPtr = &RuntimeTypes.PageTable.Count;
    int oldCount = *countPtr;
    if (oldCount >= 0) {
        int t = oldCount + 1;
        if (RuntimeTypes.Valid != 0 && t > 0) {
            int pagesNeeded = ((t - 1) >> RuntimeTypes.PageShift) + 1;
            if (pagesNeeded > RuntimeTypes.PageTable.PageCount) {
                int** newPages = (int**)::operator new(pagesNeeded * 4);  // 0x005c675d
                if (newPages == 0) {
                    RuntimeTypes.Valid = 0;
                } else {
                    int iCopy = 0;
                    if (RuntimeTypes.PageTable.PageCount > 0) {
                        do {
                            iCopy = iCopy + 1;
                            newPages[iCopy - 1] = RuntimeTypes.PageTable.Pages[iCopy - 1];
                        } while (iCopy < RuntimeTypes.PageTable.PageCount);
                    }
                    int iFill = RuntimeTypes.PageTable.PageCount;
                    if (iFill < pagesNeeded) {
                        int** pp = newPages + iFill;
                        while (iFill < pagesNeeded) {
                            int* newPage = (int*)::operator new(RuntimeTypes.PageSize * 4);  // 0x005c675d
                            *pp = newPage;
                            if (newPage == 0) { RuntimeTypes.Valid = 0; break; }
                            iFill++;
                            pp++;
                        }
                    }
                    if (RuntimeTypes.Valid != 0) {
                        ::operator delete(RuntimeTypes.PageTable.Pages);  // 0x005c63b3
                        RuntimeTypes.PageTable.Pages = newPages;
                        RuntimeTypes.PageTable.PageCount = pagesNeeded;
                    }
                }
            }
            if (RuntimeTypes.Valid == 0) {
                int freeIndex = 0;
                if (RuntimeTypes.PageTable.PageCount > 0) {
                    do {
                        ::operator delete(RuntimeTypes.PageTable.Pages[freeIndex]);  // 0x005c63b3
                        freeIndex = freeIndex + 1;
                    } while (freeIndex < RuntimeTypes.PageTable.PageCount);
                }
                ::operator delete(RuntimeTypes.PageTable.Pages);  // 0x005c63b3
                RuntimeTypes.PageTable.Pages = 0;
                RuntimeTypes.PageTable.PageCount = 0;
                RuntimeTypes.PageTable.Count = 0;
            }
        }
        if (RuntimeTypes.Valid != 0) {
            RuntimeTypes.PageTable.Count = oldCount + 1;
        }
        if (RuntimeTypes.Valid != 0) {
            RuntimeTypes.PageTable.Pages[oldCount >> RuntimeTypes.PageShift][RuntimeTypes.PageMask & oldCount] = 0;
        }
    }
    // (end of the append)

    FadeDelay = 2000;
    FadeDuration = 500;
    FadedAlpha = (char)0x80;
    MouseHoverTimer = 0;
    IsNotFaded = 1;
    IsLocked = 0;
    LockEnable = 1;
    DisableRightClick = 0;
    Fades = 0;
    AlphaTransparency = (char)0xff;
}
