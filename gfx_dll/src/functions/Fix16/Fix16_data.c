/* COMPILE_FLAGS: /O2 */
/* The fixed-point math's data: the tables' pointer, the warnings, and constants of the kind that turn a float into a whole number by adding
   them, which no code of the DLL uses. The section name gives each zero-filled one its address; data_names.csv has the others. The names
   are ours, but for t3dg_pMathVars; those that are addresses have no use in the DLL. */
#include "Fix16asm.h"
#include "Mfloat.h"

char szNegativeDivideOverflow[] = "F16SafeDiv: Negative divide overflow";           /* 0x100f9148 */
char szDenominatorOverflow[] = "F16SafeDiv: Denominator overflow on negation";      /* 0x100f9170 */
char szNumeratorOverflow[] = "F16SafeDiv: Numerator overflow on negation";          /* 0x100f91a0 */
char szPositiveDivideOverflow[] = "F16SafeDiv: Positive divide overflow";           /* 0x100f91cc */
char szDivideByZero[] = "F16SafeDivasm: Divide by zero";                            /* 0x100f91f4 */
double g_0x100f9218 = 1610612736.0;     /* 0x100f9218: 1.5 * 2^30 */
double g_0x100f9220 = 6442450944.0;     /* 0x100f9220: 1.5 * 2^32 */
float g_0x100f9228 = 768.0f;            /* 0x100f9228: 1.5 * 2^9 */
float g_0x100f922c = 1.0f;              /* 0x100f922c */
float g_0x100f9230 = 4.7683707e-07f;    /* 0x100f9230: just under 1 / 2^21 */
float g_0x100f9234 = 3.0517573e-05f;    /* 0x100f9234: just under 1 / 2^15 */
#pragma bss_seg(".datz$1064682c")
MathVars* t3dg_pMathVars;                /* 0x1064682c: filled by _t3dInitMathGlobals 0x1007bc50 */
#pragma bss_seg()
