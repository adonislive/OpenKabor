#include "rdplib.h"

// 0x1003b660 rdp_crc (the Mac client's name) -- the CRC-32 of data. initial_value: 0, or the CRC of what comes before it
unsigned int __cdecl rdp_crc(unsigned int initial_value, const char* data, unsigned int length)
{
    unsigned int crc = ~initial_value;
    while (length >= 8) {
        length -= 8;
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
    }
    while (length != 0) {
        crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);   // 0x10059e84
        length--;
    }
    return ~crc;
}
