// CParamInvSlot.h -- shared class header.
// Base CParamControl (the ctor 0x005be100 calls the CParamControl ctor); `new 0xf8`; vtable 0x005eba44.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMINVSLOT_H
#define CPARAMINVSLOT_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamInvSlot : public CParamControl {   // vtable 0x005eba44
public:
    CParamInvSlot& operator=(const CParamInvSlot& src);                       // 0x005b16f0 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005be2f0 (override of CParamControl::GetStreamSize; vtable 0x005eba44 slot 1, eqgame.exe)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005be300 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005be370 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005be3e0 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005be4c0 (override of CParamControl::WriteToXMLSOM)

    CParamInvSlot();                                                      // 0x005be100
    int   EQType;                                                             // +0xE8 XML key "EQType" (the ctor sets 0)
    int   Background;                                                         // +0xEC XML key "Background" (an object id: class << 16 | item) (0)
    int   ItemOffsetX;                                                        // +0xF0 XML key "ItemOffsetX" (0)
    int   ItemOffsetY;                                                        // +0xF4 XML key "ItemOffsetY" (0)
};                                                                // 0xF8 bytes

#endif // CPARAMINVSLOT_H
