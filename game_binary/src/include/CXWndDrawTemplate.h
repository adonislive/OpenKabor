// CXWndDrawTemplate.h -- shared class header.
// A window's draw template, built by CSidlManager::CreateDrawTemplateFromParamWindowDrawTemplate 0x0059a5a0 from a
// CParamWindowDrawTemplate. Its dtor is written out of line (every caller calls 0x00570c10). Name: the Mac (CXWndDrawTemplate::CXWndDrawTemplate()); the members MMOBUGS's CXWnd getters return
// (border / titlebar frames, close / minimize / tile box templates). Layout 0x2A4 B from the dtor 0x00570c10 (compiler-made) and 0x0059a5a0.
#ifndef CXWNDDRAWTEMPLATE_H
#define CXWNDDRAWTEMPLATE_H

#include "CXStr.h"
#include "CUITextureInfo.h"
#include "CScrollbarTemplate.h"
#include "CButtonDrawTemplate.h"
#include "CTAFrameDraw.h"

class CXWndDrawTemplate {
public:
    CXWndDrawTemplate& operator=(const CXWndDrawTemplate& other);   // 0x004a5db8, out of line (CDisplay/0x004a5db8); InitNewUI copies the default template with it
    CXWndDrawTemplate()                                         // inline (0x0059a5a0 inlines it)
        : Border(CXStr("")), Titlebar(CXStr(""))
    {
    }
    ~CXWndDrawTemplate();                                       // 0x00570c10

    CXStr               Name;                                   // +0x00 the name
    CUITextureInfo      Background;                             // +0x04 the background (DrawBackground tiles it)
    CScrollbarTemplate  VScrollbar;                             // +0x18 vertical scrollbar (DrawVScrollbar)
    CScrollbarTemplate  HScrollbar;                             // +0xD4 horizontal scrollbar (DrawHScrollbar)
    CButtonDrawTemplate CloseBox;                               // +0x190 close box (GetCloseBoxTemplate)
    CButtonDrawTemplate MinimizeBox;                            // +0x1BC minimize box (GetMinimizeBoxTemplate)
    CButtonDrawTemplate TileBox;                                // +0x1E8 tile box (GetTileBoxTemplate)
    CTAFrameDraw        Border;                                 // +0x214 border (GetBorderFrame)
    CTAFrameDraw        Titlebar;                               // +0x25C titlebar (GetTitlebarHeader)
};                                                              // 0x2A4 bytes

// An alias, so the link name stays g_0x00809990 (extern "C", defined in CXWnd_data.cpp); it is declared once at the end of this header.
#define g_DefaultWindowDrawTemplate g_0x00809990   // 0x00809990  every new window's DrawTemplate (CXWnd ctor 0x00570e20); built by 0x00570880 (via 0x00570870), filled by CDisplay::InitNewUI from the XML's "WDT_Def"

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CXWndDrawTemplate g_0x00809990;   // g_DefaultWindowDrawTemplate

#endif // CXWNDDRAWTEMPLATE_H

