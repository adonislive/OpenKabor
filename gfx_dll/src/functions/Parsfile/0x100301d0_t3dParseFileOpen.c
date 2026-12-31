/* 0x100301d0 _t3dParseFileOpen: opens a file for reading, in a pack or, without one, on the disk, and gives a record of it; NULL when it can't
   be opened. _t3dParseFileClose closes the file, _t3dParseFileDestroy frees the record. Only a file in a pack gets its size set. */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "T3dparse.h"

ParseFile* __cdecl _t3dParseFileOpen(const char* name, FastFilePack* pack)   /* 0x100301d0 */
{
    ParseFile* file = (ParseFile*)t3dAllocateMemory(sizeof(ParseFile));

    if (!file)
        return NULL;
    file->packFile = pack;
    if (pack) {
        file->kind = 0;
        file->handle = t3dFastFileOpen(pack, name);
        if (!file->handle)
            goto failed;
        t3dFastFileSeek((FastFile*)file->handle, 0, SEEK_END);
        file->size = t3dFastFileTell((FastFile*)file->handle);
        file->position = 0;
        t3dFastFileSeek((FastFile*)file->handle, 0, SEEK_SET);
    } else {
        file->kind = 1;
        file->handle = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file->handle == INVALID_HANDLE_VALUE)
            goto failed;
    }
    file->name = (char*)t3dAllocateMemory(strlen(name) + 1);
    if (file->name) {
        strcpy(file->name, name);
        return file;
    }
failed:
    t3dFreeMemory(file);
    return NULL;
}
