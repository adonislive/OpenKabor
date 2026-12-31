// 0x0057ec00 CListboxTemplate::CListboxTemplate
// CListboxTemplate's dtor is compiler-generated (measured: the binary's 0x0057ee40 stores no vtable, which VC6 does only in an
// implicit dtor) -- this file's object emits it with the vtable and the scalar deleting dtor: ??1CListboxTemplate@@UAE@XZ is
// 0x0057ee40, ??_GCListboxTemplate@@UAEPAXI@Z is 0x0057edb0 (compiler_generated.txt, this file as producer).
// templateData is the CParamListbox: its Columns (ArrayClass2<CParamListboxColumn>) and OwnerDraw.
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
#include "ArrayClass.h"   // ArrayClass<CListboxColumnTemplate>::Assure 0x00580c00
// 0x0057ec00
#pragma optimize("t", on)


#include "CXStr.h"
#include "CParamListbox.h"   // templateData's class: its Columns and OwnerDraw
#include "CControlTemplate.h"   // the real bases

// Left on purpose (measured): CListboxColumnTemplate, TabArray and CListboxTemplate are local copies of
// CListboxTemplate.h's (same layout and names) because Columns' out-of-line dtor must be TabArray's: on the header's classes
// (ArrayClass<CListboxColumnTemplate> Columns) the ctor and ~CListboxTemplate come out the same, but the array dtor becomes
// ArrayClass.h's 29-byte form plus a separate 75-byte ??_ECListboxColumnTemplate, where eqgame keeps this object's 64-byte one
// (0x00580bc0; the CScreenTemplate file's key).
class CListboxColumnTemplate {   // CListboxTemplate.h's column class (0x14 B): the local filled from the template AND the Columns
                                 // element. One name for the three EH dtor copies at 0x0057edd0
public:
    int           Header;       // +0x00  (CListboxColumnTemplate::Header, a CTAFrameDraw*)
    CXStr         Heading;      // +0x04
    int           Width;        // +0x08
    char          Sortable;     // +0x0C
    CXStr         DataType;     // +0x10
    CListboxColumnTemplate(CParamListboxColumn* tmpl);  // 0x0057eb60
};

struct TabArray {               // ArrayClass<CListboxColumnTemplate> (ArrayClass.h) with the dtor body eqgame has, see above
    void* data;                 // +0
    int count;                  // +4
    int alloc;                  // +8
    char flag;                  // +0xc
    TabArray() { data = 0; count = 0; alloc = 0; flag = 1; }
    ~TabArray() {               // inline: part of the compiler-generated ~CListboxTemplate (0x0057ee40)
        CListboxColumnTemplate* tmp = (CListboxColumnTemplate*)data;
        delete[] tmp;
        data = 0;
        alloc = 0;
        count = 0;
    }
};

// Left on purpose: CListboxTemplate -- see the note above class CListboxColumnTemplate (measured: the Columns array's dtor).
struct CListboxTemplate : CControlTemplate {   // CListboxTemplate.h's class with the Columns array above (vtable 0x005eaccc)
    TabArray      Columns;      // +0x6C
    unsigned char OwnerDraw;    // +0x7C
    CListboxTemplate(CParamListbox* templateData);   // 0x0057ec00 (Mac: CListboxTemplate(CParamListbox*))
};

// Pad before the ctor (it is not first in its object), so the 21-byte SEH epilogue is shared (mov eax, ebx; jmp), not written
// again into the null arm (16 bytes more).
extern "C" void g_ctx_pad_CListboxTemplate_CListboxTemplate(void) { }   // 0x0057ec00; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

// Reading the shift through a by-pointer formal gives the array pointer the one extra
// IL reference that ranks it above `this` for a saved register, as in the original.
// It sits inside the array pointer's own live range, so it costs no bytes.
__forceinline int ArrayShift(ArrayClass2<int>* a) { return a->PageShift; }

// 0x0057ee40 = ??1CListboxTemplate@@UAE@XZ, this file's compiler-generated dtor (compiler_generated.txt)
// 0x0057edb0 = ??_GCListboxTemplate@@UAEPAXI@Z, this file's compiler-generated scalar deleting dtor (compiler_generated.txt)

CListboxTemplate::CListboxTemplate(CParamListbox* templateData) : CControlTemplate(templateData)
{
    TabArray* ta = &Columns;
    ArrayClass2<int>* ar = &RuntimeTypes;

    // (the compiler stores ??_7CListboxTemplate@@6B@ (0x005eaccc) after the mem-initializers)

    int c = ar->Count;
    if (c >= 0) {
        ar->Assure(c + 1);   // 0x005706f0
        if (ar->Valid != 0) {
            ar->Count = c + 1;
        }
        if (ar->Valid != 0) {
            ar->Pages[c >> ArrayShift(ar)][ar->PageMask & c] = 0x16;   // this class's id
        }
    }

    if (templateData == 0) {
        OwnerDraw = 0;
    } else {
    OwnerDraw = templateData->OwnerDraw;
    int i = 0;
    if (templateData->Columns.Count > 0) {
        do {
        int idx = i >> templateData->Columns.PageShift;
        int m = templateData->Columns.PageMask & i;
        CParamListboxColumn* addr = &templateData->Columns.Pages[idx][m];
        CListboxColumnTemplate local(addr);
        int cnt = ta->count;
        if (cnt >= 0) {
            ((ArrayClass<CListboxColumnTemplate>*)ta)->Assure(cnt + 1);   // 0x00580c00
            if (ta->data != 0) {
                ta->count = cnt + 1;
            }
            if (ta->data != 0) {
                CListboxColumnTemplate* e = &((CListboxColumnTemplate*)ta->data)[cnt];
                e->Header = local.Header;
                e->Heading = local.Heading;
                e->Width = local.Width;
                e->Sortable = local.Sortable;
                e->DataType = local.DataType;
            }
        }
        } while (++i < templateData->Columns.Count);
    }
    }
}

#pragma optimize("", on)
