// EQ_CharSelS.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044835e calls the EQ_Overlay ctor); `new 0x248`; vtable 0x005e76e0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CHARSELS_H
#define EQ_CHARSELS_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_CharSelS : public EQ_Overlay {   // vtable 0x005e76e0
public:
    EQ_CharSelS();                                                            // 0x0044835e (definer's signature)
    virtual ~EQ_CharSelS();                                                   // 0x004486a5 (vtable slot 3)
    virtual void DefineImages();                                                      // 0x004486dd (the class's own virtual, vtable slot 4 +0x10; Mac's and PPC's name; ours: RegisterCharacterSelectionOverlayElements)
    void SwitchModel(unsigned char, short, unsigned char, unsigned char);     // 0x00448875
    short CountAvailableCharacters();                                         // 0x00448b0f
    void AutoHelp();                                                          // 0x00448b44
    void draw();                                                              // 0x004490ef
    void SelectCharacter(int, int);                                           // 0x0044965f
    char IsEvil(int, int, int);                                               // 0x00449893
    virtual void ProcessButton(short, short);                                 // 0x004494f6 (override of EQ_Overlay::ProcessButton)

    short SelectedCharacter;        // +0x80 the selected slot, -1 = none; 0x4E20 on the button 11 path (DoCharacterSelection sends its name)
    short ButtonGroup;              // +0x82 ProcessButton's first parameter
    short PressedButton;            // +0x84 the button held down (ProcessButton stores it while MouseDown)
    char  Unknown086[0x2];          // +0x86 unknown: no access found in our code
    int   MouseDown;                // +0x88 set while the mouse is down on the screen (LMouseDown; LMouseUp clears it)
    short Unknown08C;               // +0x8C unknown: only the ctor stores it (-1)
    short Unknown08E;               // +0x8E unknown: only the ctor stores it (-1)
    int   EnterWorldRequested;      // +0x90 buttons 8 and 11; DoCharacterSelection then enters the world
    int   QuitRequested;            // +0x94 button 10; DoCharacterSelection then quits
    int   CreateRequested;          // +0x98 an empty slot's button; DoCharacterSelection goes to character creation
    int   DeleteRequested;          // +0x9C set by EQ_Requestor2's yes button; DoCharacterSelection deletes the character
    short Unknown0A0;               // +0xA0 unknown: only the ctor stores it (-1)
    short Unknown0A2;               // +0xA2 unknown: only the ctor stores it (-1)
    short IdleCount;                // +0xA4 DoCharacterSelection counts it up to 3; ProcessButton clears it
    char  Unknown0A6[0x2];          // +0xA6 unknown: no access found in our code
    int   ButtonRects[12][4];       // +0xA8 the buttons' rects, ids 0..11 (the ctor adds them; 0..7 are the character slots)
    char  Unknown168[0x80];         // +0x168 unknown: no access found in our code (room for 8 more rects, which nothing touches)
    int   Unknown1E8[8];            // +0x1E8 unknown: only the ctor clears it; no reader
    char  Unknown208[0x40];         // +0x208 unknown: no access found in our code
};                                                                // 0x248 bytes

#define g_pCharSelS g_0x007f959c       // 0x007f959c  the character select screen (CEverQuest::DoCharacterSelection news it); declared EQ_CharSelS* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CharSelS* g_0x007f959c;   // g_pCharSelS

#endif // EQ_CHARSELS_H
