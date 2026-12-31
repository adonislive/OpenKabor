#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
#include "CDisplay.h"
#pragma optimize("y", off)



struct EQActorTagSrc { char pad0[8]; char* tag; };

struct EQActor {
    char pad0[0x60];
    int m60;
    EQActorTagSrc* m64;
};

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dGetRegionNumberFromWorldAndXYZ, t3dGetActorLocation, s3dGetWorldVisibleActorList, ...



// 0x004aa727
char CDisplay::GetNearestActorTag(char* out, void* filter, EQPlayer* ep)
{
    float bestDist = 0.0f;
    EQActor* best = 0;
    float ls[7];
    if (is_3dON() && ep != 0 && ep->ActorInfo != 0) {
        if ((int)ep->ActorInfo->ActorInstance == 0) {
            ls[0] = ep->Y;
            ls[1] = ep->X;
            ls[2] = ep->Z;
            ls[3] = ep->Heading;
            ls[4] = ep->ViewActorPitch;
            int r = t3dGetRegionNumberFromWorldAndXYZ(World, ls);   // 0x007f9a30
            *(int*)&ls[6] = r;
            if (r == -1) {
                *out = 0;
                return 0;
            }
        } else {
            t3dGetActorLocation((int)ep->ActorInfo->ActorInstance, ls);   // 0x007f99c8
        }
        float f = g_ZoneInfo.fogBaseEnd[0] - 100.0f;   // 0x00798918; 0x005e853c
        if (f < 50.0f) f = 50.0f;   // 0x005e76d8
        unsigned int count = s3dGetWorldVisibleActorList(World, 0, ls, f, 0, &VisibleReferenceList);   // 0x007f9850
        EQActor** it = (EQActor**)VisibleReferenceList.List;
        if (count <= 0) return 0;
        unsigned int n = count;
        do {
            EQActor* element = *it;
            if (element != 0 && element->m60 == (int)filter) {
                if (ep->Race != 0x8e || t3dGetScaledActorBoundingRadius((int)element) <= 20.0f) {   // 0x007f9a34; 0x005e3840; a race id without a client text (GetRaceDesc names none): stays a number
                    float ls2[7];
                    t3dGetActorLocation((int)element, ls2);   // 0x007f99c8
                    float dist = SimpleDistance(ls[0], ls[1], ls[2], ls2[0], ls2[1], ls2[2], 0.0f);
                    if (best == 0 || dist < bestDist) {
                        bestDist = dist;
                        best = element;
                    }
                }
            }
            it++;
        } while (--n);
        if (best != 0) {
            strcpy(out, best->m64->tag);  // 0x005c63c0
            return 1;
        }
        return 0;
    }
    *out = 0;
    return 0;
}

#pragma optimize("y", off)
