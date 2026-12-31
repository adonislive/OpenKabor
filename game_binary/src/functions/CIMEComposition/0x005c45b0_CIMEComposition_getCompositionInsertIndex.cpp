
// 0x005c45b0 CIMEComposition::getCompositionInsertIndex() const (MMOBUGS EQClasses.h:2345; our earlier name:
// getImmCompositionStringLength): the caret's place in the composition string (GCS_CURSORPOS 0x80: ImmGetContext 0x005c5f48,
// ImmGetCompositionStringW 0x005c5f66, ImmReleaseContext 0x005c5f36)

extern "C" {
    void* __stdcall ImmGetContext(void*);  // 0x005c5f48 _ImmGetContext@4 (the library_names.h prototype; IMM32.LIB linker stub)
    long __stdcall ImmGetCompositionStringW(void*, unsigned long, void*, unsigned long);  // 0x005c5f66 _ImmGetCompositionStringW@16 (the library_names.h prototype; IMM32.LIB linker stub)
    int __stdcall ImmReleaseContext(void*, void*);  // 0x005c5f36 _ImmReleaseContext@8 (the library_names.h prototype; IMM32.LIB linker stub)
}



#pragma optimize("t", on)
#include "CIMEComposition.h"
int CIMEComposition::getCompositionInsertIndex() const   // 0x005c45b0
{
    void* hIMC = ImmGetContext(Hwnd);  // 0x005c5f48
    int len = ImmGetCompositionStringW(hIMC, 0x80, 0, 0);  // 0x005c5f66
    ImmReleaseContext(Hwnd, hIMC);  // 0x005c5f36
    return len;
}
#pragma optimize("", on)
