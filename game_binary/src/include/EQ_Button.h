// EQ_Button.h -- shared class header.
// EQ_Overlay's button element: 0x24 bytes (`new 0x24` in EQ_Overlay::add_overlay_element 0x0046a359 / AddButton
// 0x0046a401; list link Next, EQ_Overlay::Buttons is the head). Functions 0x0043fd0d-0x0043fdb9 (one run). Fields from
// our code (its six functions and the overlays' list walks; done with the EQ_Overlay family).
// Class name: the Mac binary (EQ_Button: ctor 0x0043fd0d, Move 0x0043fd1e, SetRect_EQ 0x0043fd33, draw 0x0043fd44,
// hit 0x0043fd75, Set 0x0043fdb9); method names: Mac's and PPC's, but handleMouseClickInButtonRect 0x0043fd75 is ours
// (Mac's hit kept as a note).
// Signatures: the definers'; rect / point pointers as int* (EQ_Overlay.h convention).
#ifndef EQ_BUTTON_H
#define EQ_BUTTON_H

class EQ_Button {
public:
    EQ_Button();                                                   // 0x0043fd0d
    ~EQ_Button();                                                  // 0x0043777e: empty, the shared lone ret; on purpose no body here: a copy
                                                                   // of it in an object can move a fold group's keeper (measured for ~CRaid),
                                                                   // so dedefine.txt renames DelButtons' call
    void Move(int, int);                                           // 0x0043fd1e
    void SetRect_EQ(int*);                                         // 0x0043fd33 (Mac's and PPC's name; ours: SetOverlayElementRect)
    void draw();                                                   // 0x0043fd44 (Mac's and PPC's name; ours: drawButtonImage)
    int handleMouseClickInButtonRect(int*);                        // 0x0043fd75
    void Set(int, int);                                            // 0x0043fdb9 (Mac's and PPC's name; ours: SetOverlayElementVisibility)


    short State;                        // +0x00  0 up, 1 down: a click toggles it (Mode 0) or sets it (Mode set); AddButton's fifth argument starts it
    char Unknown02[2];                  // +0x02  unknown: no access (padding)
    int Rect[4];                        // +0x04  where it is (SetRect_EQ 0x0043fd33 sets it; Move 0x0043fd1e offsets it; handleMouseClickInButtonRect 0x0043fd75 tests clicks in it)
    short Id;                           // +0x14  the id the overlay's ProcessButton gets
    short UpImage;                      // +0x16  the image drawn while State is 0 (an index into the image table 0x0079541c; -1 none)
    short DownImage;                    // +0x18  the image drawn while State is set (-1 none)
    short Mode;                         // +0x1A  0: a click toggles State; else a click sets it
    short Priority;                     // +0x1C  -1 none (AddButton); MouseUp lets a higher one take the click
    char Unknown1E[2];                  // +0x1E  unknown: no access (padding)
    EQ_Button* Next;                    // +0x20  the overlay's list (EQ_Overlay::Buttons)
};                                                                 // 0x24 bytes

#endif // EQ_BUTTON_H
