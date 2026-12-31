// CGaugeTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057f210 calls the CControlTemplate ctor); `new 0xa8`; vtable 0x005eacd4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CGAUGETEMPLATE_H
#define CGAUGETEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CGaugeDrawTemplate.h"

class CParamGauge;   // the ctor's parameter
class CGaugeTemplate : public CControlTemplate {   // vtable 0x005eacd4
public:

    CGaugeTemplate(CParamGauge* params);   // 0x0057f210 (Mac: CGaugeTemplate(CParamGauge*))

    CGaugeDrawTemplate GaugeDrawTemplate;   // +0x6C  XML GaugeDrawTemplate
    int           EQType;                   // +0x88  XML EQType
    unsigned long FillTint;                 // +0x8C  XML FillTint
    unsigned long LinesFillTint;            // +0x90  XML LinesFillTint
    unsigned char DrawLinesFill;            // +0x94  XML DrawLinesFill
    int           TextOffsetX;              // +0x98  XML TextOffsetX
    int           TextOffsetY;              // +0x9C  XML TextOffsetY
    int           GaugeOffsetX;             // +0xA0  XML GaugeOffsetX
    int           GaugeOffsetY;             // +0xA4  XML GaugeOffsetY
};                                                                // 0xA8 bytes

#endif // CGAUGETEMPLATE_H
