// CTabBoxTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x00580670 calls the CControlTemplate ctor); `new 0x84`; vtable 0x005eacf8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CTABBOXTEMPLATE_H
#define CTABBOXTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"
class CTAFrameDraw;

class CParamTabBox;   // the ctor's parameter
class CTabBoxTemplate : public CControlTemplate {   // vtable 0x005eacf8
public:
    CTabBoxTemplate(CParamTabBox* params);   // 0x00580670 (Mac: CTabBoxTemplate(CParamTabBox*))

    ArrayClass<CScreenPieceTemplate*> Pages;   // +0x6C  the XML Pages (CPageTemplate*); CreateChildren reads +0x6C
    CTAFrameDraw* TabBorderTemplate;           // +0x7C  XML TabBorderTemplate
    CTAFrameDraw* PageBorderTemplate;          // +0x80  XML PageBorderTemplate
};                                                                // 0x84 bytes

#endif // CTABBOXTEMPLATE_H
