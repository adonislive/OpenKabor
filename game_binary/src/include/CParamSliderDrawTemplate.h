// CParamSliderDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b7fd0 calls the CParamClass ctor); `new 0x90`; vtable 0x005eb184.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSLIDERDRAWTEMPLATE_H
#define CPARAMSLIDERDRAWTEMPLATE_H

#include "CParamClass.h"
#include "CParamButtonDrawTemplate.h"
class CXMLSOMCursor;   // the saved cursors' element (forward: the array's pages are pointers)
#include "ArrayClass2.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamSliderDrawTemplate : public CParamClass {   // vtable 0x005eb184
public:
    CParamSliderDrawTemplate();                                               // 0x005b7fd0
    virtual ~CParamSliderDrawTemplate();                                      // 0x005985f0
    CParamSliderDrawTemplate& operator=(const CParamSliderDrawTemplate& src); // 0x005b06d0 (written out: the fields one by one, the cursor array inline)
    virtual int GetStreamSize();                                              // 0x005b8080 (override of CParamClass::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b80a0 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b8100 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b8160 (override of CParamClass::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b8450 (override of CParamClass::WriteToXMLSOM; vtable slot 5)

    CParamButtonDrawTemplate Thumb;    // +0x20 XML key "Thumb" (read by its own ReadFromXMLSOM)
    int Background;                    // +0x68 XML key "Background" (an object id: class << 16 | item)
    int EndCapRight;                   // +0x6C XML key "EndCapRight" (an object id: class << 16 | item)
    int EndCapLeft;                    // +0x70 XML key "EndCapLeft" (an object id: class << 16 | item)
    ArrayClass2<CXMLSOMCursor> SavedCursors; // +0x74 the saved cursor stack (scratch: ReadFromXMLSOM keeps the document's cursors here while it searches the children)
};                                                                // 0x90 bytes

#endif // CPARAMSLIDERDRAWTEMPLATE_H
