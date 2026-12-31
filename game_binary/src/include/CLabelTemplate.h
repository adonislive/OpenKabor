// CLabelTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057fc60 calls the CControlTemplate ctor); `new 0x74`; vtable 0x005eace8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CLABELTEMPLATE_H
#define CLABELTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamLabel;   // the ctor's parameter
class CLabelTemplate : public CControlTemplate {   // vtable 0x005eace8
public:

    CLabelTemplate(CParamLabel* params);   // 0x0057fc60 (Mac: CLabelTemplate(CParamLabel*))

    unsigned char NoWrap;                 // +0x6C  XML NoWrap
    unsigned char AlignRight;             // +0x6D  XML AlignRight
    unsigned char AlignCenter;            // +0x6E  XML AlignCenter
    int           EQType;                 // +0x70  XML EQType
};                                                                // 0x74 bytes

#endif // CLABELTEMPLATE_H
