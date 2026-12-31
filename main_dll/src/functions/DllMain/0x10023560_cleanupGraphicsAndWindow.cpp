#include "DllMain.h"

// 0x10023560 -- releases the screen and the keyboard and, if asked to, destroys the DLL's window. Inline, as 0x100235c0 has it: the linker never
// merges an ordinary function with an inline copy (LNK2005). The pointer below makes the compiler write it out; the linker drops the pointer, because
// nothing uses it
inline void __cdecl cleanupGraphicsAndWindow(bool destroyWindow)
{
    if (primarySurface)   // 0x101c06b0
        primarySurface->Release();   // 0x101c06b0
    if (directDraw) {   // 0x101c06ac
        directDraw->SetCooperativeLevel(frontendWindow, DDSCL_NORMAL);   // 0x101c06ac, 0x101c06b4
        directDraw->Release();   // 0x101c06ac
    }
    keyboard.close();   // 0x1007fe58
    if (destroyWindow && frontendWindow)   // 0x101c06b4
        DestroyWindow(frontendWindow);   // 0x101c06b4
}

__declspec(selectany) void (__cdecl *g_writeOut_10023560)(bool) = cleanupGraphicsAndWindow;
