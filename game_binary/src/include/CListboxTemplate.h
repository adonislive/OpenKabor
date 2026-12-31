// CListboxTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057ec00 calls the CControlTemplate ctor); `new 0x80`; vtable 0x005eaccc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CLISTBOXTEMPLATE_H
#define CLISTBOXTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"
class CTAFrameDraw;

class CParamListboxColumn;   // the ctor's parameter
class CListboxColumnTemplate {   // 0x14 bytes (Mac: CListboxColumnTemplate(CParamListboxColumn*))
public:
    CListboxColumnTemplate(CParamListboxColumn* params);   // 0x0057eb60 (Mac: CListboxColumnTemplate(CParamListboxColumn*))
    CTAFrameDraw* Header;                 // +0x00  XML Header
    CXStr         Heading;                // +0x04  XML Heading
    int           Width;                  // +0x08  XML Width
    unsigned char Sortable;               // +0x0C  XML Sortable (no reader found)
    CXStr         DataType;               // +0x10  XML DataType (no reader found)
};

class CParamListbox;   // the ctor's parameter
class CListboxTemplate : public CControlTemplate {   // vtable 0x005eaccc
public:
    CListboxTemplate(CParamListbox* templateData);   // 0x0057ec00 (Mac: CListboxTemplate(CParamListbox*))

    ArrayClass<CListboxColumnTemplate> Columns;   // +0x6C  one per XML Columns entry (CParamListboxColumn)
    unsigned char OwnerDraw;                      // +0x7C  XML OwnerDraw
};                                                                // 0x80 bytes

#endif // CLISTBOXTEMPLATE_H
