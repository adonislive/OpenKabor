
// 0x004d0c5d EQ_PC_SetArmorType
// MMOBUGS's list (EQClasses.cpp:4516), Mac (__ZN5EQ_PC12SetArmorTypeEii) and PPC (SetArmorType__5EQ_PCFii) name it as our code
// does; the label had no class.
#include "EQ_PC.h"
// 0x004d0c5d
void EQ_PC::SetArmorType(int s, int m) {
    if(s<0||s>0x15) return; ArmorType[s]=m; if(s>=9) return; ((char*)Unknown00AF)[s]&=0; }
