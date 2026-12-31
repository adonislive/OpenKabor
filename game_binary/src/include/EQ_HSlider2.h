// EQ_HSlider2.h -- shared class header.
// Base EQ_Overlay (the ctor 0x004981d3 calls the EQ_Overlay ctor); `new 0x1fc`; vtable 0x005e799c.
// The item stack splitter: picks part of a stack onto the cursor. Fields from our code.
#ifndef EQ_HSLIDER2_H
#define EQ_HSLIDER2_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Item;

class EQ_HSlider2 : public EQ_Overlay {   // vtable 0x005e799c
public:
    EQ_HSlider2();                                                            // 0x004981d3
    virtual ~EQ_HSlider2();                                                   // 0x004983c8 (slot 3)
    void Activate(EQ_Item** item, int slot);                                  // 0x004986ac a stack: one item to the cursor, more opens the splitter
    virtual void ProcessButton(short, short);                                 // 0x00498ae4 (override of EQ_Overlay::ProcessButton; vtable slot 0)
    virtual void Deactivate();                                                // 0x00498ab7 (override of EQ_Overlay::Deactivate; vtable slot 2)
    void AutoHelp();                                                          // 0x00498404
    void draw();                                                              // 0x004984f5
    void AdjustSliderPosition(short);                                         // 0x00498e56
    void MouseMove(short, short);                                             // 0x00498f1c

    int ButtonRects[6][4];              // +0x080  the buttons' rects (0 the track, 1..5 the buttons), as EQ_HSlider's
    char Unknown0E0[0xE0];              // +0x0E0  unknown: no access (it fits 14 more rects, but nothing touches it)
    int* ThumbRect;                     // +0x1C0  the rect of button 4, the thumb; Activate, AdjustSliderPosition and MouseMove move it
    int Dragging;                       // +0x1C4  ProcessButton 1 on button 4; MouseMove acts while set
    int MouseDown;                      // +0x1C8  the mouse button is down (ProcessButton tests it)
    short PressedButton;                // +0x1CC  1..3 while pressed; -1 none
    short Position;                     // +0x1CE  the amount picked (AdjustSliderPosition moves it)
    unsigned char MaxQuantity;          // +0x1D0  Activate: the stack count, or 0x14 for a merchant's item
    unsigned char StackCount;           // +0x1D1  Activate copies the item's stack count
    char Unknown1D2[2];                 // +0x1D2  unknown: no access (padding)
    int Unknown1D4;                     // +0x1D4  unknown: Activate stores 0; nothing reads it
    int Unknown1D8;                     // +0x1D8  unknown: ProcessButton and both Activate functions test it, Deactivate clears it, but only 0 is ever stored
    int HouseBankMove;                  // +0x1DC  EQ_Main::ProcessButton sets 1 while HouseBankOpen; ProcessButton then sends 0x4112
    short HouseBankSlot;                // +0x1E0  EQ_Main::ProcessButton stores it; sent in 0x4112
    char Unknown1E2[2];                 // +0x1E2  unknown: no access (padding)
    int ItemSlot;                       // +0x1E4  Activate's second argument; sent in packet 0x412C
    char Unknown1E8[8];                 // +0x1E8  unknown: no access
    EQ_Item** ItemPtr;                  // +0x1F0  Activate's first argument, the slot the stack is in; AutoEat tests it
    short TakeQuantity;                 // +0x1F4  AdjustSliderPosition: Position, what goes on the cursor (BuyItem's argument)
    short LeaveQuantity;                // +0x1F6  AdjustSliderPosition: MaxQuantity - Position, what stays
    int TrackHeld;                      // +0x1F8  ProcessButton toggles it on button 0, the track
};                                                                // 0x1FC bytes

#define g_pHSlider2 g_0x007914a4       // 0x007914a4  the item stack splitter (CEverQuest::InitOverlays news it); declared EQ_HSlider2* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_HSlider2* g_0x007914a4;   // g_pHSlider2

#endif // EQ_HSLIDER2_H
