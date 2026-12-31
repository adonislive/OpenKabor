// EQ_Bag.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0043d433 calls the EQ_Overlay ctor); vtable 0x005e7698.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_BAG_H
#define EQ_BAG_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Container;

class EQ_Bag : public EQ_Overlay {   // vtable 0x005e7698
public:
    EQ_Bag(int);                                                              // 0x0043d433
    virtual ~EQ_Bag();                                                        // 0x0043d605 (vtable slot 3)
    void AutoHelp();                                                          // 0x0043d63d
    virtual void DefineImages() {}   /* inline */                                              // 0x0043fd0c (the class's own virtual, vtable slot 4: eqgame's shared empty function, folded; Mac EQ_Bag::DefineImages(); was g_0x0043fd0c)
    virtual void Activate(int);                                               // 0x0043d728 (slot 5, declared after slot 4: declaration order = slot order; Mac's and PPC's name, hiding EQ_Overlay::Activate() 0x0046a4ef as Mac's does; ours: InitializeBagInterface)
    void move(int, int);                                                      // 0x0043e04d (Mac's and PPC's name; ours: updateBagPosition)
    void draw();                                                              // 0x0043e1b5
    virtual void Deactivate();                                                // 0x0043de05 (override of EQ_Overlay::Deactivate)
    virtual void ProcessButton(short, short);                                 // 0x0043e76c (override of EQ_Overlay::ProcessButton)

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code
    short Width;                    // +0x84 slots per row * 0x30 (move 0x0043e04d clamps with it)
    short Height;                   // +0x86 (move 0x0043e04d clamps with it)
    int   BagIndex;                 // +0x88 indexes the saved position table g_0x0063aeb0; -1 none (the ctor)
    char  BlinkToggle;              // +0x8C draw xors 1
    char  Unknown08D[0x1];          // +0x8D unknown: no access found in our code
    short LastButton;               // +0x8E ProcessButton's second parameter; no reader
    short LastButtonGroup;          // +0x90 ProcessButton's first parameter; no reader
    short InventorySlot;            // +0x92 the bag's inventory slot ((slot + 3) * 10 builds the slot id)
    short PressedButton;            // +0x94 the button held down, -1 none (draw highlights it)
    char  Unknown096[0x2];          // +0x96 unknown: no access found in our code
    int   TradeMyBag;               // +0x98 a bag in TradeMyItems (EQ_Main::ProcessButton sets it; doTrade closes it)
    int   TradeTargetBag;           // +0x9C a bag in TradeTargetItems (ProcessButton returns while set)
    int   BankBag;                  // +0xA0 a bank bag (ProcessButton adds 2000 to the slot id)
    int   MouseDown;                // +0xA4 set while the mouse is down (LMouseDown / RMouseDown; ProcessMouseEvent clears it)
    int   IsMoving;                 // +0xA8 the bag is being moved (ProcessButton toggles it; EQ_DragItem::CalcRedraw widens the cursor area)
    int   Unknown0AC;               // +0xAC unknown: only 0 is stored (ctor, ProcessButton)
    int   SlotRects[10][4];         // +0xB0 the slots' rects (draw; ShowAltPopupNames)
    int   DoneRect[4];              // +0x150 button 10: ProcessButton closes the bag
    int   NeedsRedraw;              // +0x160 EQ_DragItem::CalcRedraw sets it (the ctor 0)
    int   CombineRect[4];           // +0x164 button 11, added only when Combine >= 9 and not 0x33
    EQ_Container* Container;        // +0x174 the open container
};

#define g_pBag1 g_0x007f9588           // 0x007f9588  the first container window (CEverQuest::InitOverlays news it); declared EQ_Bag* where used
#define g_pBag2 g_0x007f958c           // 0x007f958c  the second container window; declared EQ_Bag* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Bag* g_0x007f9588;   // g_pBag1
extern "C" EQ_Bag* g_0x007f958c;   // g_pBag2

#endif // EQ_BAG_H
