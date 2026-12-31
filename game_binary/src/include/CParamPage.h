// CParamPage.h -- shared class header.
// Base CParamControl (the ctor 0x005bf740 calls the CParamControl ctor); `new 0x18c`; vtable 0x005ebad4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMPAGE_H
#define CPARAMPAGE_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamPage : public CParamControl {   // vtable 0x005ebad4
public:
    CParamPage& operator=(const CParamPage& src);                             // 0x005b1ee0 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bfae0 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bfb30 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bfbb0 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bfc30 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005c0060 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamPage();                                                             // 0x005bf740
    virtual ~CParamPage() {}                                                  // dtor 0x005bf8c0 (its own vtable stored first: written), deleting 0x005bf8a0

    CXStr      TabText;                                                       // +0xE8 XML key "TabText"
    CParamRGB  TabTextColor;                                                  // +0xEC XML key "TabTextColor"
    CParamRGB  TabTextActiveColor;                                            // +0x11C XML key "TabTextActiveColor"
    int        TabIcon;                                                       // +0x14C XML key "TabIcon" (an object id: class << 16 | item) (the ctor sets 0)
    int        TabIconActive;                                                 // +0x150 XML key "TabIconActive" (an object id: class << 16 | item) (0)
    ArrayClass2<int> Pieces;                                                  // +0x154 XML key "Pieces", the pieces' object ids
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x170 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here)
};                                                                // 0x18C bytes

#endif // CPARAMPAGE_H
