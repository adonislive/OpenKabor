// CParamStaticFrame.h -- shared class header.
// Base CParamStaticScreenPiece (the ctor 0x005b9f70 calls the CParamStaticScreenPiece ctor); `new 0xe4`; vtable 0x005eb9b4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSTATICFRAME_H
#define CPARAMSTATICFRAME_H

#include "CParamStaticScreenPiece.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticFrame : public CParamStaticScreenPiece {   // vtable 0x005eb9b4
public:
    CParamStaticFrame& operator=(const CParamStaticFrame& src);               // 0x005b0840 (CParamStaticAnimation's code, folded)
    virtual int  GetStreamSize();                                             // 0x005b9a50 (vtable slot 1: eqgame folds it with CParamStaticAnimation::GetStreamSize, same code)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005ba150 (vtable slot 2: folded with CParamStaticAnimation::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b9a60 (vtable slot 3: folded with CParamStaticAnimation::WriteToStream)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005ba180 (override of CParamStaticScreenPiece::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005ba200 (override of CParamStaticScreenPiece::WriteToXMLSOM)

    CParamStaticFrame();                                                  // 0x005b9f70
    int   FrameTemplate;                                                      // +0xE0 XML key "FrameTemplate" (an object id: class << 16 | item) (the ctor sets 0)
};                                                                // 0xE4 bytes

#endif // CPARAMSTATICFRAME_H
