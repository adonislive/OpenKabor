// CInvSlotTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057f5f0 calls the CControlTemplate ctor); `new 0x7c`; vtable 0x005eacdc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINVSLOTTEMPLATE_H
#define CINVSLOTTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
class CTextureAnimation;

class CParamInvSlot;   // the ctor's parameter
class CInvSlotTemplate : public CControlTemplate {   // vtable 0x005eacdc
public:

    CInvSlotTemplate(CParamInvSlot* params);   // 0x0057f5f0 (Mac: CInvSlotTemplate(CParamInvSlot*))

    CTextureAnimation* Background;        // +0x6C  FindAnimation of the XML Background (CParamInvSlot +0xEC)
    int EQType;                           // +0x70  XML EQType (+0xE8): the slot id
    int ItemOffsetX;                      // +0x74  XML ItemOffsetX (+0xF0); CInvSlotWnd +0x104
    int ItemOffsetY;                      // +0x78  XML ItemOffsetY (+0xF4); CInvSlotWnd +0x108
};                                                                // 0x7C bytes

#endif // CINVSLOTTEMPLATE_H
