/* 0x100810f0 t3dAttachSharedMemoryPointer: as t3dAttachSharedMemory 0x100810a0, but only to read, and the handle is closed at once; the address
   stays good. */
#include <windows.h>

int t3dAttachSharedMemoryPointer(void** view, const char* name)
{
    HANDLE mapping;
    int result = 0;

    mapping = OpenFileMappingA(FILE_MAP_READ, TRUE, name);
    if (mapping == NULL) {
        GetLastError();
        result = -1;
    } else {
        *view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
        if (*view == NULL)
            result = -2;
        CloseHandle(mapping);
    }
    return result;
}
