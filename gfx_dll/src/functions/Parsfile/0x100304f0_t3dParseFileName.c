/* 0x100304f0 _t3dParseFileName: the name a file was opened with; NULL for a FILE* that came without one. */
#include "T3dparse.h"

char* __cdecl _t3dParseFileName(ParseFile* file)   /* 0x100304f0 */
{
    return file->name;
}
