/* Fix16.h -- fixed-point math, 16.16: 0x10000 is 1. The name comes from the exported functions (t3dFix16Mult and the
   others); nothing in this DLL names the file. Angles are 512 to the circle. */
#ifndef FIX16_H
#define FIX16_H
#include "Mfloat.h"

#define FIX16_MAX 0x7fffffff
#define FIX16_MIN 0x80000001    /* also the answer for "no such number" */

int fixedPointSafeDivide(int a, int b);                     /* 0x1007b8d0; our name */
int _t3dInitCosineSineTables(void);                         /* 0x1007ba10 */
int _t3dInitArcTanTreeNode(ArcTanTreeNode* nodes, int first, int last); /* 0x1007bab0 */
int _t3dInitArcTanTree(void);                               /* 0x1007bb30 */
int _t3dInitInvSqrtTable(void);                             /* 0x1007be10 */
#endif
