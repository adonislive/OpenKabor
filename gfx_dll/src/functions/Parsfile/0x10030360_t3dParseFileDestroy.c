/* 0x10030360 _t3dParseFileDestroy: frees the record of a file; _t3dParseFileClose closes the file itself. */
#include "T3dparse.h"

void __cdecl _t3dParseFileDestroy(ParseFile* file)   /* 0x10030360 */
{
    if (file->name)
        t3dFreeMemory(file->name);
    t3dFreeMemory(file);
}
