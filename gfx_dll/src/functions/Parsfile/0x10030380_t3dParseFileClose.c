/* 0x10030380 _t3dParseFileClose: closes a file, whichever of the three kinds it is. The record stays, for _t3dParseFileDestroy. */
#include <windows.h>
#include <stdio.h>
#include "T3dparse.h"

void __cdecl _t3dParseFileClose(ParseFile* file)   /* 0x10030380 */
{
    switch (file->kind) {
    case 0:
        t3dFastFileClose((FastFile*)file->handle);
        break;
    case 1:
        CloseHandle(file->handle);
        break;
    case 2:
        fclose((FILE*)file->handle);
        break;
    }
}
