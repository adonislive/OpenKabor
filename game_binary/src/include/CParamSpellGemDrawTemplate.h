// CParamSpellGemDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b5850 calls the CParamClass ctor); `new 0x2c`; vtable 0x005eb984.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSPELLGEMDRAWTEMPLATE_H
#define CPARAMSPELLGEMDRAWTEMPLATE_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSpellGemDrawTemplate : public CParamClass {   // vtable 0x005eb984
public:
    CParamSpellGemDrawTemplate& operator=(const CParamSpellGemDrawTemplate& src); // 0x005afda0 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005b5940 (override of CParamClass::GetStreamSize; vtable 0x005eb984 slot 1, eqgame.exe)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b5950 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b59a0 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b59f0 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b5ae0 (override of CParamClass::WriteToXMLSOM)

    CParamSpellGemDrawTemplate();                                             // 0x005b5850
    virtual ~CParamSpellGemDrawTemplate();                                    // 0x005b58d0 (scalar deleting dtor 0x005b58b0; vtable slot 0)
    int   Holder;                     // +0x20 XML key "Holder" (an object id: class << 16 | item)
    int   Background;                 // +0x24 XML key "Background" (an object id: class << 16 | item)
    int   Highlight;                  // +0x28 XML key "Highlight" (an object id: class << 16 | item)
};                                                                // 0x2C bytes

#endif // CPARAMSPELLGEMDRAWTEMPLATE_H
