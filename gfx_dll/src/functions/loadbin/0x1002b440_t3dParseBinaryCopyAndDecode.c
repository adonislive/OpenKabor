/* 0x1002b440 _t3dParseBinaryCopyAndDecode: copies size bytes and takes the world file's 8-byte key off them. */
extern unsigned char szStringMask[];                /* the key */   /* 0x100db470 */

void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size)   /* 0x1002b440 */
{
    const unsigned int* in = (const unsigned int*)from;
    unsigned int* out = (unsigned int*)to;
    const unsigned int* end = in + size / 4;
    const unsigned int* key = (const unsigned int*)szStringMask;
    const unsigned char* inByte;
    const unsigned char* endByte;
    const unsigned char* keyByte;
    unsigned char* outByte;

    while (in < end) {
        *out++ = *key ^ *in++;
        if (key < (const unsigned int*)szStringMask + 1)
            key++;
        else
            key = (const unsigned int*)szStringMask;
    }
    inByte = (const unsigned char*)in;
    outByte = (unsigned char*)out;
    keyByte = (const unsigned char*)key;
    endByte = (const unsigned char*)from + size;
    while (inByte < endByte) {
        *outByte++ = *keyByte ^ *inByte++;
        if (keyByte < szStringMask + 7)
            keyByte++;
        else
            keyByte = szStringMask;
    }
}
