// CStaticHeaderTemplate.h -- shared class header.
// Base CStaticScreenPieceTemplate (the ctor 0x0057e680 calls the CStaticScreenPieceTemplate ctor); `new 0x70`; vtable 0x005eacc4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTATICHEADERTEMPLATE_H
#define CSTATICHEADERTEMPLATE_H

#include "CStaticScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
class CTAFrameDraw;

class CParamStaticHeader;   // the ctor's parameter
class CStaticHeaderTemplate : public CStaticScreenPieceTemplate {   // vtable 0x005eacc4
public:
    CStaticHeaderTemplate(CParamStaticHeader* params);   // 0x0057e680 (Mac: CStaticHeaderTemplate(CParamStaticHeader*))

    CTAFrameDraw* FrameTemplate;          // +0x64  XML FrameTemplate (no reader found)
    CXStr         TextReference;          // +0x68  XML TextReference (no reader found)
    unsigned long HeaderTextColor;        // +0x6C  XML TextColor; named HeaderTextColor so it does not hide the base's TextColor (no reader found)
};                                                                // 0x70 bytes

#endif // CSTATICHEADERTEMPLATE_H
