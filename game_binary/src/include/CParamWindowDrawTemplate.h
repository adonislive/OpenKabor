// CParamWindowDrawTemplate.h -- shared class header.
// Base CParamClass (the ctor 0x005b6fa0 calls the CParamClass ctor); `new 0x4a8`; vtable 0x005eb154.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMWINDOWDRAWTEMPLATE_H
#define CPARAMWINDOWDRAWTEMPLATE_H

#include "CParamClass.h"
#include "CParamScrollbarDrawTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamWindowDrawTemplate : public CParamClass {   // vtable 0x005eb154
public:
    virtual int GetStreamSize();                                              // 0x005b70c0 (override of CParamClass::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b7140 (override of CParamClass::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b71e0 (override of CParamClass::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b7280 (override of CParamClass::ReadFromXMLSOM; vtable slot 4)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b7a40 (override of CParamClass::WriteToXMLSOM)

    CParamWindowDrawTemplate();                                               // 0x005b6fa0
    virtual ~CParamWindowDrawTemplate() {}                                    // dtor 0x00597f70, deleting 0x005981b0 (compiler-generated from the ctor file)

    int   Background;                                                         // +0x20 XML key "Background" (an object id: class << 16 | item)
    CParamScrollbarDrawTemplate VSBTemplate;                                  // +0x24 XML key "VSBTemplate"
    CParamScrollbarDrawTemplate HSBTemplate;                                  // +0x188 XML key "HSBTemplate"
    CParamButtonDrawTemplate CloseBox;                                        // +0x2EC XML key "CloseBox"
    CParamButtonDrawTemplate MinimizeBox;                                     // +0x334 XML key "MinimizeBox"
    CParamButtonDrawTemplate TileBox;                                         // +0x37C XML key "TileBox"
    CParamFrameTemplate      Border;                                          // +0x3C4 XML key "Border"
    CParamFrameTemplate      Titlebar;                                        // +0x428 XML key "Titlebar"
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x48C the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here) (its Reset 0x005922d0)
};                                                                // 0x4A8 bytes

#endif // CPARAMWINDOWDRAWTEMPLATE_H
