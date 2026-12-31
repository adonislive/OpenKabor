#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0056ed00 CSidlScreenWnd::DrawSidlPiece. Source shape: DrawNC's (0x005723b0) form, applied ONLY
// to the tail, so the error blocks are not disturbed.
//
// DrawNC:   int result = -1; ... goto done; ... result = 0; done: return result;
//           -> the -1 edges CLONE a value-first epilogue, the 0 edge gets the
//              interleaved `pop/pop/pop/xor eax,eax/pop` block. `result = 0` itself
//              emits NO register write there.
//
// Here the two error sites route -1 into the SAME join instead of returning a literal,
// so `ret` at `done:` is a real PHI {0, -1} and can no longer be folded away (every
// all-zero-def form collapses to the same code).
// `ret = 0` sits after the switch where all six fall-out edges converge; ret's home is
// EDI (the const-0 born at 0x56ed11 for the tr stores), so the def is redundant on the
// two edges that never clobbered EDI (default JA, field_60==0 JZ) and live on the four
// that did -> the 2-byte `xor edi,edi` with a 4/2 entry split.
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

extern "C" char g_0x0062ffe0[];
void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

#pragma optimize("t", on)

#include "CSidlScreenWnd.h"
struct CXRect_dsp { int x1, y1, x2, y2; };   // own rect form


#include "CTextureFont.h"


#include "CStaticTextTemplate.h"
#include "CStaticAnimationTemplate.h"



// 0x0056f0f0: the definer's static CSidlScreenWnd::CalculateSidlPieceCoordinates, declared in CSidlScreenWnd.h (was extern "C" CXRect_dsp* __cdecl g_0x0056f0f0(CXRect_dsp* out, CScreenPieceTemplate* p, CXRect_dsp r))

#include "CSidlManager.h"
#include "CTextureAnimation.h"
// 0x0056ed00
int CSidlScreenWnd::DrawSidlPiece(CScreenPieceTemplate* pPiece, CXRect rect, CXRect clip)   // 0x0056ed00 (static: as MMOBUGS's const member it builds 0 of 4)
{
    CXRect_dsp r0, r1, r2, r3;
    CXRect_dsp tr;
    tr.y2 = 0;
    tr.x2 = 0;
    tr.y1 = 0;
    tr.x1 = 0;
    int ret;
    int type = g_pSidlManager->GetScreenPieceEnum((CScreenPieceTemplate*)(int)(pPiece)); // 0x00809dbc; 0x0059b220
    switch (type) {
    case 0:
        ((CXRect_dsp* (__cdecl*)(CXRect_dsp*, CScreenPieceTemplate*, CXRect_dsp))&CSidlScreenWnd::CalculateSidlPieceCoordinates)(&r0, pPiece, *(CXRect_dsp*)&rect);   // 0x0056f0f0 (the header's static member, called in this file's own (out, piece, rect by value) form)
        return 0;
    case 1:
        ((CXRect_dsp* (__cdecl*)(CXRect_dsp*, CScreenPieceTemplate*, CXRect_dsp))&CSidlScreenWnd::CalculateSidlPieceCoordinates)(&r1, pPiece, *(CXRect_dsp*)&rect);   // 0x0056f0f0 (the header's static member, called in this file's own (out, piece, rect by value) form)
        return 0;
    case 2:
    {
        int* coords = (int*)((CXRect_dsp* (__cdecl*)(CXRect_dsp*, CScreenPieceTemplate*, CXRect_dsp))&CSidlScreenWnd::CalculateSidlPieceCoordinates)(&r2, pPiece, *(CXRect_dsp*)&rect);   // 0x0056f0f0 (the header's static member, called in this file's own (out, piece, rect by value) form)
        tr.x1 = coords[0];
        tr.y1 = coords[1];
        tr.x2 = coords[2];
        tr.y2 = coords[3];
        CStaticTextTemplate* text = (CStaticTextTemplate*)pPiece;   // type 2: a static text piece
        if (text->AutoDraw != 0) {
            CXWndManager** pm = g_ppCXWndManager;   // 0x00809c34
            int idx = text->Font;
            CXWndManager* mgr = *pm;
            CTextureFont** p;   // the manager's font idx (Fonts[idx], inlined: past the ends, the first)
            if (idx < mgr->Fonts.count && idx >= 0 &&
                mgr->Fonts.data != 0)
                p = mgr->Fonts.data + idx;
            else
                p = mgr->Fonts.data;
            int font = (int)*p;
            if (font != 0 || (font = (int)mgr->SystemFont) != 0) {
                int color = text->TextColor;
                short flags = text->TextFlags;
                int dr = (((CTextureFont*)font)->*(int (CTextureFont::*)(CXStr, CXRect_dsp, CXRect_dsp, int, short, int))(int (CTextureFont::*)(CXStr, CXRect, CXRect, unsigned long, unsigned short, int) const)&CTextureFont::DrawWrappedText)(   // 0x005a4a30 (re-typed on purpose: the caller's rect type and short flags kept)
                    text->Text, tr, *(CXRect_dsp*)&clip, color, flags, 0);
                if (dr < 0) {
                    TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SidlScreenWnd.cpp", 0x163);   // 0x005a8e00; 0x0062a790; 0x0062a7a0
                    ret = -1;
                    goto done;
                }
            }
        }
        break;
    }
    case 3:
    {
        CXRect_dsp* res = ((CXRect_dsp* (__cdecl*)(CXRect_dsp*, CScreenPieceTemplate*, CXRect_dsp))&CSidlScreenWnd::CalculateSidlPieceCoordinates)(&r3, pPiece, *(CXRect_dsp*)&rect);   // 0x0056f0f0 (the header's static member, called in this file's own (out, piece, rect by value) form)
        CXRect_dsp ar;
        ar.x1 = res->x1;
        ar.y1 = res->y1;
        ar.x2 = res->x2;
        ar.y2 = res->y2;
        CTextureAnimation* anim = ((CStaticAnimationTemplate*)pPiece)->Animation;   // type 3: a static animation piece
        if (anim != 0) {
            int dr = anim->Draw(*(CXRect*)&(ar), *(CXRect*)&(*(CXRect_dsp*)&clip), -1, 0xff000000); // 0x00596140
            if (dr < 0) {
                TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SidlScreenWnd.cpp", 0x16e);   // 0x005a8e00; 0x0062a790; 0x0062a7a0
                ret = -1;
                goto done;
            }
        }
    }
    }
    ret = 0;
done:
    return ret;
}
#pragma optimize("", on)
