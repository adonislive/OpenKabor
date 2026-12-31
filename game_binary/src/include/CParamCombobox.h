// CParamCombobox.h -- shared class header.
// Base CParamControl (the ctor 0x005bf280 calls the CParamControl ctor); `new 0x10c`; vtable 0x005ebabc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMCOMBOBOX_H
#define CPARAMCOMBOBOX_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamCombobox : public CParamControl {   // vtable 0x005ebabc
public:
    CParamCombobox& operator=(const CParamCombobox& src);                     // 0x005b1d10 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bf4f0 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bf520 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bf570 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bf5c0 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bf680 (override of CParamControl::WriteToXMLSOM)

    CParamCombobox();                                                         // 0x005bf280
    virtual ~CParamCombobox();                                                // 0x005bf360 (deleting 0x005bf340)

    int   Button;                                                             // +0xE8 XML key "Button" (an object id: class << 16 | item) (the ctor sets 0)
    int   ListHeight;                                                         // +0xEC XML key "ListHeight" (the ctor sets 0)
    ArrayClass2<CXStr> Choices;                                               // +0xF0 XML key "Choices", the list's strings
};                                                                // 0x10C bytes

#endif // CPARAMCOMBOBOX_H
