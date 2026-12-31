#include <stdlib.h>  // atexit (the real C runtime header)
void CBazaarWnd_AtexitDestructor2();   // the definer's declaration (?CBazaarWnd_AtexitDestructor2@@YAXXZ, 0x0040835b)
// 0x0040834f
void CBazaarWnd_RegisterAtexit2() { atexit(CBazaarWnd_AtexitDestructor2); }  // 0x0040835b; 0x0040834f; 0x005c660c
