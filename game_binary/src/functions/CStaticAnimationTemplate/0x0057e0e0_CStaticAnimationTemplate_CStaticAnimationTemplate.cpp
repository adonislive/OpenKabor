// 0x0057e0e0 CStaticAnimationTemplate::CStaticAnimationTemplate
// The RuntimeTypes append (ArrayClass2<int>::Assure 0x005706f0 inlined) is read through the pointer local `a`, as in
// the CStaticTextTemplate ctor 0x0057e280. The Animation store stays an if / else pair: the file's earlier notes record
// that the pre-zeroed form (Animation = 0; if (initParams) ...) came out 2 bytes off.

#include "CScreenPieceTemplate.h"   // the real base
#include "CParamStaticAnimation.h"   // the parameter's class
#include "CSidlManager.h"
class CTextureAnimation;

// Left on purpose (measured, on the CStaticTextTemplate ctor 0x0057e280): CStaticScreenPieceTemplate and
// CStaticAnimationTemplate are local copies of their headers with their field names, because this file emits the
// compiler-generated ~CStaticScreenPieceTemplate / ~CStaticAnimationTemplate the link keeps at 0x0057e0d0 (dedefine.txt:
// the group's keeper). CStaticScreenPieceTemplate.h declares that dtor, so on the real headers the file emits none of it.
// Left on purpose: CStaticScreenPieceTemplate -- see the note above.
struct CStaticScreenPieceTemplate : CScreenPieceTemplate {   // CStaticScreenPieceTemplate.h without its declared dtor; vtable 0x005eacb4
    CStaticScreenPieceTemplate(CParamStaticScreenPiece* params);   // 0x0057df20
    unsigned char AutoDraw;                    // +0x60
};

// Left on purpose: CStaticAnimationTemplate -- see the note above.
struct CStaticAnimationTemplate : CStaticScreenPieceTemplate {   // CStaticAnimationTemplate.h; vtable 0x005eacb8
    CStaticAnimationTemplate(CParamStaticAnimation* initParams);   // 0x0057e0e0
    explicit CStaticAnimationTemplate(int);      // link-steering only, see its definition
    CTextureAnimation* Animation;                // +0x64
};

// Pad so the ctor is not the first function in its object: as the first, VC6 writes the shared SEH epilogue twice
// (19 bytes more) instead of sharing it with a jmp.
extern "C" void g_ctx_pad_CStaticAnimationTemplate_CStaticAnimationTemplate(void) { }   // 0x0057e0e0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real ctor, so VC6
// emits the vtable and its compiler-generated dtor right after it, ahead of the real ctor, as eqgame has it; /OPT:REF drops it.
CStaticAnimationTemplate::CStaticAnimationTemplate(int) : CStaticScreenPieceTemplate((CParamStaticScreenPiece*)0) {}

CStaticAnimationTemplate::CStaticAnimationTemplate(CParamStaticAnimation* initParams) : CStaticScreenPieceTemplate(initParams)  // 0x0057e0e0
{
    ArrayClass2<int>* a = &RuntimeTypes;
    int elemCount = a->Count;
    if (elemCount >= 0) {
        int requiredSize = elemCount + 1;
        if (a->Valid != 0 && requiredSize > 0) {
            requiredSize = ((requiredSize - 1) >> a->PageShift) + 1;
            if (requiredSize > a->PageCount) {
                int** newArr = (int**)::operator new(requiredSize * 4);  // 0x005c675d
                if (newArr == 0) {
                    a->Valid = 0;
                } else {
                    int pageIndex = 0;
                    if (a->PageCount > 0) {
                        do {
                            pageIndex++;
                            newArr[pageIndex - 1] = a->Pages[pageIndex - 1];
                        } while (pageIndex < a->PageCount);
                    }

                    pageIndex = a->PageCount;
                    if (pageIndex < requiredSize) {
                        int** p = newArr + pageIndex;
                        while (pageIndex < requiredSize) {
                            int* nb = (int*)::operator new(a->PageSize << 2);  // 0x005c675d
                            *p = nb;
                            if (nb == 0) {
                                a->Valid = 0;
                                break;
                            }
                            pageIndex++;
                            p++;
                        }
                    }
                    if (a->Valid != 0) {
                        ::operator delete(a->Pages);  // 0x005c63b3
                        a->Pages = newArr;
                        a->PageCount = requiredSize;
                    }
                }
            }
            if (a->Valid == 0) {
                int freeIndex = 0;
                if (a->PageCount > 0) {
                    do {
                        ::operator delete(a->Pages[freeIndex]);  // 0x005c63b3
                        freeIndex++;
                    } while (freeIndex < a->PageCount);
                }
                ::operator delete(a->Pages);  // 0x005c63b3
                a->Pages = 0;
                a->PageCount = 0;
                a->Count = 0;
            }
        }
        if (a->Valid != 0) {
            a->Count = elemCount + 1;
        }
        if (a->Valid != 0) {
            a->Pages[elemCount >> a->PageShift][a->PageMask & elemCount] = 0x10;   // this class's id
        }
    }
    if (initParams == 0) {
        Animation = 0;
    } else {
        Animation = g_pSidlManager->FindAnimation(initParams->Animation);   // 0x00809dbc; 0x0059b270
    }
}
#pragma optimize("", on)
