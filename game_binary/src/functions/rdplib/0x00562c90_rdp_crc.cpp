#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00562c90 rdp_crc
// __cdecl uint(uint initial_value, const char* data, uint length)
// callee-saved: EBX, ESI, EDI ; table at 0x62698c ; compiled /Ot (speed)


#pragma optimize("t", on)
// 0x00562c90
unsigned int rdp_crc(unsigned int initial_value, const char* data, unsigned int length)
{
    unsigned int crc = ~initial_value;
    if (length >= 8) {
        unsigned int blocks = length >> 3;
        do {
            length -= 8;
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
        } while (--blocks != 0);
    }
    if (length != 0) {
        do {
            crc = rdp_crc_table[(crc & 0xff) ^ (unsigned char)*data++] ^ (crc >> 8);
        } while (--length != 0);
    }
    return ~crc;
}
