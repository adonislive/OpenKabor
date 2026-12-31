// COMPILE_FLAGS: /O1
// SendExeChecksum (0x004f2ed0) -- 494B, __cdecl, /Os EBP frame (sub esp,0xc30).

#include <sys/types.h>  // for <sys/stat.h>
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread, sscanf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall GetCommandLineA(); // 0x005e3144 GetCommandLineA
extern "C" __declspec(dllimport) int __stdcall GetModuleFileNameA(int, int, int); // 0x005e3148 GetModuleFileNameA
extern "C" __declspec(dllimport) int __stdcall GetLastError(); // 0x005e314c GetLastError
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(int, unsigned int); // 0x005e3150 GlobalAlloc
extern "C" __declspec(dllimport) int __stdcall GlobalFree(void*); // 0x005e3158 GlobalFree

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78
#include "EQMisc.h"
#include "Packets.h"   // sp_chksum
extern "C" char strings_ERRORCouldnTOpenDestFile[];   // 0x0060c7b8 (the block; uses below at offsets into it)
extern "C" int  send_message(int, int, int, int, int);   // 0x0054e51a



int __cdecl SendExeChecksum()   // 0x004f2ed0
{
    int samplesRemaining;
    struct _stat fileInfo;
    char exePath[512];
    char filePath[512];
    sp_chksum packet;   // the 0x4139 message

    int commandLine = GetCommandLineA(); // 0x005e3144
    sscanf((const char *)(commandLine), "%s ", exePath);  // 0x005c6729; 0x0060c8e8

    int moduleNameLength = GetModuleFileNameA(0, (int)exePath, 0x200); // 0x005e3148
    if (moduleNameLength == 0) {
        fdebug(strings_ERRORCouldnTOpenDestFile + 264);   // 0x00564b10; 0x0060c8c0
        EQTRACE((int)(strings_ERRORCouldnTOpenDestFile + 244), GetLastError()); // 0x00402314; 0x005e314c; 0x0060c8ac
    } else {
        EQTRACE((int)(strings_ERRORCouldnTOpenDestFile + 228));   // 0x00402314; 0x0060c89c
    }

    int pathLength = ((int)strlen(exePath));  // 0x005c69d0
    if (exePath[0] == '"') {
        int charIndex = 0;
        if (pathLength > 0) {
            do {
                exePath[charIndex] = exePath[charIndex + 1];
                charIndex++;
            } while (charIndex < pathLength);
        }
        pathLength--;
    }
    if ((unsigned)pathLength > 0) {
        if (exePath[pathLength - 1] == '\\') {
            exePath[pathLength - 1] = '\0';
            pathLength--;
        }
        if ((unsigned)pathLength > 0 && exePath[pathLength - 1] == '"') {
            exePath[pathLength - 1] = '\0';
        }
    }

    ((int)strcpy(filePath, exePath));  // 0x005c63c0
    if (_stat(filePath, &fileInfo) != 0) {  // 0x005c99a7
        fdebug(strings_ERRORCouldnTOpenDestFile + 200, filePath);   // 0x00564b10; 0x0060c880
        return 0;
    }

    union { char* b; int* i; } buf;
    buf.b = (char*)GlobalAlloc(0x40, fileInfo.st_size); // 0x005e3150
    int executableFile = ((int)fopen(filePath, "rb"));  // 0x005c7486; 0x005fd168
    int bytesRead;
    if (executableFile == 0) {
        GlobalFree(buf.b); // 0x005e3158
        return 0;
    }
    bytesRead = ((int)fread(buf.b, fileInfo.st_size, (size_t)(1), (FILE *)(executableFile)));  // 0x005c733e
    if (bytesRead != 1) {
        fclose((FILE *)(executableFile));  // 0x005c72c1
        GlobalFree(buf.b); // 0x005e3158
        return 0;
    }
    fclose((FILE *)(executableFile));  // 0x005c72c1
    {
        unsigned int crc = crc32mem(buf.b, fileInfo.st_size);   // 0x0054ce78
        fdebug(strings_ERRORCouldnTOpenDestFile + 180, crc);   // 0x00564b10; 0x0060c86c
        packet.size = fileInfo.st_size;
        packet.cksum = crc;
        int totalSamples = (int)(packet.size >> 2);
        int sampleCount = totalSamples - 1;
        int i = 0;
        samplesRemaining = 0x100;
        do {
            int idx;
            if (sampleCount <= 0) {
                idx = 0;
            } else {
                idx = RandNbr();
                if (sampleCount > 0) {
                    idx = idx % (sampleCount + 1);
                } else {
                    idx = idx % totalSamples;
                }
            }
            packet.wordnum[i] = idx;
            packet.wordval[i] = buf.i[idx];
            i++;
            samplesRemaining--;
        } while (samplesRemaining != 0);
        send_message((int)&g_world, OP_ChecksumExe, (int)&packet, sizeof(packet), 1);   // 0x0054e51a
    }
    GlobalFree(buf.b); // 0x005e3158
    return 1;
}
