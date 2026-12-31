// CParamSTMLbox.h -- shared class header.
// Base CParamControl (the ctor 0x005bf030 calls the CParamControl ctor); `new 0xe8`; vtable 0x005ebaa4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSTMLBOX_H
#define CPARAMSTMLBOX_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSTMLbox : public CParamControl {   // vtable 0x005ebaa4
public:
    virtual int GetStreamSize();                                              // 0x005bf210 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bf220 (override of CParamControl::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bf240 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bf260 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bf270 (override of CParamControl::WriteToXMLSOM)

    CParamSTMLbox();                                                      // 0x005bf030
};                                                                // 0xE8 bytes

#endif // CPARAMSTMLBOX_H
