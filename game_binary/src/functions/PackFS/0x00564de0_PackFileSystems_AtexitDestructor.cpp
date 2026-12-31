#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
struct RBTree { void DestroyTree(); };   // 0x00564df0; definer's declaration (?DestroyTree@RBTree@@QAEXXZ)
class ThunkTarget_0x00564df0 { public: void DestroyTree(); };   // 0x00564df0
extern "C" ThunkTarget_0x00564df0 g_PackFileSystems[];   // 0x00809948

void PackFileSystems_AtexitDestructor() { ((RBTree*)((g_PackFileSystems)))->DestroyTree(); }   // 0x00564df0; 0x00564de0; 0x00809948
