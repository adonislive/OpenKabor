// COMPILE_FLAGS: /O1 /Ot /GX-
#include "rdplib.h"   // rdplib declarations (real names, one header)

extern "C" __declspec(dllimport) int __stdcall ReadFile(int, void*, unsigned int, unsigned int*, void*); // 0x005e31b8 ReadFile
extern "C" __declspec(dllimport) int __stdcall GetOverlappedResult(int, void*, unsigned int*, int); // 0x005e31dc GetOverlappedResult
extern "C" __declspec(dllimport) int __stdcall timeGetTime(void); // 0x005e32c8 timeGetTime
extern "C" __declspec(dllimport) int __stdcall GetLastError(void); // 0x005e314c GetLastError
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// label: Win32's OVERLAPPED, declared here because the build declares its Win32 calls itself (library_names.h) and includes
// no <windows.h>.
struct OVL { int Internal; int InternalHigh; int Offset; int OffsetHigh; int hEvent; };   // Win32's OVERLAPPED

// 0x00564940
void __cdecl serial_rx_fill(serial_rx_t* bufferInfo, void* fileHandle)
{
    int hFile = (int)fileHandle;
    serial_rx_t* rx = bufferInfo;
    unsigned int bytesRead;
    unsigned int bytesToRead;
    do {
        unsigned int lpBuffer = (unsigned int)rx->write_pos;   // fill from the write position, up to the read position or the end of the ring
        if (lpBuffer < (unsigned int)rx->read_pos) {
            bytesToRead = (unsigned int)rx->read_pos - lpBuffer;
        } else {
            bytesToRead = ((int)rx->head - (int)lpBuffer) + rx->max_size;
            if (rx->size == rx->max_size) {   // full
                return;
            }
        }
        if (bytesToRead == 0) {
            return;
        }
        OVL overlapped;
        memset(&overlapped, 0, sizeof(overlapped));
        int readResult = ReadFile(hFile, (void*)lpBuffer, bytesToRead, &bytesRead, &overlapped); // 0x005e31b8
        if (readResult != 0) goto LAB_success;
        if (GetLastError() == 0x3e5) { // 0x005e314c
            readResult = GetOverlappedResult(hFile, &overlapped, &bytesRead, 1); // 0x005e31dc
            if (readResult == 0) {
                bytesRead = readResult;
            } else {
                goto LAB_success;
            }
        }
        timeGetTime(); // 0x005e32c8
        GetLastError(); // 0x005e314c
        goto LAB_check;
LAB_success:
        rx->write_pos = rx->write_pos + (int)bytesRead;
        if (rx->write_pos == rx->head + rx->max_size) {
            rx->write_pos = rx->head;
        }
        rx->size = rx->size + (int)bytesRead;
LAB_check: ;
    } while (bytesRead >= bytesToRead);
}
