// EQ_DragItem2.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044d3f6 calls the EQ_Overlay ctor); vtable 0x005e7770.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_DRAGITEM2_H
#define EQ_DRAGITEM2_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_DragItem2 : public EQ_Overlay {   // vtable 0x005e7770
public:
    EQ_DragItem2();                 // 0x0044d3f6
    virtual ~EQ_DragItem2();        // 0x0044d4a9 (scalar deleting dtor 0x0044d48d; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pDragItem2 g_0x007f957c      // 0x007f957c  an image-only overlay (CEverQuest::InitOverlays 0x00544b75 news it; EQ_Main::DefineImages 0x00485ba1 registers images on its handle); declared EQ_DragItem2* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_DragItem2* g_0x007f957c;   // g_pDragItem2

#endif // EQ_DRAGITEM2_H
