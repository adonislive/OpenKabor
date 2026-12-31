#include "EQ_CharCreateS.h"
int EQ_CharCreateS::IsEvilRace()   // 0x00440da3
{
    int r = (int)(unsigned short)RaceIndex;
    int ret = 0;
    r++;
    if(r == 10 || r == 9 || r == 6 || r == 0x80) ret = 1;
    return ret;
}
