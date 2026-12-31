// CButtonTemplate.h -- shared class header.
// Base CControlTemplate (the ctor 0x0057eed0 calls the CControlTemplate ctor); `new 0xc0`; vtable 0x005eacd0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBUTTONTEMPLATE_H
#define CBUTTONTEMPLATE_H

#include "CControlTemplate.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CXPoint.h"
#include "CXSize.h"
#include "CButtonDrawTemplate.h"

class CParamButton;   // the ctor's parameter
class CButtonTemplate : public CControlTemplate {   // vtable 0x005eacd0
public:

    CButtonTemplate(CParamButton* params);   // 0x0057eed0 (Mac: CButtonTemplate(CParamButton*))

    unsigned char       Style_Checkbox;     // +0x6C  XML Style_Checkbox
    CXStr               RadioGroup;         // +0x70  XML RadioGroup
    CXStr               ButtonText;         // +0x74  XML Text; named ButtonText so it does not hide the base's Text (+0x58)
    CButtonDrawTemplate ButtonDrawTemplate; // +0x78  XML ButtonDrawTemplate
    CXStr               SoundPressed;       // +0xA4  XML SoundPressed (no reader found)
    CXStr               SoundUp;            // +0xA8  XML SoundUp (no reader found)
    CXStr               SoundFlyby;         // +0xAC  XML SoundFlyby (no reader found)
    CXPoint             DecalOffset;        // +0xB0  XML DecalOffset
    CXSize              DecalSize;          // +0xB8  XML DecalSize
};                                                                // 0xC0 bytes

#endif // CBUTTONTEMPLATE_H
