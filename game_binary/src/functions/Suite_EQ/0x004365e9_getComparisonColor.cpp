
// 0x004365e9 getComparisonColor
// Our code's name; no source names this address (Mac's Suite_EQ.o has no such function). One of the Suite_EQ module's
// free functions.

extern "C" int __cdecl getComparisonColor(int currentValue, int baseValue)   // 0x004365e9
{
    if (currentValue == baseValue)
        return (int)0xFFC0C0C0;
    if (currentValue > baseValue)
        return (int)0xFF00FF00;
    return (int)0xFFFF0000;
}
