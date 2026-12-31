// Not CSpellBookWnd's chain: a source file of its own with no code left in our binary (its object 0x006306e8 comes after
// CSpellBookWnd's data and before Suite_EQ's 0x00630700; no source names the file), so it keeps the nearest named file's name.
#include <stdlib.h>  // atexit (the real C runtime header)
void CSpellBookWnd_AtexitDestructor2();   // the definer's declaration (?CSpellBookWnd_AtexitDestructor2@@YAXXZ, 0x004357d6)
// 0x004357ca
void CSpellBookWnd_RegisterAtexit2() { atexit(CSpellBookWnd_AtexitDestructor2); }  // 0x004357d6; 0x004357ca; 0x005c660c
