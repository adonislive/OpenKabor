
// 0x00555fb9 UTF8_hexString (PPC; our earlier name convertBytesToHexString): each byte as two upper-case hex digits; returns the length
int __cdecl UTF8_hexString(char* sourceBytes, char* hexOutputBuffer)   // 0x00555fb9
{
    int outputLength = 0;
    if (*sourceBytes != 0) {
        int base = 16;
        do {
            int upper = (unsigned char)*sourceBytes >> 4;
            int lower = (unsigned char)*sourceBytes % base;
            if (upper > 9)
                upper += '7';
            else
                upper += '0';
            if (lower > 9)
                lower += '7';
            else
                lower += '0';
            outputLength += 2;
            *hexOutputBuffer++ = (char)upper;
            *hexOutputBuffer++ = (char)lower;
            sourceBytes++;
        } while (*sourceBytes != 0);
    }
    *hexOutputBuffer = 0;
    return outputLength;
}
