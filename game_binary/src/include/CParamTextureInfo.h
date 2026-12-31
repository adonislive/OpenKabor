// CParamTextureInfo.h -- shared class header.
// Base CParamClass (the ctor 0x005b2b80 calls the CParamClass ctor); `new 0x60`; vtable 0x005eb22c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMTEXTUREINFO_H
#define CPARAMTEXTUREINFO_H

#include "CParamClass.h"
#include "CParamSize.h"
class CXMLSOMCursor;   // the saved cursors' element (forward: the array's pages are pointers)
#include "ArrayClass2.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamTextureInfo : public CParamClass {   // vtable 0x005eb22c
public:
    CParamTextureInfo();                                                      // 0x005b2b80
    virtual ~CParamTextureInfo();                                             // 0x00599040
    virtual int GetStreamSize();                                              // 0x005b2c20 (override of CParamClass::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b2c40 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b2c70 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b2ca0 (override of CParamClass::ReadFromXMLSOM; vtable slot 4)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b2fe0 (override of CParamClass::WriteToXMLSOM)

    CParamSize Size;                   // +0x20 XML key "Size" (read by its own ReadFromXMLSOM)
    ArrayClass2<CXMLSOMCursor> SavedCursors; // +0x44 the saved cursor stack (scratch: ReadFromXMLSOM keeps the document's cursors here while it searches the children)
};                                                                // 0x60 bytes

#endif // CPARAMTEXTUREINFO_H
