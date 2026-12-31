// CTAFrameDraw.h -- shared class header.
// A frame drawn from texture animations (the SIDL "FrameTemplate"). Members, signatures (const) from MMOBUGS (EQClasses.h) and
// the Mac. Layout from the ctor 0x005a4e20: the name at +0x00, 13 dwords (zeroed), four more; 0x48 bytes.
#ifndef CTAFRAMEDRAW_H
#define CTAFRAMEDRAW_H

#include "CXStr.h"
#include "CXRect.h"

struct CXSize;
class CTextureAnimation;

class CTAFrameDraw {
public:
    CTAFrameDraw(CXStr name);                                   // 0x005a4e20
    CXStr GetName() const;                                      // 0x00598730
    CXSize GetFrameSize() const;                                // 0x0040979c
    void Set(CTextureAnimation** const anims);                  // 0x005a4ea0
    int Draw(CXRect rect, CXRect clip) const;                   // 0x005a4ec0
    int Draw(CXRect rect, CXRect clip, int mode) const;         // 0x005a4f30
    CXRect GetHitTestRect(CXRect rect, int piece) const;        // 0x005a4fe0 (Mac, MMOBUGS; CXWnd::GetHitTestRect 0x00571540 calls it in its out-pointer form through a member-pointer cast)
    CXRect GetPieceRect(CXRect rect, int piece) const;          // 0x005a5170
    int  IsHorizontal() const;                                  // 0x005a5820 (int, not MMOBUGS's bool: measured, as bool it is shorter and GetExtent 0x005a58a0 on moves)
    int  IsVertical() const;                                    // 0x005a5860 (int, not MMOBUGS's bool: measured, as bool it is shorter and GetExtent 0x005a58a0 on moves)
    int GetExtent() const;                                      // 0x005a58a0
    int GetMinLength() const;                                   // 0x005a5930
    CTextureAnimation* GetAnimation(int index) const;           // 0x0059cb20: Pieces[index] (the definer's file name; const like the other getters)
    CXRect GetInnerRect(CXRect rect) const;                     // 0x005a59a0
    CXRect* GetInnerRect(CXRect* out, CXRect rect) const;       // 0x005a59a0 in its out-pointer form (CXWnd::GetMinSize calls it so; name_va lists both)

    CXStr Name;                                                 // +0x00 GetName; the ctor takes the item name
    CTextureAnimation* Pieces[13];                              // +0x04 Set copies 13 in XML order; Draw loops 13; GetPieceRect, IsHorizontal and IsVertical index them
    int   OverlapTop;                                           // +0x38 GetHitTestRect: pieces 0-2 lose it from the bottom
    int   OverlapLeft;                                          // +0x3C GetHitTestRect: pieces 9-11 lose it from the right
    int   OverlapBottom;                                        // +0x40 GetHitTestRect: pieces 6-8 add it to the top
    int   OverlapRight;                                         // +0x44 GetHitTestRect: pieces 3-5 add it to the left
};                                                              // 0x48 bytes

#endif // CTAFRAMEDRAW_H
