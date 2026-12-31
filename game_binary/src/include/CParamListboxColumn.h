// CParamListboxColumn.h -- shared class header.
// Base CParamClass (the ctor 0x005baf70 calls the CParamClass ctor); `new 0x34`; vtable 0x005eb9e4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMLISTBOXCOLUMN_H
#define CPARAMLISTBOXCOLUMN_H

#include "CParamClass.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamListboxColumn : public CParamClass {   // vtable 0x005eb9e4
public:
    CParamListboxColumn& operator=(const CParamListboxColumn& src);           // 0x005b0db0 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bafe0 (override of CParamClass::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bb010 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bb080 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bb0f0 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bb1e0 (override of CParamClass::WriteToXMLSOM)

    CParamListboxColumn();                                                    // 0x005baf70 (ArrayClass2<CParamListboxColumn>::Assure 0x005c1720 news pages of them)
    virtual ~CParamListboxColumn();                                           // 0x005c18a0 (vector deleting 0x005c1950, slot 0)

    int   Header;                                                             // +0x20 XML key "Header" (an object id: class << 16 | item)
    CXStr Heading;                                                            // +0x24 XML key "Heading" (dtor 0x005c18a0)
    int   Width;                                                              // +0x28 XML key "Width"
    char  Sortable;                                                           // +0x2C XML key "Sortable"
    CXStr DataType;                                                           // +0x30 XML key "DataType" (dtor 0x005c18a0)
};                                                                // 0x34 bytes

#endif // CPARAMLISTBOXCOLUMN_H
