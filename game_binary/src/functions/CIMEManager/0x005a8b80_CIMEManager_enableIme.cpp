// 0x005a8b80 CIMEManager::enableIme (MMOBUGS; our earlier name: toggleIMEContext): with 1 gives the window back its saved IME context and shows the status window, with 0 takes the context away and hides it
extern "C" void* __stdcall ImmAssociateContext(void*, void*);  // 0x005c5f30 _ImmAssociateContext@8 (the library_names.h prototype; IMM32.LIB linker stub)
extern "C" void* __stdcall ImmGetContext(void*);  // 0x005c5f48 _ImmGetContext@4 (the library_names.h prototype; IMM32.LIB linker stub)
extern "C" int __stdcall ImmSetOpenStatus(void*, int);  // 0x005c5f42 _ImmSetOpenStatus@8 (the library_names.h prototype; IMM32.LIB linker stub)
extern "C" int __stdcall ImmNotifyIME(void*, unsigned long, unsigned long, unsigned long);  // 0x005c5f3c _ImmNotifyIME@16 (the library_names.h prototype; IMM32.LIB linker stub)
extern "C" int __stdcall ImmReleaseContext(void*, void*);  // 0x005c5f36 _ImmReleaseContext@8 (the library_names.h prototype; IMM32.LIB linker stub)

#pragma optimize("t", on)
#include "CIMEManager.h"
#include "CIMEStatusBar.h"
#include "CIMEComposition.h"
void CIMEManager::enableIme(bool shouldRestore)   // 0x005a8b80
{
    int ctx = (int)imeCtx;
    char isNull = !ctx;

    if (shouldRestore) {
        if (isNull)
            return;
        ImmAssociateContext(hwnd, (void*)ctx);  // 0x005c5f30
        imeCtx = 0;
        compWnd->show(editCtx); // 0x005c3760
        return;
    }

    if (!isNull)
        return;

    imeCtx = ImmGetContext(hwnd);  // 0x005c5f48
    if (getInputLanguage() == 3) { // 0x005a8d30
        editCtx->EditWnd = 0;
    } else if (getInputLanguage() == 6) { // 0x005a8d30
        ImmSetOpenStatus(imeCtx, 0);  // 0x005c5f42
    }

    if (imeCtx) {
        ImmNotifyIME(imeCtx, 0x15, 1, 0);  // 0x005c5f3c
        ImmAssociateContext(hwnd, 0);  // 0x005c5f30
        ImmReleaseContext(hwnd, imeCtx);  // 0x005c5f36
        compWnd->hide(); // 0x005c3d80
    }
}
#pragma optimize("", on)
