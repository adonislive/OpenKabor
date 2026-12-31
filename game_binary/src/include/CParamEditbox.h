// CParamEditbox.h -- shared class header.
// Base CParamControl (the ctor 0x005be5a0 calls the CParamControl ctor); `new 0xec`; vtable 0x005eba5c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMEDITBOX_H
#define CPARAMEDITBOX_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamEditbox : public CParamControl {   // vtable 0x005eba5c
public:
    CParamEditbox& operator=(const CParamEditbox& src);                       // 0x005b1890 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005be780 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005be790 (override of CParamControl::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005be7e0 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005be820 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005be860 (override of CParamControl::WriteToXMLSOM)

    CParamEditbox();                                                      // 0x005be5a0
    bool  Style_Multiline;                                                    // +0xE8 XML key "Style_Multiline" (the ctor sets 0)
};                                                                // 0xEC bytes

#endif // CPARAMEDITBOX_H
