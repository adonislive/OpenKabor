// CParamGaugeDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b5300 calls the CParamClass ctor); `new 0x38`; vtable 0x005eb96c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMGAUGEDRAWTEMPLATE_H
#define CPARAMGAUGEDRAWTEMPLATE_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamGaugeDrawTemplate : public CParamClass {   // vtable 0x005eb96c
public:
    CParamGaugeDrawTemplate& operator=(const CParamGaugeDrawTemplate& src);   // 0x005afd30 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005b5400 (override of CParamClass::GetStreamSize; vtable 0x005eb96c slot 1, eqgame.exe)
    CParamGaugeDrawTemplate();                                                // 0x005b5300
    virtual ~CParamGaugeDrawTemplate();                                       // 0x005b5390 (scalar deleting dtor 0x005b5370; vtable slot 0)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b5410 (override of CParamClass::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b5490 (override of CParamClass::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b5510 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b56b0 (override of CParamClass::WriteToXMLSOM)

    int   Background;                 // +0x20 XML key "Background" (an object id: class << 16 | item)
    int   Fill;                       // +0x24 XML key "Fill" (an object id: class << 16 | item)
    int   Lines;                      // +0x28 XML key "Lines" (an object id: class << 16 | item)
    int   LinesFill;                  // +0x2C XML key "LinesFill" (an object id: class << 16 | item)
    int   EndCapRight;                // +0x30 XML key "EndCapRight" (an object id: class << 16 | item)
    int   EndCapLeft;                 // +0x34 XML key "EndCapLeft" (an object id: class << 16 | item)
};                                                                // 0x38 bytes

#endif // CPARAMGAUGEDRAWTEMPLATE_H
