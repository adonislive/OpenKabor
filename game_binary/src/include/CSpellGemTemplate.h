// CSpellGemTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057f440 calls the CControlTemplate ctor); `new 0x84`; vtable 0x005eacd8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSPELLGEMTEMPLATE_H
#define CSPELLGEMTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CSpellGemDrawTemplate.h"

class CParamSpellGem;   // the ctor's parameter
class CSpellGemTemplate : public CControlTemplate {   // vtable 0x005eacd8
public:

    CSpellGemTemplate(CParamSpellGem* params);   // 0x0057f440 (Mac: CSpellGemTemplate(CParamSpellGem*))

    CSpellGemDrawTemplate SpellGemDrawTemplate;   // +0x6C  XML SpellGemDrawTemplate
    int SpellIconOffsetX;                         // +0x7C  XML SpellIconOffsetX
    int SpellIconOffsetY;                         // +0x80  XML SpellIconOffsetY
};                                                                // 0x84 bytes

#endif // CSPELLGEMTEMPLATE_H
