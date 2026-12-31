#include "CSkillsSelectWnd.h"
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void*); // 0x005e3008 DeleteObject

// 0x0055aec1 KillFont
void __cdecl KillFont(struct HFONT__* fontHandle) {   // 0x0055aec1
    if (fontHandle != 0) {
        DeleteObject(fontHandle); // 0x005e3008
    }
}
