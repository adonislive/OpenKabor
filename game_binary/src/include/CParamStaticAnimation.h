// CParamStaticAnimation.h -- shared class header.
// Base CParamStaticScreenPiece (the ctor 0x005b99f0 calls the CParamStaticScreenPiece ctor); `new 0xe4`; vtable 0x005eb1b4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPARAMSTATICANIMATION_H
#define CPARAMSTATICANIMATION_H

#include "CParamStaticScreenPiece.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticAnimation : public CParamStaticScreenPiece {   // vtable 0x005eb1b4
public:
    CParamStaticAnimation& operator=(const CParamStaticAnimation& src);       // 0x005b0840 (written out: the fields one by one)
    virtual int GetStreamSize();                                              // 0x005b9a50 (override of CParamStaticScreenPiece::GetStreamSize; vtable 0x005eb1b4 slot 1, read from eqgame.exe; CParamStaticFrame's slot 1 is the same folded code)
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                                       // 0x005b9a90 (override of CParamStaticScreenPiece::ReadFromXMLSOM)
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                                        // 0x005b9b10 (override of CParamStaticScreenPiece::WriteToXMLSOM)
    virtual void ReadFromStream(CMemoryStream&);                                       // 0x005ba150 (override of CParamStaticScreenPiece::ReadFromStream)
    virtual void WriteToStream(CMemoryStream&);                                        // 0x005b9a60 (override of CParamStaticScreenPiece::WriteToStream; vtable 0x005eb1b4 slot 3, read from eqgame.exe; CParamStaticFrame's slot 3 is the same folded code)

    CParamStaticAnimation();                                              // 0x005b99f0
    int   Animation;                                                          // +0xE0 XML key "Animation" (an object id: class << 16 | item) (the ctor sets 0)
#ifdef LINK_STEERING_CParamStaticAnimation   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CParamStaticAnimation(int);
#endif
};                                                                // 0xE4 bytes

#endif // CPARAMSTATICANIMATION_H
