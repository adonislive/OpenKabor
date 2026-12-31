// CControlTemplate.h -- shared class header.
// Base CScreenPieceTemplate (the ctor 0x0057e8d0 calls the CScreenPieceTemplate ctor); vtable 0x005eacc8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCONTROLTEMPLATE_H
#define CCONTROLTEMPLATE_H

#include "CScreenPieceTemplate.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWndDrawTemplate;
class CParamControl;   // the ctor's parameter
class CControlTemplate : public CScreenPieceTemplate {   // vtable 0x005eacc8; 0x6C bytes
public:
    CControlTemplate(CParamControl* params);   // 0x0057e8d0 (Mac: CControlTemplate(CParamControl*))

    unsigned int        Style;              // +0x60  the style bits: 49 screen ctors test them (a behaviour name)
    CXStr               TooltipReference;   // +0x64  XML TooltipReference
    CXWndDrawTemplate*  DrawTemplate;       // +0x68  XML DrawTemplate
};

#endif // CCONTROLTEMPLATE_H
