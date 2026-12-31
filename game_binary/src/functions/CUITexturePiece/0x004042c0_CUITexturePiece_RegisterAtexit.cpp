#include <stdlib.h>  // atexit (the real C runtime header)
void CUITexturePiece_AtexitDestructor();   // the definer's declaration (?CUITexturePiece_AtexitDestructor@@YAXXZ, 0x004042cc)
// 0x004042c0
void CUITexturePiece_RegisterAtexit() { atexit(CUITexturePiece_AtexitDestructor); }  // 0x004042cc; 0x004042c0; 0x005c660c
