/* 0x10036070 _t3dScanAsciiInput: the next character of a text file; -1 at the end, and also when reading fails: the message for that
   comes only for a file of an unknown kind (_t3dParseFileRead 0x100303c0). A byte 0xFF gives -1 too: the DLL's own mistake. Named as in
   the PPC client, readNextCharFromBuffer here before. */
#include "T3dparse.h"

int __cdecl _t3dScanAsciiInput(T3D_MKSLEXCONTEXT* scan)   /* 0x10036070 */
{
    int count;

    if (scan->bufferNext < scan->bufferEnd)
        return *scan->bufferNext++;
    count = _t3dParseFileRead(scan->file, scan->buffer, sizeof(scan->buffer));
    if (count > 0) {
        scan->bufferEnd = scan->buffer + count;
        scan->bufferNext = scan->buffer + 1;
        return scan->buffer[0];
    }
    if (count < 0)
        _t3dParseError(scan->parser, "ASCII scanner: read error");
    return -1;
}
