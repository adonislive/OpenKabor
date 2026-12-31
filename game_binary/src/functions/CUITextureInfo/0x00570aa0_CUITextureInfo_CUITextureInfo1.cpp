#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00570aa0 CUITextureInfo's out-of-line default ctor ("CUITextureInfo1")
// Left on purpose: defined on the stand-in ObjState_t (CUITextureInfo.h's layout and names) under the link name
// name_va.txt / ui_members.txt give it, which its two callers (CSidlManager 0x0059a5a0, CTabWnd 0x00570880) declare:
// CUITextureInfo.h keeps the default ctor inline (CUITextureInfo() {}) for the owners whose ctors inline it, so this
// out-of-line one cannot also be CUITextureInfo::CUITextureInfo(). (The writes were pinned; plain ones give the same code,
// measured.)
struct ObjState_t {
    unsigned char Valid;         // +0x00
    char          pad1[3];
    int           NameRep;       // +0x04  Name
    int           Width;         // +0x08
    int           Height;        // +0x0C
    int           TextureSlot;   // +0x10
    ObjState_t* InitTextureInfo();   // 0x00570aa0
};
ObjState_t* ObjState_t::InitTextureInfo() {   // 0x00570aa0
    NameRep = 0;
    Valid = 0;
    TextureSlot = -1;
    return this;
}
