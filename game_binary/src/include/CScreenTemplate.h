// CScreenTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x005808e0 calls the CControlTemplate ctor); `new 0x7c`; vtable 0x005eacfc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSCREENTEMPLATE_H
#define CSCREENTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"

class CParamScreen;   // the ctor's parameter
class CScreenTemplate : public CControlTemplate {   // vtable 0x005eacfc
public:
    CScreenTemplate(CParamScreen* params);   // 0x005808e0 (Mac: CScreenTemplate(CParamScreen*))

    ArrayClass<CScreenPieceTemplate*> Pieces;   // +0x6C  the screen's pieces (XML Pieces); CreateChildren reads +0x6C
};                                                                // 0x7C bytes

#endif // CSCREENTEMPLATE_H
