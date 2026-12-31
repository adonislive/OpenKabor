extern "C" {
    int __stdcall ImmReleaseContext(void*, void*);  // 0x005c5f36 _ImmReleaseContext@8 (the library_names.h prototype; IMM32.LIB linker stub)
    void* __stdcall ImmGetContext(void*);  // 0x005c5f48 _ImmGetContext@4 (the library_names.h prototype; IMM32.LIB linker stub)
    long __stdcall ImmGetCompositionStringW(void*, unsigned long, void*, unsigned long);  // 0x005c5f66 _ImmGetCompositionStringW@16 (the library_names.h prototype; IMM32.LIB linker stub)
}

// 0x005c44d0 CIMEComposition::allocateImeCompositionString(long) const (MMOBUGS EQClasses.h:2350; our earlier name:
// getIMECompositionString): the IME's string of the given kind (ImmGetContext 0x005c5f48, ImmGetCompositionStringW 0x005c5f66,
// ImmReleaseContext 0x005c5f36) in a new NUL-ended wide buffer (::operator new 0x005c675d) the caller deletes; 0 when empty
#pragma optimize("t", on)
#include "CIMEComposition.h"
unsigned short* CIMEComposition::allocateImeCompositionString(long compositionType) const   // 0x005c44d0
{
    unsigned short* result = 0;
    void* hIMC = ImmGetContext(Hwnd);  // 0x005c5f48
    int size = ImmGetCompositionStringW(hIMC, compositionType, 0, 0);  // 0x005c5f66
    if (size > 0) {
        // Left on purpose (measured): the size halved as unsigned; as size >> 1 the function keeps its size
        // (0x70) but its bytes differ.
        unsigned int numChars = (unsigned int)size >> 1;
        result = (unsigned short*)::operator new(numChars * 2 + 2);  // 0x005c675d
        ImmGetCompositionStringW(hIMC, compositionType, result, size);  // 0x005c5f66
        result[numChars] = 0;
    }
    ImmReleaseContext(Hwnd, hIMC);  // 0x005c5f36
    return result;
}
#pragma optimize("", on)
