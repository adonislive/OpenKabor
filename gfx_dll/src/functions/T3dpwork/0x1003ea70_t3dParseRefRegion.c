/* 0x1003ea70 _t3dParseRefRegion: notes in the parser which region is being read and its number; region NULL when it is done. Nothing in this
   DLL reads the two. */
#include "T3dparse.h"

void __cdecl _t3dParseRefRegion(T3D_PARSECONTEXT* parser, struct T3D_REGION* region, int number)   /* 0x1003ea70 */
{
    parser->refRegion = region;
    parser->refRegionNumber = number;
}
