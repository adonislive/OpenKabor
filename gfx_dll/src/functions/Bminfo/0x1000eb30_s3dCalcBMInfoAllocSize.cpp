/* 0x1000eb30 s3dCalcBMInfoAllocSize: the memory a bitmap of a pack file takes: the record, the file names (and a list of them when
   there are more) and the tag; 0 without a pack. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl s3dCalcBMInfoAllocSize(const char* tag, unsigned int count, char** names, FastFilePack* pack)   /* 0x1000eb30 */
{
    unsigned int size = 0;
    unsigned int i;

    if (pack) {
        if (count == 1)
            size = sizeof(T3D_tagBMINFO) + strlen(names[0]) + 1;
        else {
            size = sizeof(T3D_tagBMINFO) + count * sizeof(char*);
            for (i = 0; i < count; i++)
                size += strlen(names[i]) + 1;
        }
        if (tag)
            size += strlen(tag) + 1;
    }
    return size;
}
