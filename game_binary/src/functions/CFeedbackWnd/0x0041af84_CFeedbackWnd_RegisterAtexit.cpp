#include <stdlib.h>  // atexit (the real C runtime header)
void CFeedbackWnd_AtexitDestructor();   // the definer's declaration (?CFeedbackWnd_AtexitDestructor@@YAXXZ, 0x0041af90)
// 0x0041af84
void CFeedbackWnd_RegisterAtexit() { atexit(CFeedbackWnd_AtexitDestructor); }  // 0x0041af90; 0x0041af84; 0x005c660c
