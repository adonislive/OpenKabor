// EQ_Book.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0043f0d4 calls the EQ_Overlay ctor); `new 0x5720`; vtable 0x005e76b0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_BOOK_H
#define EQ_BOOK_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Note;

class EQ_Book : public EQ_Overlay {   // vtable 0x005e76b0
public:
    EQ_Book(int);                                                             // 0x0043f0d4
    virtual ~EQ_Book();                                                       // 0x0043f1b5 (vtable slot 3)
    void AutoHelp();                                                          // 0x0043f382
    void draw();                                                              // 0x0043f48a
    void DrawBookPages();                                                     // 0x0043f607
    void drawBookText();                                                      // 0x0043f654 (Mac's and PPC's name; ours: DrawBookText)
    void loadText();                                                          // 0x0043f7cd (Mac's and PPC's name; ours: FormatBookText)
    virtual void ProcessButton(short, short);                                 // 0x0043fc5d (override of EQ_Overlay::ProcessButton; vtable slot 0)
    virtual void Activate();                                                  // 0x0043f1ed (override of EQ_Overlay::Activate)
    virtual void Deactivate();                                                // 0x0043f32e (override of EQ_Overlay::Deactivate)
    virtual void DefineImages() {}   /* inline */                                              // 0x0043fd0c (the class's own virtual, vtable slot 4, eqgame's shared code, folded; Mac EQ_Book::DefineImages(); was g_0x0043fd0c)

    short CurrentPage;              // +0x80 the left page shown (drawBookText 0x0043f654 prints it + 1 and + 2 and starts at line CurrentPage * 12; ProcessButton 0x0043fc5d steps it by 2)
    short LineCount;                // +0x82 the lines in Lines (loadText 0x0043f7cd counts them)
    short PressedButton;            // +0x84 the button held down, -1 = none (draw shows it pressed)
    char  Unknown086[0x2];          // +0x86 unknown: no access found in our code
    int   Unknown088;               // +0x88 unknown: only 0 is stored (ctor, Deactivate)
    int   Unknown08C;               // +0x8C unknown: only 0 is stored (ctor, Deactivate)
    int   MouseDown;                // +0x90 set while the mouse is down on the book (CEverQuest::LMouseDown sets it; LMouseUp / ProcessMouseEvent clear it); while set, ProcessButton only records the button in PressedButton
    int   Unknown094;               // +0x94 unknown: only the ctor stores it (0)
    int   Unknown098;               // +0x98 unknown: only 0 is stored (ctor, Deactivate)
    char  BookText[0x1000];         // +0x9C the text read (loadText 0x0043f7cd splits it; Deactivate 0x0043f32e empties it)
    char  Lines[300][0x3C];         // +0x109C the text split into lines (loadText 0x0043f7cd fills them; drawBookText 0x0043f654 / DrawBookPages 0x0043f607 print them)
    int   PageBackRect[4];          // +0x56EC the previous-page button of a book, the close button of a note (Activate)
    int   PageForwardRect[4];       // +0x56FC the next-page button of a book (Activate)
    int   CloseRect[4];             // +0x570C the close button of a book (Activate)
    EQ_Note* Item;                  // +0x571C the book or note read (Activate formats it; Deactivate marks it closed)
};                                                                // 0x5720 bytes

#define g_pBook g_0x007f9590           // 0x007f9590  the book / note reader (CEverQuest::InitOverlays news it; EQ_Main / EQ_Bag ProcessButton set its Item and Activate it); declared EQ_Book* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Book* g_0x007f9590;   // g_pBook

#endif // EQ_BOOK_H
