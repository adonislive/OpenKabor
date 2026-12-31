/* A function no code calls. The text "rt" (0x100592e4) stands in the DLL between those of 0x1002c550 and 0x1002c930, but only 0x10033ec0 much further on
   uses it. So a function between those two used it first.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known.
   In the Mac client the text "rt" stands right after "Unimplemented SisaGetTextFile", and no code there uses either; so this may have been SisaGetTextFile. */
#include <stdio.h>

FILE *unused_0x100592e4(const char *name)
{
    return fopen(name, "rt");
}
