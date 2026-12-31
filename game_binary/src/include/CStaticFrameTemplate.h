// CStaticFrameTemplate.h -- shared class header.
// Base CStaticScreenPieceTemplate (the ctor 0x0057e4d0 calls the CStaticScreenPieceTemplate ctor); `new 0x68`; vtable 0x005eacc0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTATICFRAMETEMPLATE_H
#define CSTATICFRAMETEMPLATE_H

#include "CStaticScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
class CTAFrameDraw;

class CParamStaticFrame;   // the ctor's parameter
class CStaticFrameTemplate : public CStaticScreenPieceTemplate {   // vtable 0x005eacc0
public:
    CStaticFrameTemplate(CParamStaticFrame* params);   // 0x0057e4d0 (Mac: CStaticFrameTemplate(CParamStaticFrame*))

    CTAFrameDraw* FrameTemplate;          // +0x64  XML FrameTemplate (no reader found)
};                                                                // 0x68 bytes

#endif // CSTATICFRAMETEMPLATE_H
