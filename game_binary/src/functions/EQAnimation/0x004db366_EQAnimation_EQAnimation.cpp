
// 0x004db366 EQAnimation_EQAnimation
// Mac (__ZN11EQAnimationC1Ev), PPC and MMOBUGS's list (EQClasses.cpp:4744, right before DoCamAi as here) name it:
// EQAnimation's constructor. Ours was the constructor of a local struct, initializeMemoryBlock_t (file initializeMemoryBlock,
// in functions/CDisplay). It zeroes the 0x1222-byte record; GetAlternateAnimVariation 0x004d9126 reads its byte +0x1220.
// thiscall, no stack args, returns this
// REP STOSD 0x488 dwords, then zero two bytes at +0x1220 and +0x1221
// ============================================================
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

struct EQAnimation {
    char data[0x1220];
    char field_1220;
    char field_1221;
    EQAnimation();   // 0x004db366 the ctor
};

// 0x004db366
EQAnimation::EQAnimation()
{
    memset(this, 0, 0x488 * 4);
    field_1220 = 0;
    field_1221 = 0;
}
