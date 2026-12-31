// CSliderWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005a69d0 calls the CXWnd ctor); `new 0x150`; vtable 0x005eb670.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSLIDERWND_H
#define CSLIDERWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonDrawTemplate;
class CTextureAnimation;
class CSliderTemplate;
#include "CButtonDrawTemplate.h"
class CSliderWnd : public CXWnd {   // vtable 0x005eb670
public:
    int DrawThumb() const;          // 0x005a7150 (Mac, MMOBUGS; our earlier name: DrawSliderBackground): returns CTextureAnimation::Draw 0x00596140's result; Draw 0x005a6f80 tests it
    int DrawEndCapRight() const;    // 0x005a70d0 (MMOBUGS; our earlier name: DrawSliderThumb): returns as DrawThumb 0x005a7150 does
    int DrawEndCapLeft() const;     // 0x005a7050 (MMOBUGS; our earlier name: DrawSliderTexture): returns as DrawThumb 0x005a7150 does
    int DrawMiddleRange() const;    // 0x005a6fd0 (MMOBUGS; our earlier name: drawSliderAnimation): returns as DrawThumb 0x005a7150 does
    CSliderWnd(CXWnd* parent, unsigned int id, CXRect rect, CSliderTemplate* tmpl);   // 0x005a69d0 (Mac's parameters)
    virtual ~CSliderWnd();                                                    // 0x005a6c00
    void SetValue(int);                                                       // 0x005a6c70
    void SetNumTicks(int);                                                    // 0x005a6cc0
    void UpdateThumb();                                                       // 0x005a6d00
    void UpdateMiddleRange();                                                 // 0x005a6d20 (Mac, MMOBUGS; our earlier name: UpdateSliderDimensions)
    int GetValue() const;                                                           // 0x005a6d80 (Mac, MMOBUGS, eqgame.h 0x5A6D80; our earlier name: GetValue2)
    CXRect GetEndCapLeftRect() const;                                       // 0x005a6e20 (MMOBUGS; our earlier name: GetSliderTextureRect)
    CXRect GetEndCapRightRect() const;                                      // 0x005a6e90 (MMOBUGS; our earlier name: CalculateSliderRect)
    CXRect GetMiddleRangeRect() const;                                      // 0x005a6d90 (Mac, MMOBUGS; our earlier name: GetSliderBounds)
    CXRect GetThumbRect() const;                                            // 0x005a6f00 (MMOBUGS; our earlier name: GetSliderRect)
    void SetThumbToOffset(int);                                               // 0x005a6fb0 (MMOBUGS; our earlier name: SetScaledSliderValue)
    virtual int HandleLButtonUpAfterHeld(int, int, unsigned int);             // 0x005a6bc0 (override of CXWnd::HandleLButtonUpAfterHeld)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005a7310 (override of CXWnd::HandleLButtonUp)
    virtual int Draw();                                                       // 0x005a6f80 (override of CXWnd::Draw; vtable +0x0c)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005a7220 (vtable +0x34)
    virtual int HandleMouseMove(int, int, unsigned int);                      // 0x005a7380 (vtable +0x5c)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x005a7210 (vtable +0x68; return 0 -- folded with CXWnd::RequestDockInfo, defined in that file)
    virtual int OnProcessFrame();                                             // 0x005a7400 (vtable +0xac; return 0 -- folded, defined in that file)

    CButtonDrawTemplate Thumb;            // +0x0FC  ctor copies the template button; SIDL SliderDrawTemplate order
    CTextureAnimation*  Background;       // +0x128  DrawMiddleRange 0x005a6fd0 draws it in the middle range; UpdateMiddleRange 0x005a6d20 centres the bars on its height
    CTextureAnimation*  EndCapLeft;       // +0x12C  GetEndCapLeftRect 0x005a6e20 places it at the client left; DrawEndCapLeft 0x005a7050 draws it. Not SIDL order
    CTextureAnimation*  EndCapRight;      // +0x130  GetEndCapRightRect 0x005a6e90 places it at the client right; DrawEndCapRight 0x005a70d0 draws it. Not SIDL order
    int                 current_val;      // +0x134  Zeal; SetValue
    int                 Range;            // +0x138  our local name
    int                 NumTicks;         // +0x13C  SetNumTicks. Zeal says max_val
    int                 ThumbPos;         // +0x140  UpdateThumb 0x005a6d00 writes it; GetThumbRect 0x005a6f00 reads it
    int                 ThumbHeight;      // +0x144  our local name; ctor from the thumb size
    int                 CenterOffset;     // +0x148  UpdateMiddleRange 0x005a6d20; added to every rect top
    unsigned char       Held;             // +0x14C  our local name; HandleLButtonDown
    unsigned char       Clicked;          // +0x14D  our local name
    char                Unknown14E[0x2];  // +0x14E  no access found

};                                                                // 0x150 bytes

#endif // CSLIDERWND_H
