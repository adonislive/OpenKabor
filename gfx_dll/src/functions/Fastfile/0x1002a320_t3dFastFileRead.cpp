// 0x1002a320 t3dFastFileRead: reads the next `size` bytes of a file, unpacked, or what is left of it. Gives 1 also when that was less than
// `size` or nothing, so the caller has to know how long the file is (t3dFastFileGetEOF); 0 only when an argument is wrong.
#include "FastFile.h"

extern "C" int __cdecl t3dFastFileRead(FastFile* file, void* to, int size)   // 0x1002a320
{
    int result = 0;
    if (file && to && size >= 0) {
        if (size > 0)
            file->packedFile->read((char*)to, size);   // 0x100830d0
        result = 1;
    }
    return result;
}
