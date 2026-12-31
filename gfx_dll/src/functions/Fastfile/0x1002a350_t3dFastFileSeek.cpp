// 0x1002a350 t3dFastFileSeek: moves the read position `offset` bytes on from the start of the file (from is 0) or from where it is (1), or back
// from the end (2). Gives 1, or 0 and moves nothing: without an open file, for an offset below 0, for one as large as the file (with 1:
// as what is left of it), or for another `from`. So only offset 0 with 2 goes to the very end.
#include "FastFile.h"

extern "C" int __cdecl t3dFastFileSeek(FastFile* file, int offset, int from)   // 0x1002a350
{
    int result = 0;
    if (file && file->packedFile->inner && offset >= 0) {
        int position = file->packedFile->tell();   // 0x10083340
        int size = file->packedFile->length();     // 0x100830c0
        int move;
        switch (from) {
        case 0:
            if (offset >= size)
                goto done;
            move = offset - position;
            break;
        case 1:
            if (position + offset >= size)
                goto done;
            move = offset;
            break;
        case 2:
            if (offset >= size)
                goto done;
            move = size - position - offset;
            break;
        default:
            goto done;
        }
        result = 1;
        file->packedFile->seek(move);              // 0x10083200
    }
done:
    return result;
}
