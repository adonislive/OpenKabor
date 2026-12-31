/* Mfloat.h -- the float math functions' shared parts. "Mfloat" is a hint from the Mac client's file list
   (SRC/support/Mfloat.c); nothing in this DLL names the file. Angles are 512 to the circle. */
#ifndef MFLOAT_H
#define MFLOAT_H

typedef struct ArcTanTreeNode {         /* for one angle, 0..127; a search tree by tangent */
    int tangentFix16;                   /* 0x00 16.16 */
    int cotangentFix16;                 /* 0x04 16.16 */
    float tangent;                      /* 0x08 (1e30 for a cosine of 0, which none of these angles has) */
    float cotangent;                    /* 0x0C 1e30 for angle 0 */
    struct ArcTanTreeNode* smaller;     /* 0x10 smaller tangents; itself when there are none */
    struct ArcTanTreeNode* larger;      /* 0x14 larger tangents; itself when there are none */
} ArcTanTreeNode;

typedef struct InverseEntry {           /* for one whole number n; -1, -1 for 0 and 1; nothing reads this table */
    unsigned int inverse;               /* 0x00 2 ^ 32 / n */
    unsigned int inverseSquare;         /* 0x04 2 ^ 33 / (n * n) */
} InverseEntry;

typedef struct PowerOfTwo {             /* for one power of two */
    int power;                          /* 0x00 1, 2, 4, 8 ... */
    int field_04;                       /* 0x04 0 for 1, then one less than twice the exponent: 1, 3, 5 ...; nothing reads this table,
                                           here or in the Mac and PPC clients. The PPC's _t3dInitStepTable fills it the same way */
    float inverse;                      /* 0x08 1 / power */
} PowerOfTwo;

typedef struct MathVars {               /* filled by _t3dInitMathGlobals 0x1007bc50. This name is ours, after the pointer t3dg_pMathVars;
                                           sqrtTable, invSqrtTable, arcTanTree and inverseTable after the PPC client's functions that
                                           fill them (_t3dInitSqrtTable, _t3dInitInvSqrtTable, _t3dInitArcTanTree,
                                           _t3dInitInverseTable); the other names are ours */
    int cosineFix16[512];               /* 0x0000 16.16 */
    int sineFix16[512];                 /* 0x0800 16.16 */
    float cosine[512];                  /* 0x1000 */
    float sine[512];                    /* 0x1800 */
    unsigned short sqrtTable[0x1000];   /* 0x2000 (square root of n) * 1024 */
    unsigned short sqrtTwiceTable[0x1000];  /* 0x4000 (square root of 2 * n) * 512 */
    unsigned char invSqrtTable[128];    /* 0x6000 first guess for 1 / square root, by the lowest bit of the exponent and the top six of the
                                           mantissa */
    ArcTanTreeNode arcTanTree[128];     /* 0x6080 */
    InverseEntry inverseTable[1024];    /* 0x6C80 */
    PowerOfTwo powersOfTwo[11];         /* 0x8C80 */
} MathVars;                             /* 0x8d04 bytes */

#ifdef __cplusplus
extern "C"
#endif
extern MathVars* t3dg_pMathVars;           /* 0x1064682c: name as in the Mac symbols; the Mac client allocates the same 0x8d04 bytes for it */

/* y = 1 / square root of the variable x: the table's first guess (its exponent is (3 * 127 - 1 - the number's) / 2),
   then two rounds of Newton's method. A macro: the bytes ask for x itself, not a copy. */
#define INV_SQRT(x, y) \
    { \
        unsigned int guess = (((3 * 127 - 1) - ((*(unsigned int*)&x >> 23) & 0xff)) >> 1 << 23) \
                           | (t3dg_pMathVars->invSqrtTable[(*(unsigned int*)&x >> 17) & 0x7f] << 15); \
        y = *(float*)&guess; \
        y = (3.0f - y * y * x) * y * 0.5f; \
        y = (3.0f - y * y * x) * y * 0.5f; \
    }
/* the sine of an angle (512 to the circle), between two table entries. Each branch has the whole sum: with one sum
   after the choice, t3dCalculateAccurateCoefficientsFromHeadingPitchRoll comes out differently. */
static __inline float interpolatedSine(float angle)
{
    int i = (int)angle;
    float part, a;

    if (i < 0)
        i--;
    part = angle - i;
    i &= 511;
    a = t3dg_pMathVars->sine[i];
    if (i < 511)
        return a + (t3dg_pMathVars->sine[i + 1] - a) * part;
    return a + (t3dg_pMathVars->sine[0] - a) * part;
}

/* the cosine of an angle, the same way */
static __inline float interpolatedCosine(float angle)
{
    int i;
    float part, a;

    if (angle < 0.0f)
        angle = -angle;
    i = (int)angle;
    part = angle - i;
    i &= 511;
    a = t3dg_pMathVars->cosine[i];
    if (i < 511)
        return a + (t3dg_pMathVars->cosine[i + 1] - a) * part;
    return a + (t3dg_pMathVars->cosine[0] - a) * part;
}
#endif
