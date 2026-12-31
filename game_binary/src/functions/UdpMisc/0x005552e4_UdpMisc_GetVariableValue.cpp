#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x005552e4 UdpMisc::GetVariableValue (Mac, PPC, 2003; our earlier name decodePacketLength)
// __cdecl, 2 params (packetData, outLength), returns bytes consumed

// 0x005552e4
unsigned int UdpLibrary::UdpMisc::GetVariableValue(const void* buffer, unsigned int* outLen)
{
    const unsigned char* data = (const unsigned char*)buffer;
    unsigned char b = *data;
    if (b == 0xFF) {
        b = data[1];
        if (b == 0xFF && data[2] == b) {
            int val = (data[3] << 8) | data[4];
            val = (val << 8) | data[5];
            val = (val << 8) | data[6];
            *outLen = val;
            return 7;
        }
        *outLen = (b << 8) | data[2];
        return 3;
    }
    *outLen = b;
    return 1;
}
