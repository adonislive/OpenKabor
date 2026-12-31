#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x005808e0 CScreenTemplate::CScreenTemplate(CParamScreen* configData)
// (on the real classes -- was local copies of CScreenPieceTemplate, CControlTemplate (with an ArrayClass2_local
// view of RuntimeTypes), CScreenTemplate (ChildArray for Pieces, its Add written out) and CSidlManager)
#pragma optimize("t", on)
#include "CXStr.h"   // after the pragma: the inline ~CXStr in the compiler-generated dtors
#include "CScreenTemplate.h"
#include "CParamScreen.h"   // the parameter's class
#include "CSidlManager.h"   // FindScreenPieceTemplate 0x0059b3f0

// 0x005808e0
CScreenTemplate::CScreenTemplate(CParamScreen* configData)
    : CControlTemplate(configData)
{
    ArrayClass2<int>* types = &RuntimeTypes;
    int sz = types->Count;
    if (sz >= 0) {
        types->Assure(sz + 1);   // 0x005706f0
        if (types->Valid != 0) {
            types->Count = sz + 1;
        }
        if (types->Valid != 0) {
            types->Pages[sz >> types->PageShift][types->PageMask & sz] = 0x22;   // this class's id
        }
    }

    if (configData != 0) {
        unsigned int styleFlags = 0;
        if (configData->Style_Titlebar) styleFlags = 4;
        if (configData->Style_Closebox) styleFlags |= 8;
        if (configData->Style_Minimizebox) styleFlags |= 0x20;
        if (configData->Style_Border) styleFlags |= 0x40;
        if (configData->Style_Sizable) styleFlags |= 0x200;

        int i = 0;
        Style |= styleFlags;

        if (configData->Pieces.Count > 0) {
            do {
                Pieces.Add(g_pSidlManager->FindScreenPieceTemplate(configData->Pieces.Pages[i >> configData->Pieces.PageShift][configData->Pieces.PageMask & i]));   // 0x00809dbc; 0x0059b3f0
                i++;
            } while (i < configData->Pieces.Count);
        }
    }
}

// Link-steering item, NOT recovered source (owner helper of the de-define row 0x00580b70, a fold group whose real
// name is ArrayClass2<int>'s dtor): eqgame's run after the ctor's ??_G / ~CScreenTemplate holds ~ArrayClass2<int> (ArrayClass2.h's
// body, its int Reset specialization inline), then ~TabArray (the key below). An implicit instantiation would come at the end of
// the file, after the key, so the dtor is written as an explicit specialization, made where written. The helper is never called
// (/OPT:REF drops it); at inline_depth(0) the dtor call stays a call.
template<> inline ArrayClass2<int>::~ArrayClass2() { Reset(); }   // 0x00580b70 (ArrayClass2.h's body)
#pragma inline_depth(0)
void tu_context_005808e0_1(ArrayClass2<int>* p) { p->ArrayClass2<int>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

// Link-steering item, NOT recovered source: eqgame's 0x00580bc0 (after this
// file's functions) is kept from the CListboxTemplate ctor 0x0057ec00's object (class B1: its ~CListboxTemplate inlines the body).
// The same code under a name of its own makes this object emit an identical pick-any copy here; the identical-code fold keeps one
// (the final OBJECT_FIRST re-tune decides). The pointer makes VC6 emit the copy; /OPT:REF drops it.
// Left on purpose: CListboxColumnTemplate declared here for the link-steering item (its dtor 0x0057edd0); CListboxTemplate.h's real header changes this object (measured).
struct CListboxColumnTemplate { char pad[0x14]; ~CListboxColumnTemplate(); };   // CListboxTemplate.h's column class (0x14 B; ctor 0x0057eb60), its dtor 0x0057edd0 declared here
struct dtor_TabArray_key {   // 0x00580bc0's code (0x0057ec00's ~TabArray)
    CListboxColumnTemplate* data; int count; int alloc; char flag;   // ArrayClass<CListboxColumnTemplate> (ArrayClass.h's fields)
    void key();
};
inline void dtor_TabArray_key::key()
{
    CListboxColumnTemplate* tmp = data;
    delete[] tmp;
    data = 0;
    alloc = 0;
    count = 0;
}
__declspec(selectany) void (dtor_TabArray_key::*dtor_TabArray_key_ref)() = &dtor_TabArray_key::key;
