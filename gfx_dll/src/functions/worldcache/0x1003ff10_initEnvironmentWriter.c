/* 0x1003ff10 initEnvironmentWriter (our name; initEnvironmentFile here before): the writer gets its file and the place in it; always 0. */
#include "worldcache.h"

int __cdecl initEnvironmentWriter(EnvironmentWriter* writer, FILE* file)   /* 0x1003ff10 */
{
    writer->file = file;
    writer->start = ftell(file);
    return 0;
}
