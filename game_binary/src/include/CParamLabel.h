// CParamLabel.h -- shared class header.
// Base CParamControl (the ctor 0x005bebf0 calls the CParamControl ctor); `new 0xf0`; vtable 0x005eba8c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMLABEL_H
#define CPARAMLABEL_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamLabel : public CParamControl {   // vtable 0x005eba8c
public:
    CParamLabel& operator=(const CParamLabel& src);                           // 0x005b1b70 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005bede0 (override of CParamControl::GetStreamSize; vtable 0x005eba8c slot 1, eqgame.exe)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bedf0 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bee80 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005beef0 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bef90 (override of CParamControl::WriteToXMLSOM)

    CParamLabel();                                                        // 0x005bebf0
    int   EQType;                                                             // +0xE8 XML key "EQType" (the ctor sets 0)
    bool  NoWrap;                                                             // +0xEC XML key "NoWrap" (0)
    bool  AlignCenter;                                                        // +0xED XML key "AlignCenter" (0)
    bool  AlignRight;                                                         // +0xEE XML key "AlignRight" (0)
};                                                                // 0xF0 bytes

#endif // CPARAMLABEL_H
