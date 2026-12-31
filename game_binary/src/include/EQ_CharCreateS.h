// EQ_CharCreateS.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0043fdd4 calls the EQ_Overlay ctor); `new 0x1bf0`; vtable 0x005e76c4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_CHARCREATES_H
#define EQ_CHARCREATES_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Character;

class EQ_CharCreateS : public EQ_Overlay {   // vtable 0x005e76c4
public:
    EQ_CharCreateS();                                                         // 0x0043fdd4 (the definer's ctor ??0EQ_CharCreateS@@QAE@XZ)
    virtual ~EQ_CharCreateS();                                                // 0x00440b01 (vtable slot 3)
    int IsEvilRace();                                                         // 0x00440da3
    int IsClassNecromancerOrShadowKnight();                                   // 0x00440dc8 (our name; ours was IsClassNecromancerOrEnchanter)
    virtual void DefineImages();                                                      // 0x00440de0 (the class's own virtual, vtable slot 4 +0x10; Mac's and PPC's name; ours: InitializeCharacterCreationRectangles)
    void CycleThroughFHEB(int, int);                                          // 0x00441978 (Mac's and PPC's name; ours: processbutton)
    void MouseMove(short, short);                                             // 0x00443be5
    void transformText(char*);                                                // 0x00443cc5
    void draw();                                                              // 0x00443e40
    virtual void ProcessButton(short, short);                                 // 0x00441d1d (override of EQ_Overlay::ProcessButton)
    virtual void Activate();                                                  // 0x00440b3d (override of EQ_Overlay::Activate 0x0046a4ef; vtable slot 1)
    virtual void Deactivate();                                                // 0x00499eb0 (vtable slot 2: eqgame folds it with EQ_TextIO::Deactivate, same code)

    int   ButtonRects[94][4];       // +0x80 the buttons' rects, indexed by button id (draw; the deity buttons are ids 0x32..0x42)
    EQ_Character* Character;        // +0x660 the character being built (DoCharacterCreation deletes it at the end)
    int   WaitingForApproval;       // +0x664 set when the name approval 0x408B is sent; HandleWorldMessage clears it; ProcessButton returns while set
    char  Unknown668[0x200];        // +0x668 unknown: transformText only empties it ([0] = 0; its wrapping works in a local buffer); no reader
    char  SourceText[0xA00];        // +0x868 the description text transformText wraps
    char  DescriptionText[0x200];   // +0x1268 draw writes it (WriteTextHD)
    char  TextRecords[0x528];       // +0x1468 transformText's wrapped lines, which draw writes (the record shape is open)
    int   RecordCount;              // +0x1990 the lines in TextRecords (draw loops to it)
    unsigned char MinStats[7];      // +0x1994 STR DEX AGI STA INT WIS CHA at the race / class pick: the lowest a stat can be lowered to
    unsigned char MaxStats[7];      // +0x199B the same + 0x19, capped at 0x96: the ceiling when raising a stat
    unsigned char FeatureType;      // +0x19A2 the feature being changed: 0 none, 1 face, 2 hair, 3 eyes, 4 beard (also SetCCreateCamera's argument)
    char  Unknown19A3[0x1];         // +0x19A3 unknown: no access found in our code
    short Unknown19A4;              // +0x19A4 unknown: only the ctor stores it (0x38)
    short PointsLeft;               // +0x19A6 the stat points left (draw prints it; each stat click moves it by 1; 0 blocks raising)
    short StartingPoints;           // +0x19A8 the points to start from (the ctor 0x32; ProcessButton resets PointsLeft from it)
    char  DeityNames[17][30];       // +0x19AA the deity buttons' names (the ctor copies strings 0x638..0x648; draw shows them on buttons 0x32..0x42)
    short Page;                     // +0x1BA8 0 stats and appearance, 1 deity, 2 alignment (picks the ProcessButton branch)
    short Deity;                    // +0x1BAA the chosen deity (set after <Race>CanWorship passes; sent in the 0x408B approval)
    short Unknown1BAC;              // +0x1BAC unknown: only the ctor stores it (0)
    short Unknown1BAE;              // +0x1BAE unknown: only the ctor stores it (-1)
    short Unknown1BB0;              // +0x1BB0 unknown: only the ctor stores it (-1)
    short PressedButton;            // +0x1BB2 the button held down (ProcessButton stores it while MouseDown; LMouseUp clears it; draw highlights it)
    int   StateTime;                // +0x1BB4 when CreationState last stepped (EqGetTime; the 45000 and 3000 ms timeouts)
    short StatDirection;            // +0x1BB8 1 raise, -1 lower
    short StatButton;               // +0x1BBA the stat button pressed (ids 0xE..0x1B)
    int   Unknown1BBC;              // +0x1BBC unknown: only 0 is stored (ctor, LMouseUp)
    int   Unknown1BC0;              // +0x1BC0 unknown: only DoCharacterCreation stores it
    int   AlignmentDragging;        // +0x1BC4 MouseMove moves the alignment thumb only while set and Page is 2 (no code in our files sets it)
    int*  AlignmentThumbRect;       // +0x1BC8 the alignment thumb's rect (MouseMove SetRect, clamped by MinAlign / MaxAlign)
    short StartCity;                // +0x1BCC the start city (CityCanStart; InitPlayerStart's argument)
    short RaceIndex;                // +0x1BCE race id - 1 (the PC's Race is this + 1)
    unsigned char ClassIndex;       // +0x1BD0 class id - 1 (the PC's Class is this + 1)
    unsigned char Gender;           // +0x1BD1 copied to the PC's Gender
    unsigned char SelectedStat;     // +0x1BD2 the stat a stat button picks
    unsigned char Face;             // +0x1BD3 RandNbr % 8; SwitchModel / SetFHEB's argument
    unsigned char EyeColor1;        // +0x1BD4 copied to and from EQPlayer's EyeColor1
    unsigned char EyeColor2;        // +0x1BD5 copied to and from EQPlayer's EyeColor2
    unsigned char HairStyle;        // +0x1BD6 copied to and from EQPlayer's HairStyle
    unsigned char BeardStyle;       // +0x1BD7 copied to and from EQPlayer's BeardStyle
    unsigned char HairColor;        // +0x1BD8 copied to and from EQPlayer's HairColor
    unsigned char BeardColor;       // +0x1BD9 copied to and from EQPlayer's BeardColor
    unsigned char FaceVariant;      // +0x1BDA SetFHEB's index is FaceVariant * 10 + face
    unsigned char BeardType;        // +0x1BDB HasAttachedBeard's result
    int   ApprovalRequested;        // +0x1BDC when set and CreationState < 5, DoCharacterCreation sends the 0x408B approval
    int   ExitRequested;            // +0x1BE0 DoCharacterCreation leaves its loop when set
    int   Unknown1BE4;              // +0x1BE4 unknown: only the ctor stores it (1)
    int   MouseDown;                // +0x1BE8 set while the mouse is down (LMouseDown 1, LMouseUp 0); ProcessButton then only tracks the button
    short CreationState;            // +0x1BEC the creation step (the status text switch: 5 waiting, 6 finish, 7 / 0xB / 0xC rejected)
    char  Unknown1BEE[0x2];         // +0x1BEE unknown: no access found in our code
};                                                                // 0x1BF0 bytes

#define g_pCharCreateS g_0x007f95a0    // 0x007f95a0  the character creation screen (CEverQuest::DoCharacterCreation news it); declared EQ_CharCreateS* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_CharCreateS* g_0x007f95a0;   // g_pCharCreateS

#endif // EQ_CHARCREATES_H
