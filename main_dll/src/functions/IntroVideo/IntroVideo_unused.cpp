/* Functions no code calls. The texts "license.txt" (0x10058940) and "eqlicense.txt" (0x1005894c) stand in the DLL behind 0x10025cc0's "eqintro.smk"
   (0x10058934) and before 0x10026340's "readonce.txt" (0x1005895c), but only 0x100267a0, behind them, uses them; and the C library's fgetc (0x10041904)
   stands between the code brought by 0x100235c0 (exit, 0x10041802) and by 0x1002aaf0 (towupper, 0x10041935), but only 0x10030320, 0x10031b20 and
   0x10032ff0, behind them, use it. So a function between 0x10025cc0 and 0x10026340 used them first (eqlicense.txt is opened first
   here: the other way round the two texts would change places).
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
#include <stdio.h>

FILE *unused_0x10058940()
{
    fopen("eqlicense.txt", "r");
    return fopen("license.txt", "r");
}

int unused_0x10041904(FILE *file)
{
    return fgetc(file);
}
