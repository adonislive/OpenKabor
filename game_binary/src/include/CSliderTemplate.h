// CSliderTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057fa40 calls the CControlTemplate ctor); `new 0x70`; vtable 0x005eace4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSLIDERTEMPLATE_H
#define CSLIDERTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
class CSliderDrawTemplate;

class CParamSlider;   // the ctor's parameter
class CSliderTemplate : public CControlTemplate {   // vtable 0x005eace4
public:

    CSliderTemplate(CParamSlider* params);   // 0x0057fa40 (Mac: CSliderTemplate(CParamSlider*))

    CSliderDrawTemplate* SliderArt;       // +0x6C  XML SliderArt
};                                                                // 0x70 bytes

#endif // CSLIDERTEMPLATE_H
