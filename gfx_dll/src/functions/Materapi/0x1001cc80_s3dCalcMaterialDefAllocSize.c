/* 0x1001cc80 s3dCalcMaterialDefAllocSize: how many bytes s3dDefineMaterial needs, with the tag. */
#include "Materapi.h"

unsigned int __cdecl s3dCalcMaterialDefAllocSize(const char* tag)   /* 0x1001cc80 */
{
    unsigned int size = sizeof(MaterialDefinition);

    if (tag)
        size += strlen(tag) + 1;
    return size;
}
