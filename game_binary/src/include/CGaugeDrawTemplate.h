// CGaugeDrawTemplate.h -- shared class header.
// The draw template of a gauge (the SIDL "GaugeDrawTemplate"): a name and 6 texture animations; 0x1C bytes. Layout and the inline ctor from
// CSidlManager::GetGaugeDrawTemplateFromParamGaugeDrawTemplate 0x005973a0, which builds one; the copy and the dtor are the implicit ones (the
// class's other members come with its own batch).
#ifndef CGAUGEDRAWTEMPLATE_H
#define CGAUGEDRAWTEMPLATE_H

#include "CXStr.h"

class CTextureAnimation;

class CGaugeDrawTemplate {
public:
    CGaugeDrawTemplate()                                   // inline (the pointers zeroed)
    {
        Background = 0;
        Fill = 0;
        Lines = 0;
        LinesFill = 0;
        EndCapLeft = 0;
        EndCapRight = 0;
    }

    CXStr              Name;                         // +0x00 the name
    CTextureAnimation* Background;                         // +0x04
    CTextureAnimation* Fill;                         // +0x08
    CTextureAnimation* Lines;                         // +0x0C
    CTextureAnimation* LinesFill;                         // +0x10
    CTextureAnimation* EndCapLeft;                         // +0x14
    CTextureAnimation* EndCapRight;                         // +0x18
};                                                        // 0x1C bytes

#endif // CGAUGEDRAWTEMPLATE_H
