#include <stdlib.h>  // atexit (the real C runtime header)
void CBazaarWnd_AtexitDestructor();   // the definer's declaration (?CBazaarWnd_AtexitDestructor@@YAXXZ, 0x004082ec)
// 0x004082e0
void CBazaarWnd_RegisterAtexit() { atexit(CBazaarWnd_AtexitDestructor); }  // 0x004082ec; 0x004082e0; 0x005c660c
