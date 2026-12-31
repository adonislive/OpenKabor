/* 0x1007b590 t3dMultFix16Coefficients: to = a * b for 3 x 3 matrices of 16.16 numbers: a point goes first through a, then through b. to
   may be a, not b. Gives 1. Neither the DLL nor eqgame calls it. */
#include "Fix16.h"
#include "Fix16asm.h"

int t3dMultFix16Coefficients(int to[3][3], int a[3][3], int b[3][3])
{
    int x, y, z;

    x = a[0][0];
    y = a[0][1];
    z = a[0][2];
    to[0][0] = fix16Mult(x, b[0][0]) + fix16Mult(y, b[1][0]) + fix16Mult(z, b[2][0]);
    to[0][1] = fix16Mult(x, b[0][1]) + fix16Mult(y, b[1][1]) + fix16Mult(z, b[2][1]);
    to[0][2] = fix16Mult(x, b[0][2]) + fix16Mult(y, b[1][2]) + fix16Mult(z, b[2][2]);
    x = a[1][0];
    y = a[1][1];
    z = a[1][2];
    to[1][0] = fix16Mult(x, b[0][0]) + fix16Mult(y, b[1][0]) + fix16Mult(z, b[2][0]);
    to[1][1] = fix16Mult(x, b[0][1]) + fix16Mult(y, b[1][1]) + fix16Mult(z, b[2][1]);
    to[1][2] = fix16Mult(x, b[0][2]) + fix16Mult(y, b[1][2]) + fix16Mult(z, b[2][2]);
    x = a[2][0];
    y = a[2][1];
    z = a[2][2];
    to[2][0] = fix16Mult(x, b[0][0]) + fix16Mult(y, b[1][0]) + fix16Mult(z, b[2][0]);
    to[2][1] = fix16Mult(x, b[0][1]) + fix16Mult(y, b[1][1]) + fix16Mult(z, b[2][1]);
    to[2][2] = fix16Mult(x, b[0][2]) + fix16Mult(y, b[1][2]) + fix16Mult(z, b[2][2]);
    return 1;
}
