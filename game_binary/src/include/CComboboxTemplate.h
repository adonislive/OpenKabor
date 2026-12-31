// CComboboxTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x00580090 calls the CControlTemplate ctor); `new 0xb8`; vtable 0x005eacf0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCOMBOBOXTEMPLATE_H
#define CCOMBOBOXTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CButtonDrawTemplate.h"
#include "ArrayClass2.h"

class CParamCombobox;   // the ctor's parameter
class CComboboxTemplate : public CControlTemplate {   // vtable 0x005eacf0
public:
    CComboboxTemplate(CParamCombobox* params);   // 0x00580090 (Mac: CComboboxTemplate(CParamCombobox*))

    int                 ListHeight;       // +0x6C  XML ListHeight
    CButtonDrawTemplate Button;           // +0x70  XML Button
    ArrayClass2<CXStr>  Choices;          // +0x9C  XML Choices
};                                                                // 0xB8 bytes

#endif // CCOMBOBOXTEMPLATE_H
