extern unsigned int g_0x00628fc4[256];

#pragma optimize("t", on)
unsigned int __stdcall calculateCRC32(unsigned int crcValue, unsigned char* byteData, unsigned int byteLength)   // 0x00568640
{
    if (byteLength > 0) {
        do {
            unsigned int index = (crcValue >> 24) ^ *byteData;
            byteData++;
            crcValue = (crcValue << 8) ^ g_0x00628fc4[index];
            byteLength--;
        } while (byteLength);
    }
    return crcValue;
}
