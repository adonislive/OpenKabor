// 0x1002a2e0 t3dFastFileClose: closes a file from t3dFastFileOpen and frees its handle; gives 1, or 0 when there was no file.
#include "FastFile.h"

extern "C" int __cdecl t3dFastFileClose(FastFile* file)   // 0x1002a2e0
{
    int result = 0;
    if (file) {
        result = file->packedFile->inner != 0;
        file->packedFile->close();   // 0x10083060
        delete file;
    }
    return result;
}
