// EQ_DragItem.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044bafa calls the EQ_Overlay ctor); `new 0xb4`; vtable 0x005e775c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_DRAGITEM_H
#define EQ_DRAGITEM_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_DragItem : public EQ_Overlay {   // vtable 0x005e775c
public:
    EQ_DragItem();                                                            // 0x0044bafa
    virtual ~EQ_DragItem();                                                   // 0x0044bce6 (scalar deleting dtor 0x0044bbb5; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
    virtual void DefineImages();                                                      // 0x0044bbd1 (the class's own virtual, vtable slot 4 +0x10; Mac's and PPC's name; ours: RegisterDragItemOverlayElements)
    void CalcRedraw2();                                                       // 0x0044bd1e
    void draw2();                                                             // 0x0044bda4
    void CalcRedraw();                                                        // 0x0044bdb9
    void draw();                                                              // 0x0044c2fe

    char  Unknown080[0x4];          // +0x80 unknown: no access found in our code
    int   CursorRect[4];            // +0x84 the cursor box at the mouse (12 x 21; CalcRedraw / CalcRedraw2 set it); draw / draw2 draw the cursor image in it
    int   LastRect[4];              // +0x94 DestRect as of the last CalcRedraw (it copies DestRect here)
    int   PreviousRect[4];          // +0xA4 the rect before that (CalcRedraw copies LastRect here, then tests the screen's redraw rects against it)
};                                                                // 0xB4 bytes

#define g_pDragItem g_0x007f9578       // 0x007f9578  the cursor overlay (CEverQuest::InitOverlays news it; CDisplay::RealRender_World calls CalcRedraw / draw on it); declared EQ_DragItem* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_DragItem* g_0x007f9578;   // g_pDragItem

#endif // EQ_DRAGITEM_H
