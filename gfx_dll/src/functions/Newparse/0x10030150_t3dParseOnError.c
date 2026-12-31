/* 0x10030150 _t3dParseOnError: shows what is wrong with a world file in a message box. Gives 1. */
#include <windows.h>
#include "T3dparse.h"

int __cdecl _t3dParseOnError(T3D_PARSECONTEXT* parser, const char* text)   /* 0x10030150 */
{
    MessageBoxA(NULL, text, "World File Parser", MB_SETFOREGROUND | MB_TASKMODAL | MB_ICONHAND);
    return 1;
}
