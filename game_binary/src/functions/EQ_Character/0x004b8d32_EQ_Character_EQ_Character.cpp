#include <string.h>  // memset (the real C runtime header)
extern double g_0x0063da78[20];
extern int g_0x0063db1c; // best guess: __initdmg

// 0x004b8d32 EQ_Character_EQ_Character
#include "EQ_Character.h"
#pragma optimize("y", off)
// 0x004b8d32
EQ_Character::EQ_Character() {
    memset(this, 0, 0xEC4);  // 0x005c6810
    if(!g_0x0063db1c) {
        int i = 0;
        double* tbl = g_0x0063da78;
        do {
            *tbl = ((double)i + 1.0) * 0.1;   // 0x005e8630, 0x005e8638
            i++;
            tbl++;
        } while((int)tbl < (int)(g_0x0063da78 + 20));
        g_0x0063db1c = 1;
    }
    Unknown0CA3 |= (char)0xFF;
    Name[0] = 0;
    SpawnInfo = 0;
    Unknown0CB0 = 5.5f;
    *(int*)((char*)&Unknown0CA4) = 0xBF800000;
    *(int*)((char*)&Unknown0CA8) = 0x40400000;
    *(int*)((char*)&Unknown0CAC) = 0x40200000;
    VehicleName[0] = 0;
    StandingState = 0x64;

}
#pragma optimize("", on)
