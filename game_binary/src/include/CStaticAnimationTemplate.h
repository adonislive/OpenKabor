// CStaticAnimationTemplate.h -- shared class header.
// Base CStaticScreenPieceTemplate (the ctor 0x0057e0e0 calls the CStaticScreenPieceTemplate ctor); `new 0x68`; vtable 0x005eacb8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTATICANIMATIONTEMPLATE_H
#define CSTATICANIMATIONTEMPLATE_H

#include "CStaticScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CTextureAnimation;
class CParamStaticAnimation;   // the ctor's parameter
class CStaticAnimationTemplate : public CStaticScreenPieceTemplate {   // vtable 0x005eacb8
public:
    CStaticAnimationTemplate(CParamStaticAnimation* params);   // 0x0057e0e0 (Mac: CStaticAnimationTemplate(CParamStaticAnimation*))

    CTextureAnimation* Animation;   // +0x64  the piece's texture animation: CCursorAttachment's ctor news one for its CA_Anim / CA_Anim2 pieces,
                                    //        Activate copies icons into it, its dtor clears it
};                                                                // 0x68 bytes

#endif // CSTATICANIMATIONTEMPLATE_H
