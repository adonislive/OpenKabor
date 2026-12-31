// COMPILE_FLAGS: /O2 /GR
/* A function no code calls. The DLL has the type records of ShareBase (0x100f9ab0) and SharedArray<char>::SharedT (0x100f9ac8) and the
   latter's vtable (0x100c77f4) in front of those of _PackFileData, which open 0x10082d90 brings: so a function in front of it
   made such an array. The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include "SharedString.h"

SharedArray<char>::SharedT* unused_0x100f9ab0(char* text, int length)
{
    return new SharedArray<char>::SharedT(text, length);
}
