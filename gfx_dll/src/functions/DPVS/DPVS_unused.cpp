// COMPILE_FLAGS: /O2
/* A function no code calls. The DLL has the constructor and destructor of DPVS::Commander (0x100ce91c, 0x100ce938) in front of all of
   dpvs.dll's other names, also those of MyCommander::command 0x1007db00: so a function in front of it made a MyCommander already.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */
#include "T3ddev.h"
#include "DPVS.h"

void unused_0x100ce91c(MyCommander* commander)
{
    commander->MyCommander::MyCommander();
}
