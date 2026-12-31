// CSliderDrawTemplate.h -- shared class header.
// The draw template of a slider (the SIDL "SliderDrawTemplate"): a name, a button draw template (the thumb) and three
// texture animations; 0x3C bytes. Layout and the inline ctor from CSidlManager::GetSliderDrawTemplateFromParamSliderDrawTemplate
// 0x0059a330, which builds one; the copy and the dtor are the implicit ones (the button template's copy, out of line there,
// is 0x0059a4c0) -- the class's other members come with its own batch.
#ifndef CSLIDERDRAWTEMPLATE_H
#define CSLIDERDRAWTEMPLATE_H

#include "CXStr.h"
#include "CButtonDrawTemplate.h"

class CTextureAnimation;

class CSliderDrawTemplate {
public:
    CSliderDrawTemplate() : Thumb(0)                        // inline (the pointers zeroed); the thumb by its inline zeroing form (CButtonDrawTemplate.h)
    {
        Background = 0;
        EndCapRight = 0;
        EndCapLeft = 0;
    }

    CXStr               Name;                                   // +0x00 the name (the XML item)
    CButtonDrawTemplate Thumb;                                  // +0x04 the thumb (XML Thumb)
    CTextureAnimation*  Background;                             // +0x30 XML Background
    CTextureAnimation*  EndCapRight;                            // +0x34 XML EndCapRight
    CTextureAnimation*  EndCapLeft;                             // +0x38 XML EndCapLeft
};                                                              // 0x3C bytes

#endif // CSLIDERDRAWTEMPLATE_H
