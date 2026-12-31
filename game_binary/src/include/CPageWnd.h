// CPageWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x005c1ae0 calls the CSidlScreenWnd ctor); `new 0x148`; vtable 0x005ebb1c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPAGEWND_H
#define CPAGEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CTextureAnimation;
class CPageTemplate;
class CPageWnd : public CSidlScreenWnd {   // vtable 0x005ebb1c
public:
    CPageWnd(CXWnd* parent, unsigned int id, CXRect rect, CXStr name, CPageTemplate* tmpl);   // 0x005c1ae0 (Mac's parameters)
    virtual ~CPageWnd();                                     // 0x005c1c60: eqgame's is compiler-made (tested: the implicit dtor is its exact code, a declared one adds a vptr store); its file keeps a novtable local copy: it is the only definer of this dtor, which the ctor 0x005c1ae0's object calls (checked)
    CXStr GetTabText() const;   // 0x005943d0 (MMOBUGS CPageWnd::GetTabText() const)

    CXStr              TabText;             // +0x134  ctor from the template; CPageWnd::GetTabText 0x005943d0; SIDL Page
    unsigned long      TabTextColor;        // +0x138  DrawTab uses it for a tab that is not current
    unsigned long      TabTextActiveColor;  // +0x13C  DrawTab uses it for the current tab
    CTextureAnimation* TabIcon;             // +0x140  DrawTab uses it for a tab that is not current
    CTextureAnimation* TabIconActive;       // +0x144  DrawTab uses it for the current tab

};                                                                // 0x148 bytes

#endif // CPAGEWND_H
