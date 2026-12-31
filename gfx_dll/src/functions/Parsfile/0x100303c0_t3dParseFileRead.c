/* 0x100303c0 _t3dParseFileRead: reads the next `size` bytes, or what is left of the file, and gives how many that were; -1 for an unknown
   kind of file. For a file in a pack it gives this number without looking whether the reading worked. */
#include <windows.h>
#include <stdio.h>
#include "T3dparse.h"

int __cdecl _t3dParseFileRead(ParseFile* file, void* to, int size)   /* 0x100303c0 */
{
    int result = -1;
    int count;

    switch (file->kind) {
    case 0:
        count = size;
        if (file->size - file->position < count)
            count = file->size - file->position;
        t3dFastFileRead((FastFile*)file->handle, to, count);
        file->position += count;
        result = count;
        break;
    case 1:
        ReadFile(file->handle, to, size, (DWORD*)&size, NULL);
        result = size;
        break;
    case 2:
        result = fread(to, 1, size, (FILE*)file->handle);
        break;
    }
    return result;
}
