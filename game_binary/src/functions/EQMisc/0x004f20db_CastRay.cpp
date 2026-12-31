#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
extern const float g_0x005e8cbc;   // 0x005e8cbc .rdata 42.0f (const: the binary holds it in .rdata; defined in EQMisc_data.cpp)
extern int g_0x0078bcc4; // best guess: null_00000000h_0078bcc4
extern int g_0x0078bcc8; // best guess: null_00000000h_0078bcc8
extern int g_0x0078bcec; // best guess: CanHailTargetThroughWall
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
// 0x004f20db CastRay -- x10: collector with a true if/ELSE inside do{}while(0).
// then-arm = the store: falls off the end of the arm -> laid INLINE after C with a jmp to the join.
// else-arm = bad: ends in `break` -> exiled to the loop exit, and its own `result = 0` (xor) then
// tail-merges with the sourceEntity==0 path's zero. Target: [C][store][bad][xor][epilogue].
extern "C" float g_0x0078bcd4, g_0x0078bcd8, g_0x0078bcdc;
extern "C" float g_0x0078bce0, g_0x0078bce4, g_0x0078bce8;
#include "EQGfx_Dx8.h"   // s3dRaySegmentHitsWorldSolid

#include "EQWorldData.h"
#include "EQPlayer.h"

int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ)   // 0x004f20db
{
    float tgt[3];
    float off[3];
    float src[3];
    int result;

    if (sourceEntity != 0) {
        // int moves on purpose (measured): as float copies (src[0] = sourceEntity->Y, ...) the code differs
        *(int*)&src[0] = *(int*)&sourceEntity->Y;   // int move on purpose (measured): the float form changes the code
        *(int*)&src[1] = *(int*)&sourceEntity->X;   // int move on purpose (measured): the float form changes the code
        src[2] = sourceEntity->Z;
        unsigned short race = sourceEntity->Race;

        if (race == RACE_HALFLING || race == RACE_GNOME || race == RACE_DWARF) {
            float pp = src[2];
            pp += 1.0f;   // 0x005e780c
            src[2] = pp;
        }

        if (targetY == g_0x0078bce0 && targetX == g_0x0078bce4 && targetZ == g_0x0078bce8 &&
            src[0] == g_0x0078bcd4 && src[1] == g_0x0078bcd8 && src[2] == g_0x0078bcdc) {
            result = g_0x0078bcec;
            goto end;
        }

        g_0x0078bcdc = src[2];
        g_0x0078bce0 = targetY;
        tgt[0] = targetY;
        g_0x0078bcd4 = src[0];
        g_0x0078bcd8 = src[1];
        off[0] = 0.0f;
        g_0x0078bce4 = targetX;
        g_0x0078bce8 = targetZ;
        *(int*)&tgt[1] = *(int*)&targetX;
        off[1] = 0.0f;
        *(int*)&tgt[2] = *(int*)&targetZ;
        off[2] = 0.0f;

        if (g_pEQWorldData->ExpansionZone(StartWorldDisplayZoneIndex) == 3) { // 0x007b9648; 0x00523ec1
            off[0] = g_0x005e8cbc;
            off[1] = g_0x005e8cbc;
            off[2] = g_0x005e8cbc;
        }

        do {
            if (g_0x0078bcc4 == 0) {
                if (g_0x0078bcc8 != 0) {
                    result = 1;
                    goto store;
                }
                if (s3dRaySegmentHitsWorldSolid(g_pDisplay->World, g_pDisplay->RenderContext,   // 0x007f985c
                                 src, tgt, off)) goto bad;
                result = 1;
                goto store;
            }
            result = 1;
            if (sourceEntity->Type != result) {
store:
                g_0x0078bcec = result;
            } else {
bad:
                g_0x0078bcec = 0;
                result = 0;
                break;
            }
        } while (0);
        goto end;
    }
    result = 0;
end:
    return result;
}
