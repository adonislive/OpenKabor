#include "rdplib.h"

// 0x1003b7a0 rdp_cypher (the Mac client's name) -- encrypts or decrypts one block of 8 bytes in place, with the 8 words of a key (encode or decode):
// four rounds of DES, without the permutations before and after them
void __cdecl rdp_cypher(unsigned int* blockData, unsigned int* keyData)
{
    unsigned int L = blockData[0];
    unsigned int R = blockData[1];
    for (int i = 0; i < 2; i++) {   // two rounds each time
        unsigned int mixed = (R << 0x1c | R >> 4) ^ *keyData++;
        unsigned int acc =
              SP1[mixed >> 0x18 & 0x3f]   // 0x1005a284
            | SP3[mixed >> 0x10 & 0x3f]   // 0x1005a484
            | SP5[mixed >> 0x08 & 0x3f]   // 0x1005a684
            | SP7[mixed & 0x3f];   // 0x1005a884
        mixed = *keyData++ ^ R;
        L ^= (
              SP2[mixed >> 0x18 & 0x3f]   // 0x1005a384
            | SP4[mixed >> 0x10 & 0x3f]   // 0x1005a584
            | SP6[mixed >> 0x08 & 0x3f]   // 0x1005a784
            | SP8[mixed & 0x3f]   // 0x1005a984
            | acc);
        mixed = (L << 0x1c | L >> 4) ^ *keyData++;
        acc =
              SP1[mixed >> 0x18 & 0x3f]   // 0x1005a284
            | SP3[mixed >> 0x10 & 0x3f]   // 0x1005a484
            | SP5[mixed >> 0x08 & 0x3f]   // 0x1005a684
            | SP7[mixed & 0x3f];   // 0x1005a884
        mixed = *keyData++ ^ L;
        R ^= (
              SP2[mixed >> 0x18 & 0x3f]   // 0x1005a384
            | SP4[mixed >> 0x10 & 0x3f]   // 0x1005a584
            | SP6[mixed >> 0x08 & 0x3f]   // 0x1005a784
            | SP8[mixed & 0x3f]   // 0x1005a984
            | acc);
    }
    blockData[0] = R;
    blockData[1] = L;
}
