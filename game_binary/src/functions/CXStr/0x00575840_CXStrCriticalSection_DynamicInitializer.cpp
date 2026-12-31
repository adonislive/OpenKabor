#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CritSect { CritSect* initializeCriticalSectionWithCounter(); };   // 0x00575850; definer's declaration (?initializeCriticalSectionWithCounter@CritSect@@QAEPAU1@XZ)
// 0x00575840 CXStrCriticalSection_DynamicInitializer
struct Fwd_0x00575840 {
    void initializeCriticalSectionWithCounter();   // 0x00575850
};

extern "C" Fwd_0x00575840 g_CXStrCriticalSection;   // 0x00809c58

extern "C" void __cdecl CXStrCriticalSection_DynamicInitializer() {   // 0x00575840
    ((CritSect*)(&g_CXStrCriticalSection))->initializeCriticalSectionWithCounter();   // 0x00809c58; 0x00575850
}
