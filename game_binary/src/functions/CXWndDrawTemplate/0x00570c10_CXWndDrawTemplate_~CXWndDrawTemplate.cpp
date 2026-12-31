// (placement): this file's view of CUITextureInfo.h (the same layout and members) with the dtor written
// explicitly, so its copy is made here in the default state = the binary's 0x004043e4 (the header's implicit one is made at first use,
// under "t": 27 B); the header itself stays as it is -- an explicit dtor there moves CTrackingWnd 0x00437f45
#include "CXStr.h"
#include "CXRect.h"
#define CUITEXTUREINFO_H
// Left on purpose: CUITextureInfo -- see the note at the top of this file (its dtor explicit here: the binary's 0x004043e4).
class CUITextureInfo {
public:
    unsigned char Valid;      // +0x00  the real ctors set 1 (the owners' default 0); both Tile overloads and CUITexturePiece's draw return 0 while it is 0
    CXStr Name;               // +0x04  the texture file's name (GetName 0x00419c35; the loader looks it up by it)
    int   Width;              // +0x08  the texture's width: Tile divides the rect width by it
    int   Height;             // +0x0C  the texture's height
    int   TextureSlot;        // +0x10  -1 until CreateTexture 0x004196a0 stores the loader's table index
    CUITextureInfo() {}                                                      // inline (its owners set the fields)
    ~CUITextureInfo() {}                                                     // explicit: its copy is made here, in the default state = the binary's 0x004043e4
    CUITextureInfo(CXStr name, int size);                                    // 0x00402285
    int Tile(CXRect rect, unsigned long color1, unsigned long color2) const;   // 0x005a9170
    int Tile(CXRect rect, unsigned long* top, unsigned long* bottom) const;    // 0x005a91e0
};   // 0x14 bytes
// 0x00570c10 CXWndDrawTemplate::~CXWndDrawTemplate (on the real header, CXStr checklist item 11
// stand-in chain with out-of-line CXStr types)
// (kept-copy check): CScrollbarTemplate.h under #pragma optimize("t", on), its own includes first, as in the
// producer 0x00599eb0, so the ~CScrollbarTemplate copy this file emits takes the binary's form (0x00570b10).
#include "CButtonDrawTemplate.h"
#include "CTAFrameDraw.h"
#include "CUITextureInfo.h"
#pragma optimize("t", on)
#include "CScrollbarTemplate.h"
#pragma optimize("", on)
#include "CXWndDrawTemplate.h"

#pragma optimize("t", on)
// 0x00570c10
CXWndDrawTemplate::~CXWndDrawTemplate()
{
}


#pragma optimize("", on)

