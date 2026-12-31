/* 0x10030450 _t3dParseFileSeek: puts a file back to its start; gives 1 when that worked, else 0.
   The DLL's own mistake: offset and from are not used. _t3dScanBinaryFormatOK 0x10036400 asks for the place the file was at before; one sees
   the difference only with a FILE* that t3dParseReadWorldFromStream gets when it is not at its start and that is no binary world. */
#include <windows.h>
#include <stdio.h>
#include "T3dparse.h"

int __cdecl _t3dParseFileSeek(ParseFile* file, int offset, int from)   /* 0x10030450 */
{
    int result = 0;

    switch (file->kind) {
    case 0:
        result = t3dFastFileSeek((FastFile*)file->handle, 0, 0);
        file->position = 0;
        break;
    case 1:
        if (SetFilePointer(file->handle, 0, NULL, FILE_BEGIN) != 0xFFFFFFFF)
            result = 1;
        break;
    case 2:
        result = !fseek((FILE*)file->handle, 0, SEEK_SET);
        break;
    }
    return result;
}
