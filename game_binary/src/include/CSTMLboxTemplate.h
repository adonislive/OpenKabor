// CSTMLboxTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057fe90 calls the CControlTemplate ctor); `new 0x6c`; vtable 0x005eacec.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTMLBOXTEMPLATE_H
#define CSTMLBOXTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSTMLbox;   // the ctor's parameter
class CSTMLboxTemplate : public CControlTemplate {   // vtable 0x005eacec
public:

    CSTMLboxTemplate(CParamSTMLbox* params);   // 0x0057fe90 (Mac: CSTMLboxTemplate(CParamSTMLbox*))

    // no fields of its own: the type id and the vtable are all it adds
};                                                                // 0x6C bytes

#endif // CSTMLBOXTEMPLATE_H
