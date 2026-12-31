
// 0x0056f480 CRadioGroup::~CRadioGroup (cleanup destructor)

#include "CXStr.h"

// the class is the header's CRadioGroup (vtable 0x005eaa90; the file's label names it), its
// members now in CRadioGroup.h
#include "CRadioGroup.h"

#pragma optimize("t", on)
// Link-steering item, NOT recovered source: eqgame's ??_GCRadioGroup sits
// right BEFORE this dtor (after 0x0056f420); this object made it after the dtor. The helper below, placed before the dtor, makes
// it here first: the inlined copy ctor stores the vptr, so the vtable and its ??_G come out in the helper's flush. The helper is
// never called (/OPT:REF drops it); 0x0056f390's copy is de-defined.
CRadioGroup* tu_context_0056f480_1(const CRadioGroup* p) { return new CRadioGroup(*p); }   // Link-steering item, NOT recovered source
CRadioGroup::~CRadioGroup() {   // 0x0056f480
    if (ptr) {
        ::operator delete(ptr);  // 0x005c63b3
    }
    ptr = 0;
    field_10 = 0;
    field_0c = 0;
}
#pragma optimize("", on)
