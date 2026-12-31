// CRadioGroup.h -- shared class header.
// Its ctor is 0x0056f390 CRadioGroup::CRadioGroup (CRadioGroup/0x0056f390_CRadioGroup_CRadioGroup.cpp). The name is MMOBUGS's (EQClasses.h:3759-3767), Mac's and PPC's.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CRADIOGROUP_H
#define CRADIOGROUP_H

#include "CXStr.h"
#include "CXRect.h"

class CRadioGroup {   // vtable 0x005eaa90 (the dtor 0x0056f480 stores it; masked-bytes work)
public:
    virtual ~CRadioGroup();                                                   // 0x0056f480
    CXStr GetName() const;                                                    // 0x0056f420

    // the members the dtor 0x0056f480 writes, names from its former stand-in RadioButtonGroup_f480 (our earlier name; masked-bytes work)
    CXStr name;                                                               // +0x04
    void* ptr;                                                                // +0x08
    int   field_0c;                                                           // +0x0C
    int   field_10;                                                           // +0x10
};

#endif // CRADIOGROUP_H
