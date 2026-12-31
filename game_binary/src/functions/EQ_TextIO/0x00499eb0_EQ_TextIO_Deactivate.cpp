#include "EQMisc.h"

// 0x00499eb0 EQ_TextIO_Deactivate
// Mac (__ZN9EQ_TextIO10DeactivateEv) and PPC (Deactivate__9EQ_TextIOFv) name it as our code does (vtable slot 2); the file
// and label had our old name, ResetTextIO. EQ_CharCreateS::Deactivate is the same code at this address (the fold below).
#include "EQ_Overlay.h"
#include "EQ_TextIO.h"
void EQ_TextIO::Deactivate()   // 0x00499eb0
{
    Active = 0;
    DelButtons(); // 0x0046a4a6
    Buttons = 0;
}

#include "EQ_CharCreateS.h"
void EQ_CharCreateS::Deactivate()   // EQ_CharCreateS vtable 0x005e76c4 slot 2 = 0x00499eb0: the same code (+0x10 = 0, DelButtons, +0x70 = 0), folded (compiler_generated.txt fold line)
{
    Active = 0;
    DelButtons(); // 0x0046a4a6
    Buttons = 0;
}
