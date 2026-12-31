/* 0x100304b0 _t3dParseFileTell: how far a file is read, in bytes from its start; -1 for an unknown kind of file. */
#include <windows.h>
#include <stdio.h>
#include "T3dparse.h"

int __cdecl _t3dParseFileTell(ParseFile* file)   /* 0x100304b0 */
{
    switch (file->kind) {
    case 0:
        return t3dFastFileTell((FastFile*)file->handle);
    case 1:
        return SetFilePointer(file->handle, 0, NULL, FILE_CURRENT);
    case 2:
        return ftell((FILE*)file->handle);
    }
    return -1;
}
