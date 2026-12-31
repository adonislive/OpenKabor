// CParamScreen.h -- shared class header.
// Base CParamControl (the ctor 0x005c09c0 calls the CParamControl ctor); `new 0x108`; vtable 0x005eb1fc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSCREEN_H
#define CPARAMSCREEN_H

#include "CParamControl.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamScreen : public CParamControl {   // vtable 0x005eb1fc
public:
    CParamScreen& operator=(const CParamScreen& src);                         // 0x005b22c0 (written out: the fields one by one)
    virtual int  GetStreamSize();                                             // 0x005c0ac0 (override of CParamControl::GetStreamSize; vtable slot 1)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005c0af0 (override of CParamControl::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005c0b80 (override of CParamControl::WriteToStream; vtable slot 3)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005c0c10 (override of CParamControl::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005c0d10 (override of CParamControl::WriteToXMLSOM)

    CParamScreen();                                                           // 0x005c09c0
    virtual ~CParamScreen() {}                                                // dtor 0x00598e90 (its own vtable stored first: written)

    bool  Style_Titlebar;                                                     // +0xE8 XML key "Style_Titlebar": style bit 0x4 (the ctor sets 0)
    bool  Style_Closebox;                                                     // +0xE9 XML key "Style_Closebox": style bit 0x8 (0)
    bool  Style_Minimizebox;                                                  // +0xEA XML key "Style_Minimizebox": style bit 0x20 (0)
    bool  Style_Sizable;                                                      // +0xEB XML key "Style_Sizable": style bit 0x200 (0)
    ArrayClass2<int> Pieces;                                                  // +0xEC XML key "Pieces", the pieces' object ids
};                                                                // 0x108 bytes

#endif // CPARAMSCREEN_H
