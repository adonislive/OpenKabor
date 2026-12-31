#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00567d80 copyKeyValue
// cdecl(dest, src): if (dest) copy 4 dwords from src to dest
extern "C" void __cdecl copyKeyValue(int* dest, int* src)   // 0x00567d80
{
    if (dest != 0) {
        dest[0] = src[0];
        dest[1] = src[1];
        dest[2] = src[2];
        dest[3] = src[3];
    }
}
