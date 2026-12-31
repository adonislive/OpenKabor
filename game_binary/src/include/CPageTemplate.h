// CPageTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x00580390 calls the CControlTemplate ctor); `new 0x90`; vtable 0x005eacf4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPAGETEMPLATE_H
#define CPAGETEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"

class CTextureAnimation;
class CParamPage;   // the ctor's parameter
class CPageTemplate : public CControlTemplate {   // vtable 0x005eacf4
public:
    CPageTemplate(CParamPage* params);   // 0x00580390 (Mac: CPageTemplate(CParamPage*))

    ArrayClass<CScreenPieceTemplate*> Pieces;   // +0x6C  the page's pieces (XML Pieces); CreateChildren reads +0x6C
    CXStr              TabText;             // +0x7C  SIDL Page; CPageWnd's ctor copies the five
    unsigned long      TabTextColor;        // +0x80
    unsigned long      TabTextActiveColor;  // +0x84
    CTextureAnimation* TabIcon;             // +0x88
    CTextureAnimation* TabIconActive;       // +0x8C
};                                                                // 0x90 bytes

#endif // CPAGETEMPLATE_H
