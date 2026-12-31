#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CScreenPieceTemplate_AtexitDestructor();   // the definer's declaration (?CScreenPieceTemplate_AtexitDestructor@@YAXXZ, 0x00580dc0)
// 0x00580db0
void CScreenPieceTemplate_RegisterAtexit() { atexit(CScreenPieceTemplate_AtexitDestructor); }  // 0x00580dc0; 0x00580db0; 0x005c660c
