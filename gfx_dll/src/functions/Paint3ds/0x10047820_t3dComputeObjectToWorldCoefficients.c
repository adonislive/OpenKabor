/* 0x10047820 _t3dComputeObjectToWorldCoefficients: works out an actor's three matrices when it has moved, turned or changed its size
   (flag 0x20000000, which it clears): axes from its three angles, objectToWorld (axes times scale), and worldToObject, the inverse of
   that. The angles are 512 to the circle, and only their whole part counts. Gives 1. The products are written as in
   t3dCalculateCoefficientsFromHeadingPitchRoll 0x1007c6c0. The name is as in the Mac symbols. */
#include "Zoneapi.h"
#include "Mfloat.h"

int _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location)
{
    int h, p, r;
    float sh, ch, sp, cp, sr, cr, srsp, crsp;
    float inverse;
    float (*turned)[3];

    if (!(actor->flags & 0x20000000))
        return 1;
    actor->flags &= ~0x20000000;
    actor->field_E8[0] = 1e30f;                 /* never read (Zoneapi.h) */
    h = (int)location->heading & 511;
    p = (int)location->pitch & 511;
    r = (int)location->roll & 511;
    sh = t3dg_pMathVars->sine[h];
    ch = t3dg_pMathVars->cosine[h];
    sp = t3dg_pMathVars->sine[p];
    sp = -sp;
    cp = t3dg_pMathVars->cosine[p];
    sr = t3dg_pMathVars->sine[r];
    cr = t3dg_pMathVars->cosine[r];
    srsp = (sr * sp);
    crsp = (cr * sp);
    actor->axes[0][0] = (cp * ch);
    actor->axes[0][1] = (cp * sh);
    actor->axes[0][2] = -sp;
    actor->axes[1][0] = (srsp * ch) - (cr * sh);
    actor->axes[1][1] = (cr * ch) + (srsp * sh);
    actor->axes[1][2] = (sr * cp);
    actor->axes[2][0] = (crsp * ch) + (sr * sh);
    actor->axes[2][1] = (crsp * sh) - (sr * ch);
    actor->axes[2][2] = (cr * cp);
    inverse = 1.0f / scale;
    turned = actor->worldToObject;
    turned[0][0] = (inverse * actor->axes[0][0]);
    turned[1][0] = (inverse * actor->axes[0][1]);
    turned[2][0] = (inverse * actor->axes[0][2]);
    turned[0][1] = (inverse * actor->axes[1][0]);
    turned[1][1] = (inverse * actor->axes[1][1]);
    turned[2][1] = (inverse * actor->axes[1][2]);
    turned[0][2] = (inverse * actor->axes[2][0]);
    turned[1][2] = (inverse * actor->axes[2][1]);
    turned[2][2] = (inverse * actor->axes[2][2]);
    actor->objectToWorld[0][0] = (scale * actor->axes[0][0]);
    actor->objectToWorld[0][1] = (scale * actor->axes[0][1]);
    actor->objectToWorld[0][2] = (scale * actor->axes[0][2]);
    actor->objectToWorld[1][0] = (scale * actor->axes[1][0]);
    actor->objectToWorld[1][1] = (scale * actor->axes[1][1]);
    actor->objectToWorld[1][2] = (scale * actor->axes[1][2]);
    actor->objectToWorld[2][0] = (scale * actor->axes[2][0]);
    actor->objectToWorld[2][1] = (scale * actor->axes[2][1]);
    actor->objectToWorld[2][2] = (scale * actor->axes[2][2]);
    return 1;
}
