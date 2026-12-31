// 0x005c4540 CIMEComposition::allocateImeCompositionAttributes() const (MMOBUGS EQClasses.h:2349; our earlier name:
// getImmCompositionString): the IME's composition attributes (GCS_COMPATTR 0x10: ImmGetContext 0x005c5f48, ImmGetCompositionStringW
// 0x005c5f66, ImmReleaseContext 0x005c5f36) in a new CompAttr (the bytes in a new buffer, ::operator new 0x005c675d, and their
// count); 0 when there are none
extern "C" {
    void* __stdcall ImmGetContext(void*);  // 0x005c5f48 _ImmGetContext@4 (the library_names.h prototype; IMM32.LIB linker stub)
    long __stdcall ImmGetCompositionStringW(void*, unsigned long, void*, unsigned long);  // 0x005c5f66 _ImmGetCompositionStringW@16 (the library_names.h prototype; IMM32.LIB linker stub)
    int __stdcall ImmReleaseContext(void*, void*);  // 0x005c5f36 _ImmReleaseContext@8 (the library_names.h prototype; IMM32.LIB linker stub)
}





#pragma optimize("t", on)
#include "CIMEComposition.h"
CompAttr* CIMEComposition::allocateImeCompositionAttributes() const   // 0x005c4540
{
    CompAttr* resultBuffer = 0;
    void* hIMC = ImmGetContext(Hwnd);  // 0x005c5f48
    int compLen = ImmGetCompositionStringW(hIMC, 0x10, 0, 0);  // 0x005c5f66
    if (compLen > 0) {
        resultBuffer = new CompAttr;
        resultBuffer->text = ::operator new(compLen + 1);  // 0x005c675d
        resultBuffer->len = compLen;
        ImmGetCompositionStringW(hIMC, 0x10, resultBuffer->text, compLen);  // 0x005c5f66
    }
    ImmReleaseContext(Hwnd, hIMC);  // 0x005c5f36
    return resultBuffer;
}
#pragma optimize("", on)
