/* 0x1007c6c0 t3dCalculateCoefficientsFromHeadingPitchRoll: m = the 3 x 3 rotation of three angles (512 to the circle, only their whole
   part counts), from the table. Its rows are the turned x, y and z axes: x' = x * m[0][0] + y * m[1][0] + z * m[2][0], and y' and z' the
   same way with the second and third column. A point turns first by roll (y toward z), then by pitch (x toward z), then by heading (x
   toward y). Gives 1.
   Every product needs its parentheses, even alone on a line: without them the two registers are restored elsewhere. The original probably
   multiplied through a macro. */
#include "Mfloat.h"

int t3dCalculateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3])
{
    int h, p, r;
    float sh, ch, sp, cp, sr, cr, srsp, crsp;

    h = (int)heading & 511;
    p = (int)pitch & 511;
    r = (int)roll & 511;
    sh = t3dg_pMathVars->sine[h];
    ch = t3dg_pMathVars->cosine[h];
    sp = t3dg_pMathVars->sine[p];
    sp = -sp;
    cp = t3dg_pMathVars->cosine[p];
    sr = t3dg_pMathVars->sine[r];
    cr = t3dg_pMathVars->cosine[r];
    srsp = sr * sp;
    crsp = cr * sp;
    m[0][0] = (cp * ch);
    m[0][1] = (cp * sh);
    m[0][2] = -sp;
    m[1][0] = (srsp * ch) - (cr * sh);
    m[1][1] = (cr * ch) + (srsp * sh);
    m[1][2] = (sr * cp);
    m[2][0] = (crsp * ch) + (sr * sh);
    m[2][1] = (crsp * sh) - (sr * ch);
    m[2][2] = (cr * cp);
    return 1;
}
