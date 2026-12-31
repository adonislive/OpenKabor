/* A function no code calls. The character sets of the C library's input.obj, the code of sscanf and fscanf, are in the DLL (" \t-\r]" 0x1005d940
   and "]" 0x1005d948), but no code uses them. ungetc (0x1004b371), which input.obj asks for, stands after _filwbuf (0x1004b28a); fgetwc.obj, which the
   fgetws of 0x1002e1d0 brings, asks for both. With this file in front of 0x1002e1d0, ungetc stands in front of _filwbuf (tried); so a function after
   0x1002e1d0 used one of the two. It could also stand right after 0x10030320 (tried); where the range ends is not known.
   HostList_unused.cpp names sscanf too: with that one there, the DLL comes out the same without this function, when the table of DllMain_unused.c gets
   one address more (tried).
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include <stdio.h>

int unused_0x1005d940(const char *text, int *value)
{
    return sscanf(text, "%d", value);
}
