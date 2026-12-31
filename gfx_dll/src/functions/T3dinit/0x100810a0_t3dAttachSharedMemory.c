/* 0x100810a0 t3dAttachSharedMemory: opens the block of shared memory another program made under this name (t3dCreateSharedMemory 0x10081050), to
   read and write. `mapping` gets its handle, `view` its address. Gives 0, -1 when there is no such block, or -2 when it has no address. */
#include <windows.h>

int t3dAttachSharedMemory(HANDLE* mapping, void** view, const char* name)
{
    int result = 0;

    *mapping = OpenFileMappingA(FILE_MAP_WRITE, TRUE, name);
    if (*mapping == NULL) {
        GetLastError();
        result = -1;
    } else {
        *view = MapViewOfFile(*mapping, FILE_MAP_WRITE, 0, 0, 0);
        if (*view == NULL)
            result = -2;
    }
    return result;
}
