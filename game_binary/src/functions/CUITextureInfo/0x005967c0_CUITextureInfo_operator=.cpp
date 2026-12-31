
// 0x005967c0 CUITextureInfo::operator=(const CUITextureInfo&) (MMOBUGS EQClasses.h:4682; EQClasses.cpp:8605, right after Preload
// 0x00596530): Valid, the name (CXStr::operator= 0x00576140), Width, Height, TextureSlot; returns this. On the stand-in
// ObjProp_t (the measured note below)
#include "CXStr.h"
struct ObjSub_t {
};

// Left on purpose (measured; replaces a note): 0x005967c0 is CUITextureInfo's assignment (ObjProp_t is
// CUITextureInfo, ObjSub_t its Name; called by 0x0059a5a0 and 0x005965d0 under this link name, name_va.txt). Defined as
// CUITextureInfo::operator= it has to be declared in CUITextureInfo.h, and declared there out of line it changes the three
// files that assign a CUITextureInfo inline as eqgame does: CStmlWnd 0x005826a0 / 0x00584540 and CSidlManager 0x00599eb0
// (with the declaration alone the link has one unresolved ??4CUITextureInfo, from those objects). So it keeps the stand-ins.
// Left on purpose: see the note above.
struct ObjProp_t {
    char field_0;     // +0
    char pad_1[3];
    ObjSub_t sub_4;   // +4
    int field_8;      // +8
    int field_C;      // +0C
    int field_10;     // +10
    ObjProp_t* copyObjectProperties(ObjProp_t* src);   // 0x005967c0
};

#pragma optimize("t", on)
ObjProp_t* ObjProp_t::copyObjectProperties(ObjProp_t* src)   // 0x005967c0
{
    field_0 = src->field_0;
    ((CXStr*)(&sub_4))->operator=(*(CXStr*)(&src->sub_4)); // 0x00576140
    field_8 = src->field_8;
    field_C = src->field_C;
    field_10 = src->field_10;
    return this;
}
#pragma optimize("", on)
