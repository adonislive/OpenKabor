// CParamSpellGem.h -- shared class header.
// Base CParamControl (the ctor 0x005bd8c0 calls the CParamControl ctor); `new 0x138`; vtable 0x005eba2c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSPELLGEM_H
#define CPARAMSPELLGEM_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CParamSpellGemDrawTemplate.h"

class CParamSpellGem : public CParamControl {   // vtable 0x005eba2c
public:
    CParamSpellGem& operator=(const CParamSpellGem& src);                     // 0x005b14b0 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005bdb50 (override of CParamControl::GetStreamSize)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005bdb70 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005bdbd0 (override of CParamControl::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005bdc30 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005bdeb0 (override of CParamControl::WriteToXMLSOM; vtable slot 5)

    CParamSpellGem();                                                         // 0x005bd8c0
    virtual ~CParamSpellGem();                                                // 0x005bd9a0 (deleting 0x005bd980, compiler-generated from the ctor file)

    CParamSpellGemDrawTemplate SpellGemDrawTemplate;                          // +0xE8 XML key "SpellGemDrawTemplate" (its ctor 0x005b5850)
    int   SpellIconOffsetX;                                                   // +0x114 XML key "SpellIconOffsetX" (the ctor sets 0)
    int   SpellIconOffsetY;                                                   // +0x118 XML key "SpellIconOffsetY" (0)
    ArrayClass2<CXMLSOMCursor> SavedCursors;                                  // +0x11C the saved cursor stack (scratch: the Read/WriteToXMLSOM guard saves the document's cursors here)
};                                                                // 0x138 bytes

#endif // CPARAMSPELLGEM_H
