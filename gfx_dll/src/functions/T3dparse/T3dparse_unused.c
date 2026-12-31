/* COMPILE_FLAGS: /O2 */
/* A function no code calls. The DLL has this text in front of _t3dParseError's (0x10037130) other one, though a function's texts come out
   last one first: so a function in front of it used the text already.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include <stdio.h>

int __cdecl unused_0x100f4604(char* to, const char* message, const char* name, int line)
{
    return _snprintf(to, 256, "%s\nfile: %s\nline: %d\n", message, name, line);
}
