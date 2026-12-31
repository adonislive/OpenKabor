// 0x00580090 CComboboxTemplate::CComboboxTemplate
// CComboboxTemplate's dtor 0x005802a0 is compiler-generated (no vtable store in the binary's) -- this file's object emits it
// with the vtable and the scalar deleting dtor 0x00580280 (compiler_generated.txt, this file as producer).
// (the bases are the real CControlTemplate / CScreenPieceTemplate -- were local copies with an ArrayClass2_uilv
// view of RuntimeTypes; the button draw template is read on the real CButtonDrawTemplate -- was the view SidlTemplate_uilv;
// the manager is the real CSidlManager -- was the stand-in CSidlMgr_uilv; the strings are CXStr -- was the copy CXStr_uilv)
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0, ArrayClass2<CXStr>::Assure 0x00578880, GetElementRefIdx 0x00591cd0
// SEH frame, /Ot; the 11 ints at +0x70..+0x98 zeroed

#include "CXStr.h"
#include "CControlTemplate.h"      // the real bases
#include "CButtonDrawTemplate.h"   // what FindButtonDrawTemplate returns
#include "CParamCombobox.h"       // the parameter's class

// Left on purpose: Button and Choices are local copies of CButtonDrawTemplate and ArrayClass2<CXStr> with their
// field names. Button's ctor zeroes the eleven ints as one batch (so the Choices init lands after them, as eqgame has it) and
// takes its own EH state; Choices has the layout and dtor of this class's compiler-generated dtor 0x005802a0 (its member dtor).

// ---- Button @0x70: CButtonDrawTemplate's Name rep + its ten animations, zeroed as ONE contiguous 11-store batch
#pragma optimize("t", on)
struct NameBlock_uilv {   // CButtonDrawTemplate (CButtonDrawTemplate.h) with its field names, as ints
    int NameRep;                                     // +0x00 (0x70) Name
    int Normal, Pressed, Flyby, Disabled, PressedFlyby;                            // +0x04..+0x14
    int NormalDecal, PressedDecal, FlybyDecal, DisabledDecal, PressedFlybyDecal;   // +0x18..+0x28
    NameBlock_uilv() {
        NameRep = 0; Normal = 0; Pressed = 0; Flyby = 0;
        Disabled = 0; PressedFlyby = 0; NormalDecal = 0; PressedDecal = 0;
        FlybyDecal = 0; DisabledDecal = 0; PressedFlybyDecal = 0;
    }
    ~NameBlock_uilv() {
        if (NameRep) ((CXStr*)&NameRep)->FreeRep(NameRep);   // 0x00575dc0
        NameRep = 0;
    }
};
#pragma optimize("", on)

// ---- Choices @0x9c: ArrayClass2<CXStr>; its page table part (@0xa8) is the destructible sub-object (as the dtor 0x005802a0)
struct PagedArray_uilv {   // ArrayClass2<CXStr> +0x0C..+0x18, the dtor file 0x005802a0's layout and dtor
    CXStr** Pages;   // +0x00 (0xa8)
    int   Count;     // +0x04 (0xac)
    int   PageCount; // +0x08 (0xb0)
    ~PagedArray_uilv() {
        CXStr** pp;
        for (int i = 0; i < PageCount; i++) {
            CXStr* p = Pages[i];
            delete[] p;   // 0x005c64b0 / 0x00402247 / 0x005c63b3 (the inline vector delete)
        }
        pp = Pages;
        ::operator delete(pp);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

// Left on purpose (measured): StrArr_uilv (with PagedArray_uilv) is a local copy of ArrayClass2<CXStr>. As ArrayClass2.h's
// ArrayClass2<CXStr> the ctor's code is the same, but the exe is not: 0 of 4 in five forms (its dtor implicit, specialized before or
// after the ctor, the object's sections re-ordered, the link facts kept or moved), the same 63,410 .text bytes each time (in the map
// compared, 159 folded groups keep another object's copy, e.g. 0x00570af0's).
struct StrArr_uilv {   // ArrayClass2<CXStr> (ArrayClass2.h) with its field names
    int  PageSize;            // +0x00 (0x9c)
    int  PageMask;            // +0x04 (0xa0)
    int  PageShift;           // +0x08 (0xa4)
    PagedArray_uilv PageTable;    // +0x0c (0xa8) -- destructible
    char Valid;               // +0x18 (0xb4)
    StrArr_uilv() {                                  // init in ctor -> defers EH state-2 write
        int zero = 0;                                // the paged array's init, as in CParamScreen::CParamScreen 0x005c09c0
        PageSize = 1;
        PageShift = zero;                            // the promoted counter (PageShift, as in 0x005c09c0)
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 0x20);
        PageMask = PageSize - 1;
        PageTable.Pages = 0;       // 0xa8
        PageTable.Count = 0;       // 0xac
        PageTable.PageCount = 0;   // 0xb0
        Valid = 1;
    }
};

// ---- CComboboxTemplate.h's class with Button / Choices as above (vtable 0x005eacf0); dtor implicit
// Left on purpose: CComboboxTemplate -- see the note above NameBlock_uilv (its Button / Choices members).
struct CComboboxTemplate : CControlTemplate {
    int            ListHeight;    // +0x6c
    NameBlock_uilv Button;        // +0x70..+0x98
    StrArr_uilv    Choices;       // +0x9c..+0xb4 (0xB8 bytes in all, as CComboboxTemplate.h)

