/* 0x10036400 _t3dScanBinaryFormatOK: 1 when the file starts as a binary one does; if it does not, the file goes back to its start: the
   place it was at is handed to _t3dParseFileSeek 0x10030450, which does not use it. */
#include <stdio.h>
#include <string.h>
#include "T3dparse.h"

extern const char _t3dWldFileBinarySignature[6];   /* 0x100c7410: 02 3d 50 00 46 01 */

int __cdecl _t3dScanBinaryFormatOK(ParseFile* file)   /* 0x10036400 */
{
    char start[6];
    int at = _t3dParseFileTell(file);
    int differ;
    int result = _t3dParseFileRead(file, start, 6) == 6 && (differ = memcmp(start, _t3dWldFileBinarySignature, 6), differ == 0);   /* 0x100c7410 */

    if (!result)
        _t3dParseFileSeek(file, at, SEEK_SET);
    return result;
}
