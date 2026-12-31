// CEditboxTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057f830 calls the CControlTemplate ctor); `new 0x70`; vtable 0x005eace0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CEDITBOXTEMPLATE_H
#define CEDITBOXTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamEditbox;   // the ctor's parameter
class CEditboxTemplate : public CControlTemplate {   // vtable 0x005eace0
public:

    CEditboxTemplate(CParamEditbox* params);   // 0x0057f830 (Mac: CEditboxTemplate(CParamEditbox*))

    unsigned char Style_Multiline;        // +0x6C  XML Style_Multiline
};                                                                // 0x70 bytes

#endif // CEDITBOXTEMPLATE_H
