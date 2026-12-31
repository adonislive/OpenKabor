// CParamListbox.h -- shared class header.
// Base CParamControl (the ctor 0x005bb320 calls the CParamControl ctor); `new 0x124`; vtable 0x005eb9fc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMLISTBOX_H
#define CPARAMLISTBOX_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CParamListboxColumn.h"

class CParamListbox : public CParamControl {   // vtable 0x005eb9fc
public:
    CParamListbox& operator=(const CParamListbox& src);                       // 0x005b0e30 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bb610 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bb680 (override of CParamControl::ReadFromStream; vtable slot 2)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bb730 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bb7c0 (override of CParamControl::ReadFromXMLSOM; vtable slot 4)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bbae0 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamListbox();                                                          // 0x005bb320
    virtual ~CParamListbox();                                                 // 0x005bb440 (written: its own vtable stored first; deleting 0x005bb420)

    ArrayClass2<CParamListboxColumn> Columns;                                 // +0xE8 XML key "Columns", the columns
    bool  OwnerDraw;                                                          // +0x104 XML key "OwnerDraw" (the ctor sets 0)
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x108 the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here)
};                                                                // 0x124 bytes

#endif // CPARAMLISTBOX_H
