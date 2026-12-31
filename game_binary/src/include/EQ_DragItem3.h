// EQ_DragItem3.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044d4b4 calls the EQ_Overlay ctor); vtable 0x005e7780.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_DRAGITEM3_H
#define EQ_DRAGITEM3_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_DragItem3 : public EQ_Overlay {   // vtable 0x005e7780
public:
    EQ_DragItem3();                 // 0x0044d4b4
    virtual ~EQ_DragItem3();        // 0x0044d567 (scalar deleting dtor 0x0044d54b; vtable slot 3 -- slots 0-2 are EQ_Overlay's)
};

#define g_pDragItem3 g_0x007f9580      // 0x007f9580  an image-only overlay (CEverQuest::InitOverlays 0x00544b75 news it; EQ_Main::DefineImages 0x00485ba1 registers images on its handle); declared EQ_DragItem3* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_DragItem3* g_0x007f9580;   // g_pDragItem3

#endif // EQ_DRAGITEM3_H
