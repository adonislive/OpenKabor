// COMPILE_FLAGS: /O2
/* A function no code calls. The DLL has the font's name in front of all of t3dDoFPSOverlay's (0x10069b70) other texts, though a
   function's texts come out last one first: so a function in front of it used the name already.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include "T3ddev.h"

void __cdecl unused_0x100f875c(void)
{
    pFPSOverlay = t3dCreateFont("Ariel", 14, 0, 0);
}
