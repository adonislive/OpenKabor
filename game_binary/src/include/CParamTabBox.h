// CParamTabBox.h -- shared class header.
// Base CParamControl (the ctor 0x005c0450 calls the CParamControl ctor); `new 0x10c`; vtable 0x005ebaec.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMTABBOX_H
#define CPARAMTABBOX_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamTabBox : public CParamControl {   // vtable 0x005ebaec
public:
    CParamTabBox& operator=(const CParamTabBox& src);                         // 0x005b20e0 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005c06f0 (override of CParamControl::GetStreamSize; vtable slot 1)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005c0720 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005c0770 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005c07c0 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005c08c0 (override of CParamControl::WriteToXMLSOM)
    CParamTabBox();                                                           // 0x005c0450

    virtual ~CParamTabBox();                                                  // 0x005c0560 (deleting 0x005c0540)

    int   TabBorderTemplate;                                                  // +0xE8 XML key "TabBorderTemplate" (an object id: class << 16 | item) (the ctor sets 0)
    int   PageBorderTemplate;                                                 // +0xEC XML key "PageBorderTemplate" (an object id: class << 16 | item) (the ctor sets 0)
    ArrayClass2<int> Pages;                                                   // +0xF0 XML key "Pages", the pages' object ids
};                                                                // 0x10C bytes

#endif // CPARAMTABBOX_H
