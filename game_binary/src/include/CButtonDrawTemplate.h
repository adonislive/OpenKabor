// CButtonDrawTemplate.h -- shared class header.
// The draw template of a button (the SIDL "ButtonDrawTemplate"): a name and 10 texture animations; 0x2C bytes. Layout and the inline ctor from
// CSidlManager::GetButtonDrawTemplateFromParamButtonDrawTemplate 0x00597220, which builds one; the copy and the dtor are the implicit ones (the
// class's other members come with its own batch).
#ifndef CBUTTONDRAWTEMPLATE_H
#define CBUTTONDRAWTEMPLATE_H

#include "CXStr.h"

class CTextureAnimation;
struct CXSize;   // GetSize's result: each caller's own CXSize (CXSize.h's, with constructors, comes back through a hidden pointer; a constructor-free one in EDX:EAX)

class CButtonDrawTemplate {
public:
    CButtonDrawTemplate();                                  // 0x00570ac0, out of line (the definer CButtonDrawTemplate/0x00570ac0)
    // Not recovered source: steers VC6 where eqgame inlined the zeroing (0x00597220, 0x005a1420, CSliderDrawTemplate) while 0x00570ac0 is called elsewhere
    CXSize GetSize() const;                                 // 0x00570e00 (Mac CButtonDrawTemplate::GetSize() const): Normal's size, 0 x 0 without one
    explicit CButtonDrawTemplate(int)                       // inline zeroing form
    {
        Normal = 0;
        Pressed = 0;
        Flyby = 0;
        Disabled = 0;
        PressedFlyby = 0;
        NormalDecal = 0;
        PressedDecal = 0;
        FlybyDecal = 0;
        DisabledDecal = 0;
        PressedFlybyDecal = 0;
    }

    CXStr              Name;                         // +0x00 the name
    CTextureAnimation* Normal;                         // +0x04
    CTextureAnimation* Pressed;                         // +0x08
    CTextureAnimation* Flyby;                         // +0x0C
    CTextureAnimation* Disabled;                         // +0x10
    CTextureAnimation* PressedFlyby;                         // +0x14
    CTextureAnimation* NormalDecal;                         // +0x18
    CTextureAnimation* PressedDecal;                         // +0x1C
    CTextureAnimation* FlybyDecal;                         // +0x20
    CTextureAnimation* DisabledDecal;                         // +0x24
    CTextureAnimation* PressedFlybyDecal;                         // +0x28
};                                                        // 0x2C bytes

#endif // CBUTTONDRAWTEMPLATE_H
