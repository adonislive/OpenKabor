// 0x1002a3f0 t3dFastFileTell: the read position of an open file, in bytes of the unpacked file; -1 without one.
#include "FastFile.h"

extern "C" int __cdecl t3dFastFileTell(FastFile* file)   // 0x1002a3f0
{
    int result = -1;
    if (file && file->packedFile->inner)
        result = file->packedFile->tell();   // 0x10083340
    return result;
}
