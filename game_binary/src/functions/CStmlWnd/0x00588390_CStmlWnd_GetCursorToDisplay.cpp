#include "CStmlWnd.h"
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
#include "CXWnd.h"

// 0x00588390 CStmlWnd::GetCursorToDisplay (Mac, MMOBUGS GetCursorToDisplay() const; slot 12; was ours, ProcessSelectedItem): CXWnd's
// cursor 0x00573e80; with a link under the mouse (HoverElementId), it first asks the parent about it (IsLinkActive 0x00589130), the
// answer unused
#include "Interlocked.h"
#pragma optimize("t", on)
struct StmlCmd_0x588390 {
    int f0;
    int f4;
    CXStr text;
    int fC;
};
// Left on purpose: the definer's declaration -- 0x00589bc0 (ArrayClass2/0x00589bc0_ArrayClass2_SLinkInfo_GetElementRefIdx.cpp) is still defined on stub_0x00589bc0 under that link name (name_va.txt), so the call goes through it.
struct stub_0x00589bc0 {   // definer's declaration (?GetElementRefIdx@stub_0x00589bc0@@QAEHH@Z)
    int GetElementRefIdx(int key);   // 0x00589bc0
};
// 0x00588390 (was the stand-in stub_0x588390::g_0x00588390 -- the real virtual, so the vtable slot reaches it)
CTextureAnimation* CStmlWnd::GetCursorToDisplay() const {
    void* result = (void*)CXWnd::GetCursorToDisplay(); // 0x00573e80
    int idx = HoverElementId;
    if (idx >= 0 && idx < LinkElements.Count) {
        StmlCmd_0x588390* entry = (StmlCmd_0x588390*)((stub_0x00589bc0*)&LinkElements)->GetElementRefIdx(idx);   // 0x00589bc0
        (this->*(void (CStmlWnd::*)(StmlCmd_0x588390) const)&CStmlWnd::IsLinkActive)(*entry);   // 0x00589130 (left on purpose: this file's StmlCmd_0x588390, the definer's layout; its char result unused)
    }
    return (CTextureAnimation*)result;
}
#pragma optimize("", on)
