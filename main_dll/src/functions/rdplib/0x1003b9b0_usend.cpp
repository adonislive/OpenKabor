#include <stdlib.h>
#include "rdplib.h"

// 0x1003b9b0 usend (the Mac client's name) -- sends a packet made of count pieces. With useCrc or useEncryption a CRC goes after it; useEncryption also
// fills it up to a multiple of 8 with random bytes and encrypts it. Returns 0, 5 when the socket is busy, 1 for another error. There is room for 0x258
// bytes; the DLL's largest packet needs 0x228
unsigned int __cdecl usend(int socket, iov_t* iov, unsigned int count, const sockaddr* to, unsigned int useEncryption,
                           unsigned int useCrc)
{
    char buffer[0x258];
    unsigned int dataLength = 0;

    if (count > 0) {
        unsigned int* currentSegment = &iov->size;
        unsigned int piecesLeft = count;
        do {
            unsigned int segLen = *currentSegment;
            char* destPtr = buffer + dataLength;
            memcpy(destPtr, (const void*)currentSegment[-1], segLen);
            dataLength += segLen;
            currentSegment += sizeof(iov_t) / sizeof(unsigned int);
            piecesLeft--;
        } while (piecesLeft != 0);
    }

    if (useCrc != 0 || useEncryption != 0) {
        unsigned int crc = rdp_crc(0, buffer, dataLength);
        unsigned int networkOrderCrc = htonl(crc);
        *(unsigned int*)(buffer + dataLength) = networkOrderCrc;
        dataLength += 4;
        if (useEncryption != 0) {
            int paddedLen = (dataLength + 8) & 0xfffffff8;
            int position = dataLength;
            if (position < paddedLen) {
                do {
                    buffer[position] = (char)rand();
                    position++;
                } while (position < paddedLen);
            }
            buffer[paddedLen - 1] = (paddedLen - dataLength) | (buffer[paddedLen - 1] & 0xf0);   // how many were added, 1 to 8
            rdp_encode(buffer, paddedLen / 8);
            dataLength = paddedLen;
        }
    }

    if ((unsigned int)sendto(socket, buffer, dataLength, 0, to, sizeof(sockaddr)) != dataLength) {
        return (WSAGetLastError() == WSAEWOULDBLOCK) ? 5 : 1;
    }
    return 0;
}
