// COMPILE_FLAGS: /O1
// Test: calculateFileCRC32 (0x004f2c6d) - 137B target
// Try: early returns for failure paths

#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(int, int); // 0x005e3150 GlobalAlloc
extern "C" __declspec(dllimport) int __stdcall GlobalFree(void*); // 0x005e3158 GlobalFree

unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78


int __cdecl calculateFileCRC32(char* filePath, int* crcResult)   // 0x004f2c6d; (char*, int*) as PPC's EQChecksumFile gives it
{
    int fileInfo[9];

    if (_stat(filePath, (struct _stat *)(fileInfo)) != 0) return -1;  // 0x005c99a7

    void* fileBuffer = GlobalAlloc(0x40, fileInfo[5]); // 0x005e3150
    int fileHandle = ((int)fopen(filePath, "rb"));  // 0x005c7486; 0x005fd168
    if (fileHandle == 0) {
        GlobalFree(fileBuffer); // 0x005e3158
        return -1;
    }
    if (((int)fread(fileBuffer, (size_t)(fileInfo[5]), (size_t)(1), (FILE *)(fileHandle))) != 1) {  // 0x005c733e
        fclose((FILE *)(fileHandle));  // 0x005c72c1
        GlobalFree(fileBuffer); // 0x005e3158
        return -1;
    }
    fclose((FILE *)(fileHandle));  // 0x005c72c1
    int crcValue = crc32mem((char*)(fileBuffer), fileInfo[5]);   // 0x0054ce78
    GlobalFree(fileBuffer); // 0x005e3158
    *crcResult = crcValue;
    return 1;
}
