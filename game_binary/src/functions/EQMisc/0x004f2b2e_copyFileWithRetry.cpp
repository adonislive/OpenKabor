// 0x004f2b2e copyFileWithRetry __cdecl
// Conditional-callee-save: EDI in prologue, EBX/ESI pushed after first check
// Tail-merge: fread-fail and fwrite-fail share sprintf+OR+fclose tail

#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread, fwrite, sprintf (the real C runtime header)
extern "C" char strings_ERRORCouldnTWriteToDestFile[];   // 0x0060c700
extern "C" char strings_ERRORCouldnTOpenDestFile[];   // 0x0060c7b8
extern "C" {
}

extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(int, int); // 0x005e3150 GlobalAlloc
extern "C" __declspec(dllimport) int __stdcall GlobalFree(void*); // 0x005e3158 GlobalFree
extern "C" __declspec(dllimport) void __stdcall Sleep(int); // 0x005e315c Sleep
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, char*, int, int); // 0x005e3284 MessageBoxA


extern "C" int __cdecl copyFileWithRetry(char* sourceFilePath, char* destFilePath, char* errorBuffer)   // 0x004f2b2e; (char*, char*, char*) as PPC's EQCopyFile gives it
{
    int fileInfo[9];

    if (_stat(sourceFilePath, (struct _stat *)(fileInfo)) != 0) {  // 0x005c99a7
        sprintf(errorBuffer, strings_ERRORCouldnTOpenDestFile + 112, sourceFilePath);  // 0x005c5f6c; 0x0060c828
        return -1;
    }

    void* fileBuffer = GlobalAlloc(0x40, fileInfo[5]); // 0x005e3150
    int fileHandle = ((int)fopen(sourceFilePath, "rb"));  // 0x005c7486; 0x005fd168
    int returnCode;

    if (fileHandle == 0) {
        sprintf(errorBuffer, strings_ERRORCouldnTOpenDestFile + 68, sourceFilePath);  // 0x005c5f6c; 0x0060c7fc
        returnCode = -1;
        goto cleanup;
    }

    if (((int)fread(fileBuffer, (size_t)(fileInfo[5]), (size_t)(1), (FILE *)(fileHandle))) != 1) {  // 0x005c733e
        sprintf(errorBuffer, strings_ERRORCouldnTOpenDestFile + 36, sourceFilePath);  // 0x005c5f6c; 0x0060c7dc
        returnCode = -1;
        goto fclose_and_cleanup;
    }

    fclose((FILE *)(fileHandle));  // 0x005c72c1

    {
        int retry = 0;
        while (true) {
            while (true) {
                fileHandle = ((int)fopen(destFilePath, "wb"));  // 0x005c7486; 0x005fd16c
                if (fileHandle != 0) goto write_data;
                sprintf(errorBuffer, strings_ERRORCouldnTOpenDestFile, destFilePath);  // 0x005c5f6c; 0x0060c7b8
                Sleep(0x7d0); // 0x005e315c
                if (++retry > 3) break;
            }
            retry = 0;
            if (MessageBoxA(0, errorBuffer, (int)"EverQuest", 0x40005) == 2) { // 0x005e3284; 0x0060c7ac
                sprintf(errorBuffer, strings_ERRORCouldnTWriteToDestFile + 40, destFilePath);  // 0x005c5f6c; 0x0060c728
                returnCode = -1;
                goto cleanup;
            }
        }
    }

write_data:
    if (((int)fwrite(fileBuffer, (size_t)(fileInfo[5]), (size_t)(1), (FILE *)(fileHandle))) != 1) {  // 0x005c7499
        sprintf(errorBuffer, strings_ERRORCouldnTWriteToDestFile, destFilePath);  // 0x005c5f6c; 0x0060c700
        returnCode = -1;
    }
    else {
        returnCode = 1;
    }

fclose_and_cleanup:
    fclose((FILE *)(fileHandle));  // 0x005c72c1

cleanup:
    GlobalFree(fileBuffer); // 0x005e3158
    return returnCode;
}
