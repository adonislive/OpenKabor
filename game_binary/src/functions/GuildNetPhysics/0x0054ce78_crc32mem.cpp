extern unsigned int g_0x0061a9ec[]; // CRC32 table

// 0x0054ce78 crc32mem


unsigned int __cdecl crc32mem(char* buffer, long length)   // 0x0054ce78
{
    int i;
    unsigned int crc;

    i = 0;
    crc = 0xFFFFFFFF;
    if (i < length) {
        do {
            int value = (signed char)buffer[i];
            value ^= crc;
            i++;
            value &= 0xFF;
            crc >>= 8;
            crc ^= g_0x0061a9ec[value];
        } while (i < length);
    }
    return crc;
}
