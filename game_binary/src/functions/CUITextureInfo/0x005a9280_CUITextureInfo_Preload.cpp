
// 0x005a9280 CUITextureInfo::Preload (Mac, MMOBUGS EQClasses.h:4679 int Preload()): hands itself to UITextureInfo_Preload 0x004358ac (Mac's
// name), which creates the texture if it has no slot yet and loads it, and returns that function's result (0)
// Source shape: it returns the call's result rather than calling it alone, as CTextureFont::GetHeight 0x005a4930 does
#include "CUITextureInfo.h"
extern "C" int __cdecl UITextureInfo_Preload(CUITextureInfo* texture);   // 0x004358ac (Mac's name)
#pragma optimize("t", on)
// 0x005a9280
int CUITextureInfo::Preload() {   // 0x005a9280
    return UITextureInfo_Preload(this);   // 0x004358ac
}
#pragma optimize("s", on)
