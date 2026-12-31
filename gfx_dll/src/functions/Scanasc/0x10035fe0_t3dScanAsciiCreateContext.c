/* 0x10035fe0 _t3dScanAsciiCreateContext: a scanner of a text file. The NULL for no memory never comes: t3dAllocateMemory 0x10081140 ends the program
   instead. */
#include "T3dparse.h"

T3D_SCANCONTEXT* __cdecl _t3dScanAsciiCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file)   /* 0x10035fe0 */
{
    T3D_MKSLEXCONTEXT* scan = (T3D_MKSLEXCONTEXT*)t3dAllocateMemory(sizeof(T3D_MKSLEXCONTEXT));

    if (!scan) {
        _t3dParseError(parser, "out of memory");
        return NULL;
    }
    scan->getToken = _t3dScanAsciiGetToken;
    scan->destroy = _t3dScanAsciiDestroyContext;
    scan->file = file;
    scan->line = 1;
    scan->parser = parser;
    scan->bUserDataNamed = 0;
    scan->bufferNext = scan->buffer;
    scan->bufferEnd = scan->buffer;
    scan->pushbackEnd = 0;
    scan->startState = 0;
    scan->previousChar = 10;            /* a new line: the file begins at the start of one */
    scan->textLength = 0;
    return (T3D_SCANCONTEXT*)scan;
}
