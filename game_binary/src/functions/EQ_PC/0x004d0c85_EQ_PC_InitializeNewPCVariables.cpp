// 0x004d0c85 EQ_PC_InitializeNewPCVariables
// MMOBUGS's list (EQClasses.cpp:4519) and PPC (InitializeNewPCVariables__5EQ_PCFi, the same signature) name it; ours was
// InitializePlayerCharacterData. It sets a new character's colours and defaults. (The label's old note: t-J, struct member
// access with named fields.)
#pragma pack(push, 1)
#include "EQ_PC.h"
#pragma pack(pop)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
// 0x004d0c85
void EQ_PC::InitializeNewPCVariables(int flag) {
    if(!flag) {
        if(!Unknown20B0) return;
        if(!Unknown20AC) return;
    }
    int i;
    HairColor = 0xFF;
    BeardColor = 0xFF;
    EyeColor1 = 0xFF;
    EyeColor2 = 0xFF;
    HairStyle = 0xFF;
    BeardStyle = 0xFF;
    AlternateAdvancementExperience = 0;
    Unknown152C = 0;
    AlternateAdvancementShareOfExpPercent = 0;
    i = 0;
    do { ArmorType[i] = 0; Unknown1590[i] = 0; i++; } while (i < 22);
    { int i = 120; volatile unsigned short* p = AlternateAdvancementAbility;   // a qualified pointer on purpose (measured): a plain unsigned short* (the array's own type) changes the code
    do { *p = 0; p++; i--; } while(i); }
    { for (int j = 0; j < 0x19D * 4; j++) pad1A40[j] = 0; }   // one byte loop over pad1A40 and the two ints after it (Unknown20AC, Unknown20B0: 0x674 bytes) on purpose (measured): memset(pad1A40) + the two named stores changes the code
    { int* z = Unknown16D8;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    z[6]=0; z[7]=0; z[8]=0; z[9]=0; z[10]=0; z[11]=0; }
    AirSupply = 0; AlternateAdvancementUnspent = 0;
    Unknown170C = 0;
    Unknown1A34 = 0; Unknown1A38 = 0; Unknown1A3C = 0;
}
