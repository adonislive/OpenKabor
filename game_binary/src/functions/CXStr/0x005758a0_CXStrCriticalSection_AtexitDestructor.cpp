#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct CritSect { void destroyCriticalSection(); };   // 0x005758b0; definer's declaration (?destroyCriticalSection@CritSect@@QAEXXZ)
extern "C" CritSect g_CXStrCriticalSection[];   // 0x00809c58
// 0x005758a0 CXStrCriticalSection_AtexitDestructor
void CXStrCriticalSection_AtexitDestructor() { (g_CXStrCriticalSection)->destroyCriticalSection(); }   // 0x005758a0; 0x005758b0; 0x00809c58
