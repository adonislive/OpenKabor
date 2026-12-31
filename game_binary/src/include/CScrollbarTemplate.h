// CScrollbarTemplate.h -- shared class header.
// A scrollbar's draw template, built by CSidlManager::GetScrollbarTemplateFromParamScrollbarTemplate 0x00599eb0 from a
// CParamScrollbarDrawTemplate. Name: the Mac (CScrollbarTemplate::~CScrollbarTemplate()). Layout 0xBC B from the dtor
// 0x00570b10 (compiler-made) and 0x00599eb0: name, two button templates, the thumb frame, the middle texture, its tint.
// The copy is the implicit one (its out-of-line copy is 0x0059a180). The dtor (out-of-line copy 0x00570b10) is written with two
// dead reads: they raise its inline cost so ~CXWndDrawTemplate 0x00570c10 calls ~CXStr for the +0x30 button template of its second
// scrollbar as the original does (they make no code, no bytes of their own). A file that compiles the
// out-of-line copy defines it under /Ot (0x00599eb0: its optimize pragma comes before this include).
#ifndef CSCROLLBARTEMPLATE_H
#define CSCROLLBARTEMPLATE_H

#include "CXStr.h"
#include "CButtonDrawTemplate.h"
#include "CTAFrameDraw.h"
#include "CUITextureInfo.h"

extern "C" char g_0x0062ffe0[];   // the empty string "" at 0x0062ffe0, defined once in EQ_Main_data.cpp (masked-bytes work)

class CScrollbarTemplate {
public:
    CScrollbarTemplate& operator=(const CScrollbarTemplate& other);   // 0x004a5eba, out of line (CDisplay/0x004a5eba); CXWndDrawTemplate's assignment copies both scrollbars with it
    CScrollbarTemplate()                                        // inline (0x00599eb0 inlines it)
        : Thumb(CXStr(g_0x0062ffe0))   // 0x0062ffe0
    {
        Middle.Valid = 0;
        Middle.TextureSlot = -1;
        MiddleTint = -1;
    }

    ~CScrollbarTemplate() { int dk = ((char*)this)[0] + ((char*)this)[1]; }   // 0x00570b10

    CXStr               Name;                                   // +0x00 the name (the XML item)
    CButtonDrawTemplate UpButton;                               // +0x04 SIDL UpButton (the left one on a horizontal bar)
    CButtonDrawTemplate DownButton;                             // +0x30 SIDL DownButton (the right one on a horizontal bar)
    CTAFrameDraw        Thumb;                                  // +0x5C the thumb
    CUITextureInfo      Middle;                                 // +0xA4 the middle texture
    unsigned long       MiddleTint;                             // +0xB8 its tint
};                                                              // 0xBC bytes

#endif // CSCROLLBARTEMPLATE_H

