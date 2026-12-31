// CParamStaticText.h -- shared class header.
// Base CParamStaticScreenPiece (the ctor 0x005b9b90 calls the CParamStaticScreenPiece ctor); `new 0xe4`; vtable 0x005eb99c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSTATICTEXT_H
#define CPARAMSTATICTEXT_H

#include "CParamStaticScreenPiece.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticText : public CParamStaticScreenPiece {   // vtable 0x005eb99c
public:
    CParamStaticText& operator=(const CParamStaticText& src);                 // 0x005b09d0 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005b9d80 (override of CParamStaticScreenPiece::GetStreamSize; vtable 0x005eb99c slot 1, read from eqgame.exe)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005b9d90 (override of CParamStaticScreenPiece::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b9e10 (override of CParamStaticScreenPiece::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b9e70 (override of CParamStaticScreenPiece::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b9ef0 (override of CParamStaticScreenPiece::WriteToXMLSOM)

    CParamStaticText();                                                   // 0x005b9b90
    bool  NoWrap;                                                             // +0xE0 XML key "NoWrap": draw flag 0x1 (the ctor sets 0)
    bool  AlignCenter;                                                        // +0xE1 XML key "AlignCenter": draw flag 0x10 (0)
    bool  AlignRight;                                                         // +0xE2 XML key "AlignRight": draw flag 0x8 (0)
};                                                                // 0xE4 bytes

#endif // CPARAMSTATICTEXT_H
