
// 0x0054d380 countSetBits
// Counts set bits in a 64-bit value using __aullshr
extern "C" char __cdecl countSetBits(unsigned __int64 val) {   // 0x0054d380
    char count = 0;
    while (val) {
        count += (char)(val & 1);
        val >>= 1;
    }
    return count;
}
