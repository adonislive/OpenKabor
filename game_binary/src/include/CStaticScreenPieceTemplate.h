// CStaticScreenPieceTemplate.h -- shared class header.
// Base CScreenPieceTemplate (the ctor 0x0057df20 calls the CScreenPieceTemplate ctor); vtable 0x005eacb4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSTATICSCREENPIECETEMPLATE_H
#define CSTATICSCREENPIECETEMPLATE_H

#include "CScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CParamStaticScreenPiece;   // the ctor's parameter
class CStaticScreenPieceTemplate : public CScreenPieceTemplate {   // vtable 0x005eacb4; 0x64 bytes
public:
    CStaticScreenPieceTemplate(CParamStaticScreenPiece* params);   // 0x0057df20 (no Mac symbol for this ctor; the type of what it reads, CParamStaticScreenPiece::AutoDraw)
    virtual ~CStaticScreenPieceTemplate();     // 0x0057e0d0: declared here so the ctor's file refers to it (as eqgame's does); its
                                               // copies come from the derived ctors' files (compiler_generated.txt)

    unsigned char AutoDraw;               // +0x60  XML AutoDraw
};

#endif // CSTATICSCREENPIECETEMPLATE_H
