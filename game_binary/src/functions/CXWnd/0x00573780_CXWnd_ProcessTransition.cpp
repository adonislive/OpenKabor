// 0x00573780 CXWnd::ProcessTransition (MMOBUGS, Mac ProcessTransition()): steps the running transition by the ticks since FadeTickCount:
// 1 shrinks the window to its minimized rect, 2 grows it back to LocationPlaceholder and reports the size, 4 fades to FadeEndAlpha; 0
#include "CXWnd.h"
#pragma optimize("t", on)

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount IAT
extern "C" __declspec(dllimport) int __stdcall MulDiv(int, int, int); // 0x005e31b4 MulDiv IAT

int CXWnd::ProcessTransition()   // 0x00573780
{
    if (TransitionType != 0 && TransitionType != 3) {
        unsigned nNumerator = (unsigned)GetTickCount() - (unsigned)FadeTickCount; // 0x005e3118
        CXRect r28 = GetMinimizedRect();
        int rectWidth = r28.right - r28.left;
        int rectHeight = r28.bottom - r28.top;
        switch (TransitionType) {
        case 1:
            IsMinimized = 1;
            if (WindowStyleFlags & 0x80) {
                TransitionType = 0;
                return 0;
            }
            {
                CXRect* pr = &GetScreenRect(); // 0x005751c0
                int dw = rectWidth * 2;
                if (pr->right - pr->left > dw) {
                    CXRect* c1 = (CXRect*)&LocationPlaceholder;
                    int durc = TransitionDuration;
                    int argc = (c1->right - c1->left) - dw;
                    if (nNumerator > (unsigned)durc) {
                        CXRect* ls = (CXRect*)&Location;
                        Location.right = ls->left + dw;
                    } else {
                        int m = MulDiv(argc, nNumerator, durc); // 0x005e31b4
                        int chainv = (c1->right - c1->left) - m;
                        int leftv = Location.left;
                        int leftPlus = leftv + dw;
                        if (nNumerator > (unsigned)durc) {
                            leftv += chainv + dw;
                        } else {
                            leftv += chainv;
                        }
                        if (leftv <= leftPlus) leftv = leftPlus;
                        Location.right = leftv;
                    }
                }
                CXRect* pLoc = (CXRect*)&Location;
                if (pLoc->bottom - pLoc->top > rectHeight) {
                    CXRect* e1 = (CXRect*)&LocationPlaceholder;
                    int dure = TransitionDuration;
                    int arge = (e1->bottom - e1->top) - rectHeight;
                    if (nNumerator > (unsigned)dure) {
                        Location.bottom = Location.top + rectHeight;
                    } else {
                        int t = MulDiv(arge, nNumerator, dure); // 0x005e31b4
                        int cand = (e1->bottom - e1->top) - t;
                        int topv = Location.top;
                        if (nNumerator > (unsigned)dure) {
                            cand += topv + rectHeight;
                        } else {
                            cand += topv;
                        }
                        int b = topv + rectHeight;
                        if (cand > b) b = cand;
                        Location.bottom = b;
                    }
                }
                if (nNumerator > (unsigned)TransitionDuration) {
                    TransitionType = 0;
                    if (WindowStyleFlags & 0x1000) {
                        if (ParentWnd != 0) {
                            ParentWnd->RequestDockInfo(1, this, pLoc);
                        }
                    }
                }
            }
            return 0;
        case 2:
            if (WindowStyleFlags & 0x80) {
                IsMinimized = 0;
                TransitionType = 0;
                return 0;
            }
            {
            CXRect* dc = (CXRect*)&LocationPlaceholder;
            if (Location.bottom - Location.top < dc->bottom - dc->top) {
                int arg = (LocationPlaceholder.bottom - LocationPlaceholder.top) - rectHeight;
                if (nNumerator > (unsigned)TransitionDuration) {
                    CXRect* l2 = (CXRect*)&Location;
                    Location.bottom = (((CXRect*)((char*)l2 + 0x10))->bottom - ((CXRect*)((char*)l2 + 0x10))->top) + l2->top;   // LocationPlaceholder (l2 + 0x10) reached from &Location on purpose (measured: LocationPlaceholder by name changes the code; c2 builds it from the same register)
                } else {
                    int t = MulDiv(arg, nNumerator, TransitionDuration); // 0x005e31b4
                    CXRect* d3 = (CXRect*)&LocationPlaceholder;
                    CXRect* l3 = (CXRect*)&Location;
                    int b = t + rectHeight;
                    int topv = l3->top;
                    b += topv;
                    int dtop = d3->top;
                    if (b >= (d3->bottom - dtop) + topv) {
                        b = (LocationPlaceholder.bottom - dc->top) + topv;
                    }
                    Location.bottom = b;
                }
            }
            CXRect* lv = (CXRect*)&Location;
            int lw = lv->right - lv->left;
            if (lw < LocationPlaceholder.right - LocationPlaceholder.left) {
                CXRect* w = (CXRect*)&LocationPlaceholder;
                CXRect* m = (CXRect*)&Location;
                int durw = TransitionDuration;
                int argw = (w->right - rectWidth * 2) - w->left;
                if (nNumerator > (unsigned)durw) {
                    CXRect* w2 = (CXRect*)&LocationPlaceholder;
                    if (nNumerator > (unsigned)durw) {
                        Location.right = (w2->right - w2->left) + Location.left;
                    } else {
                        Location.right = ((argw + lw) + w2->right) + Location.left;
                    }
                } else {
                    int t = MulDiv(argw, nNumerator, durw); // 0x005e31b4
                    int r = t + rectWidth * 2;
                    int leftv = m->left;
                    r += leftv;
                    if ((w->right - w->left) + leftv < r) {
                        r = (LocationPlaceholder.right - LocationPlaceholder.left) + leftv;
                    }
                    Location.right = r;
                }
            }
            if (nNumerator > (unsigned)TransitionDuration) {
                TransitionType = 0;
                IsMinimized = 0;
                // left on purpose: the pinned read of Location.bottom keeps eqgame order (the reads after the two stores; tested)
                OnResize(Location.right - Location.left, *(volatile int*)&Location.bottom - Location.top);
                return 0;
            }
            }
            return 0;
        case 4:
            {
                int dur = TransitionDuration;
                if (nNumerator > (unsigned)dur) {
                    TransitionType = 0;
                    AlphaTransparency = FadeEndAlpha;
                    return 0;
                }
                if (nNumerator > 0x32 && nNumerator < (unsigned)dur) {
                    int start = FadeStartAlpha;
                    int delta = FadeEndAlpha - start;
                    AlphaTransparency = (unsigned char)(MulDiv(delta, nNumerator, dur) + start); // 0x005e31b4
                    return 0;
                }
            }
            return 0;
        }
    }
    return 0;
}
#pragma optimize("", on)
