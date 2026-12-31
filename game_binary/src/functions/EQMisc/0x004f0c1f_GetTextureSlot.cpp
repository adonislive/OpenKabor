// 0x004f0c1f GetTextureSlot
// Unified switch; group duplicate-return cases, push return-1 group last (anchor high)

extern "C" char __cdecl GetTextureSlot(short itemSlotId)   // 0x004f0c1f
{
    switch (itemSlotId) {
        case 2: return 0;
        case 7: return 2;
        case 9:
        case 10: return 3;
        case 12: return 4;
        case 13: return 7;
        case 14: return 8;
        case 18:
        case 20: return 5;
        case 19: return 6;
        case 6:
        case 8:
        case 17: return 1;
        default: return 0;
    }
}
