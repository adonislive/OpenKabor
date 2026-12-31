#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0057e680 CStaticHeaderTemplate::CStaticHeaderTemplate
// The RuntimeTypes append (ArrayClass2<int>::Assure 0x005706f0 inlined) is read through the pointer local `a`, as in
// the CStaticTextTemplate ctor 0x0057e280 (it keeps the vptr store ahead of the Count load).

#include "CScreenPieceTemplate.h"   // the real base
#include "CParamStaticHeader.h"   // the parameter's class
#include "CSidlManager.h"           // FindFrameDraw 0x0059b320, GetD3DCOLOR 0x005971f0
class CTAFrameDraw;

#pragma optimize("t", on)

// Left on purpose (measured, on the CStaticTextTemplate ctor 0x0057e280): CStaticScreenPieceTemplate and
// CStaticHeaderTemplate are local copies of their headers with their field names, because this file emits the
// compiler-generated ~CStaticScreenPieceTemplate (0x0057e0d0) for dedefine.txt to redirect onto the group's keeper
// ??1CStaticAnimationTemplate. CStaticScreenPieceTemplate.h declares that dtor, so on the real headers the file emits none.
// Left on purpose: CStaticScreenPieceTemplate -- see the note above.
struct CStaticScreenPieceTemplate : CScreenPieceTemplate {   // CStaticScreenPieceTemplate.h without its declared dtor; vtable 0x005eacb4
    CStaticScreenPieceTemplate(CParamStaticScreenPiece* params);   // 0x0057df20
    unsigned char AutoDraw;                    // +0x60
};

// Left on purpose: CStaticHeaderTemplate -- see the note above.
struct CStaticHeaderTemplate : CStaticScreenPieceTemplate {   // CStaticHeaderTemplate.h; vtable 0x005eacc4
    CStaticHeaderTemplate(CParamStaticHeader* initParams);    // 0x0057e680
    CTAFrameDraw* FrameTemplate;               // +0x64
    CXStr         TextReference;               // +0x68
    unsigned long HeaderTextColor;             // +0x6C
};

CStaticHeaderTemplate::CStaticHeaderTemplate(CParamStaticHeader* initParams) : CStaticScreenPieceTemplate(initParams)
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
            a->Pages[elemCount >> a->PageShift][a->PageMask & elemCount] = 0x13;   // this class's id
        }
    }
    if (initParams == 0) {
        FrameTemplate = 0;
        HeaderTextColor = (unsigned long)-1;
    } else {
        FrameTemplate = g_pSidlManager->FindFrameDraw(initParams->FrameTemplate);   // 0x00809dbc; 0x0059b320
        TextReference = initParams->TextReference;
        HeaderTextColor = CSidlManager::GetD3DCOLOR(initParams->TextColor);   // 0x005971f0
    }
}
#pragma optimize("", on)
