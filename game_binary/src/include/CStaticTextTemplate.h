// CStaticTextTemplate.h -- shared class header.
// Base CStaticScreenPieceTemplate (the ctor 0x0057e280 calls the CStaticScreenPieceTemplate ctor); `new 0x68`; vtable 0x005eacbc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTATICTEXTTEMPLATE_H
#define CSTATICTEXTTEMPLATE_H

#include "CStaticScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticText;   // the ctor's parameter
class CStaticTextTemplate : public CStaticScreenPieceTemplate {   // vtable 0x005eacbc
public:
    CStaticTextTemplate(CParamStaticText* params);   // 0x0057e280 (Mac: CStaticTextTemplate(CParamStaticText*))
    CXStr SetText(CXStr text);            // 0x0057e440: stores the text in Text (+0x58) and returns it

    short TextFlags;                     // +0x64  the ctor stores a short; DrawSidlPiece reads it as its draw-text flags (a behaviour name)
};                                                                // 0x68 bytes

#endif // CSTATICTEXTTEMPLATE_H
