/* 0x10081050 t3dCreateSharedMemory: makes a block of memory of `size` bytes that other programs can use by its name. `mapping` gets its handle,
   `view` the address to read and write it at. Gives 0, -1 when the block can't be made, or -2 when it has no address. */
#include <windows.h>

int t3dCreateSharedMemory(HANDLE* mapping, void** view, unsigned int size, const char* name)
{
    int result = 0;

    *mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, size, name);
    if (*mapping == NULL) {
        result = -1;
    } else {
        *view = MapViewOfFile(*mapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
        if (*view == NULL)
            result = -2;
    }
    return result;
}
