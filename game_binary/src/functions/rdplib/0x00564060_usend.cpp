// 0x00564060 usend
#include <stdlib.h>  // rand (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

// rdp_crc 0x00562c90 (rdplib.h)
extern "C" unsigned int __stdcall htonl(unsigned int);   // 0x0056cf7e _htonl@4 (library_names.h:144; WSOCK32 linker stub; this file's types kept)
// rdp_encode 0x00562f40 (rdplib.h)
extern "C" int __stdcall sendto(unsigned int s, const char* buf, int len, int flags, const void* to, int tolen);   // 0x0056cfcc _sendto@24 (library_names.h:157; WSOCK32 linker stub)
extern "C" int __stdcall WSAGetLastError();   // 0x0056cfc0 _WSAGetLastError@0 (library_names.h:155; WSOCK32 linker stub)

// 0x00564060
unsigned int __cdecl usend(int socket, iov_t* segmentListPtr, unsigned int segmentCount,
                         const void* destAddr, unsigned int usePadding, unsigned int useCrc)   // the address stays const void*: rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    char buffer[0x8000];
    unsigned int dataLength = 0;

    if (segmentCount > 0) {
        unsigned int* currentSegment = &segmentListPtr->size;   // label: the walk points at each iov_t's size (the original's pointer); its data pointer is the word before
        unsigned int n = segmentCount;
        do {
            unsigned int segLen = *currentSegment;
            char* destPtr = buffer + dataLength;
            memcpy(destPtr, (const void*)currentSegment[-1], segLen);
            dataLength += segLen;
            currentSegment += sizeof(iov_t) / sizeof(unsigned int);
            n--;
        } while (n != 0);
    }

    int up = usePadding;
    if (useCrc != 0 || up != 0) {
        unsigned int crc = rdp_crc(0, (const char*)(buffer), dataLength);   // 0x00562c90
        unsigned int networkOrderCrc = htonl(crc);   // 0x0056cf7e
        *(unsigned int*)(buffer + dataLength) = networkOrderCrc;
        dataLength += 4;
        if (up != 0) {
            int paddedLen = (int)((dataLength + 8) & 0xfffffff8);
            up = (int)dataLength;
            if (up < paddedLen) {
                do {
                    buffer[up] = (char)rand();  // 0x005c71c0
                    up++;
                } while (up < paddedLen);
            }
            buffer[paddedLen - 1] = ((char)paddedLen - (char)dataLength) | (buffer[paddedLen - 1] & 0xf0);
            rdp_encode((void*)(buffer), paddedLen / 8);   // 0x00562f40
            dataLength = paddedLen;
        }
    }

    if ((unsigned int)sendto(socket, buffer, dataLength, 0, destAddr, 0x10) != dataLength) {   // 0x0056cfcc
        return (WSAGetLastError() == 0x2733) ? 5 : 1;   // 0x0056cfc0
    }
    return 0;
}
