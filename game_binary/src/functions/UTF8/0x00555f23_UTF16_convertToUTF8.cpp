
// 0x00555f23 UTF16_convertToUTF8 (Mac, PPC)
// cdecl, 3 params (unsigned short* src, char* dst, int maxLen)
// C linkage; TextFileReader::ReadLine 0x005562b7 declares it with these types.
// Calls UTF16_convertCharToUTF8 (0x00555ea9) cdecl, 3 args (ADD ESP,0xc)
// Returns 0

extern "C" int __cdecl UTF16_convertCharToUTF8(unsigned short c, char* dst, int maxLen);  // 0x00555ea9

extern "C"
int __cdecl UTF16_convertToUTF8(unsigned short* src, char* dest, int maxBytes)   // 0x00555f23
{
    while (*src != 0 && maxBytes != 0) {
        int result = UTF16_convertCharToUTF8(*src, dest, maxBytes);   // 0x00555ea9
        if (result == 0)
            break;
        dest += result;
        src++;
        maxBytes -= result;
    }
    *dest = 0;
    return 0;
}
