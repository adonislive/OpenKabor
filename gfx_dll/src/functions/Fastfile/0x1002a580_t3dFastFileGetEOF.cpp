// 0x1002a580 t3dFastFileGetEOF: the size of an open file, unpacked, in bytes; -1 without one.
#include "FastFile.h"

extern "C" int __cdecl t3dFastFileGetEOF(FastFile* file)   // 0x1002a580
{
    int result = -1;
    if (file && file->packedFile->inner)
        result = file->packedFile->length();   // 0x100830c0
    return result;
}