    CComboboxTemplate(CParamCombobox* initParams);   // 0x00580090 (Mac: CComboboxTemplate(CParamCombobox*))
};

#pragma optimize("t", on)

#include "CSidlManager.h"
// 0x005802a0 = ??1CComboboxTemplate@@UAE@XZ, this file's compiler-generated dtor (compiler_generated.txt)
// 0x00580280 = ??_GCComboboxTemplate@@UAEPAXI@Z, this file's compiler-generated scalar deleting dtor (compiler_generated.txt)

// 0x00580090
CComboboxTemplate::CComboboxTemplate(CParamCombobox* initParams)
    : CControlTemplate(initParams)
{
    NameBlock_uilv* p = &Button;   // Button zeroed by NameBlock_uilv's ctor; its ten animations are set through p below

    StrArr_uilv* sap = &Choices;   // Choices initialized by StrArr_uilv's ctor

    // (the compiler stores ??_7CComboboxTemplate@@6B@ (0x005eacf0) after the mem-initializers)

    ArrayClass2<int>* acp = &RuntimeTypes;
    int currentIndex = acp->Count;
    if (currentIndex >= 0) {
        acp->Assure(currentIndex + 1);   // 0x005706f0
        if (acp->Valid) {
            acp->Count = currentIndex + 1;
        }
        if (acp->Valid) {
            int* arrayElement = &acp->GetElementRefIdx(currentIndex);   // 0x00591cd0
            *arrayElement = 0x1f;   // this class's id
        }
    }

    if (initParams) {
        CButtonDrawTemplate* st = g_pSidlManager->FindButtonDrawTemplate(initParams->Button);   // 0x00809dbc; 0x0059ba50
        if (st) {
            ((CXStr*)(&Button))->operator=(st->Name);   // 0x00576140
            p->Normal = (int)st->Normal;
            p->Pressed = (int)st->Pressed;
            p->Flyby = (int)st->Flyby;
            p->Disabled = (int)st->Disabled;
            p->PressedFlyby = (int)st->PressedFlyby;
            p->NormalDecal = (int)st->NormalDecal;
            p->PressedDecal = (int)st->PressedDecal;
            p->FlybyDecal = (int)st->FlybyDecal;
            p->DisabledDecal = (int)st->DisabledDecal;
            p->PressedFlybyDecal = (int)st->PressedFlybyDecal;
        }
        ListHeight = initParams->ListHeight;

        int i = 0;
        if (initParams->Choices.Count > 0) {
            do {
                int shift_ = initParams->Choices.PageShift;
                int mask_  = initParams->Choices.PageMask;
                CXStr* itemText = &initParams->Choices.Pages[i >> shift_][i & mask_];
                int count = sap->PageTable.Count;
                if (count >= 0) {
                    ((ArrayClass2<CXStr>*)(sap))->Assure(count + 1); // 0x00578880
                    if (sap->Valid) {
                        sap->PageTable.Count = count + 1;
                    }
                    if (sap->Valid) {
                        CXStr* slot = &sap->PageTable.Pages[count >> sap->PageShift][count & sap->PageMask];
                        slot->operator=(*itemText); // 0x00576140
                    }
                }
                i++;
            } while (i < initParams->Choices.Count);
        }
    }
}
