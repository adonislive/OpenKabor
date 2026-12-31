/* 0x100302c0 createParseFileFromStream (our name; t3dCreateWorldObject here before): makes the record of a FILE* that is open already; it is
   read from where it stands. name: what error messages call it, or NULL. The third parameter is not used. The NULL for no memory never comes:
   t3dAllocateMemory 0x10081140 ends the program instead. */
#include <stdio.h>
#include <string.h>
#include "T3dparse.h"

ParseFile* __cdecl createParseFileFromStream(void* stream, const char* name, int unused, FastFilePack* pack)   /* 0x100302c0 */
{
    ParseFile* file = (ParseFile*)t3dAllocateMemory(sizeof(ParseFile));

    if (!file)
        return NULL;
    file->kind = 2;
    file->packFile = pack;
    file->handle = stream;
    file->position = ftell((FILE*)stream);
    file->name = NULL;
    if (name) {
        file->name = (char*)t3dAllocateMemory(strlen(name) + 1);
        if (file->name) {
            strcpy(file->name, name);
        } else {
            t3dFreeMemory(file);
            return NULL;
        }
    }
    return file;
}
