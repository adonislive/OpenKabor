// CSpellGemDrawTemplate.h -- shared class header.
// The draw template of a spell gem (the SIDL "SpellGemDrawTemplate"): a name and 3 texture animations; 0x10 bytes. Layout and the inline ctor from
// CSidlManager::GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate 0x005974c0, which builds one; the copy and the dtor are the implicit ones (the
// class's other members come with its own batch).
#ifndef CSPELLGEMDRAWTEMPLATE_H
#define CSPELLGEMDRAWTEMPLATE_H

#include "CXStr.h"

class CTextureAnimation;

class CSpellGemDrawTemplate {
public:
    CSpellGemDrawTemplate()                                   // inline (the pointers zeroed)
    {
        Background = 0;
        Holder = 0;
        Highlight = 0;
    }

    CXStr              Name;                         // +0x00 the name
    CTextureAnimation* Background;                         // +0x04
    CTextureAnimation* Holder;                         // +0x08
    CTextureAnimation* Highlight;                         // +0x0C
};                                                        // 0x10 bytes

#endif // CSPELLGEMDRAWTEMPLATE_H
