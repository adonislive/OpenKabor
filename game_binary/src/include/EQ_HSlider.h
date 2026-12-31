// EQ_HSlider.h -- shared class header.
// Base EQ_Overlay (the ctor 0x00497789 calls the EQ_Overlay ctor); `new 0x1f0`; vtable 0x005e798c.
// The coin splitter: picks an amount of one coin type onto the cursor. Fields from our code.
#ifndef EQ_HSLIDER_H
#define EQ_HSLIDER_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_HSlider : public EQ_Overlay {   // vtable 0x005e798c
public:
    EQ_HSlider();                                                             // 0x00497789
    virtual ~EQ_HSlider();                                                    // 0x00497984 (slot 3)
    void Activate(int* coins, unsigned char coinType, int containerId);       // 0x00497c62 opens it at the mouse on a coin count (unsigned char: Mac, PPC)
    void AdjustScrollPosition(short step);                                    // 0x004980b6 moves Amount and the thumb (our code's name; its file was ScrollControl_AdjustScrollPosition)
    void AutoHelp();                                                          // 0x004979bc
    void draw();                                                              // 0x00497aad
    void MouseMove(short, short);                                             // 0x00498147
    virtual void ProcessButton(short, short);                                 // 0x00497fc7 (override of EQ_Overlay::ProcessButton; vtable slot 0)
    virtual void Deactivate();                                                // 0x00497e01 (override of EQ_Overlay::Deactivate)

    int ButtonRects[6][4];              // +0x080  the buttons' rects (0 the track, 1..5 the buttons); MouseMove reads the track's limits
    char Unknown0E0[0xE0];              // +0x0E0  unknown: no access (it fits 14 more rects, but nothing touches it)
    int* ThumbRect;                     // +0x1C0  the rect of button 4, the thumb (the ctor finds it in Buttons); MouseMove moves it
    int Dragging;                       // +0x1C4  ProcessButton 1 on button 4; MouseMove acts while set
    int MouseDown;                      // +0x1C8  the mouse button is down (ProcessButton tests it)
    short PressedButton;                // +0x1CC  1..3 while pressed; -1 none
    char Unknown1CE[2];                 // +0x1CE  unknown: no access (padding)
    int* CoinSource;                    // +0x1D0  the coin count the amount comes from (Deactivate subtracts Amount through it)
    unsigned char CoinType;             // +0x1D4  1 platinum .. 4 copper (Deactivate copies it to CDisplay)
    char Unknown1D5[3];                 // +0x1D5  unknown: no access (padding)
    int Amount;                         // +0x1D8  MouseMove computes it; Deactivate moves it onto the cursor
    int HouseBankMove;                  // +0x1DC  EQ_Main::ProcessButton sets 1 while HouseBankOpen; Deactivate then sends 0x4111
    short Unknown1E0;                   // +0x1E0  unknown: only the ctor stores it (0); nothing reads it
    char Unknown1E2[2];                 // +0x1E2  unknown: no access (padding)
    int CoinContainerId;                // +0x1E4  Deactivate sends it in packet 0x412D
    int Cancelled;                      // +0x1E8  set before Deactivate to skip the move
    int TrackHeld;                      // +0x1EC  ProcessButton toggles it on button 0, the track
};                                                                // 0x1F0 bytes

#define g_pHSlider g_0x007952f4        // 0x007952f4  the coin splitter (CEverQuest::InitOverlays news it); declared EQ_HSlider* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_HSlider* g_0x007952f4;   // g_pHSlider

#endif // EQ_HSLIDER_H
