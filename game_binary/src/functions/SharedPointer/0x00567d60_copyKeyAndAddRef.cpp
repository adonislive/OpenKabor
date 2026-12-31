#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00567d60 copyKeyAndAddRef
// cdecl(dest, src): if (dest) { copy first dword, copy second + incref }
extern "C" void __cdecl copyKeyAndAddRef(int* dest, int* src)   // 0x00567d60
{
    if (dest != 0) {
        dest[0] = src[0];
        int val = src[1];
        dest[1] = val;
        if (val != 0) {
            (*(int*)(val + 4))++;
        }
    }
}
