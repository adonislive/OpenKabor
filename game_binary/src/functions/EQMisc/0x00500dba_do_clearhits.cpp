
// 0x00500dba /clearhits
// A 5-byte jump to InitHitsModeArrays 0x00500dbf, the next function (PPC's do_clearhits calls InitHitsModeArrays too).

void __cdecl InitHitsModeArrays();   // definer's C++ declaration; 0x00500dbf

class EQPlayer;   // Mac / PPC parameter type of do_clearhits
// 0x00500dba
void do_clearhits(EQPlayer*, char*)
{
    InitHitsModeArrays();   // 0x00500dbf; tail-call -> JMP under /O1
}
