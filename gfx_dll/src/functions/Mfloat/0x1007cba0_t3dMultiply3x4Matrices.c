/* 0x1007cba0 t3dMultiply3x4Matrices: to = a * b, each four rows of three, the last row an offset: a point goes first through a, then
   through b (as t3dMultiplyXYZBy4x3Matrix 0x1007cdf0 does it). to can be b, whose numbers are read before they are written over, but not
   a. Gives 0. Neither the DLL nor eqgame calls it. */
int t3dMultiply3x4Matrices(float a[4][3], float b[4][3], float to[4][3])
{
    float b00 = b[0][0], b01 = b[0][1], b02 = b[0][2];
    float b10 = b[1][0], b11 = b[1][1], b12 = b[1][2];
    float b20 = b[2][0], b21 = b[2][1], b22 = b[2][2];

    to[0][0] = (a[0][0] * b00) + (a[0][1] * b10) + (a[0][2] * b20);
    to[0][1] = (a[0][0] * b01) + (a[0][1] * b11) + (a[0][2] * b21);
    to[0][2] = (a[0][0] * b02) + (a[0][1] * b12) + (a[0][2] * b22);
    to[1][0] = (a[1][0] * b00) + (a[1][1] * b10) + (a[1][2] * b20);
    to[1][1] = (a[1][0] * b01) + (a[1][1] * b11) + (a[1][2] * b21);
    to[1][2] = (a[1][0] * b02) + (a[1][1] * b12) + (a[1][2] * b22);
    to[2][0] = (a[2][0] * b00) + (a[2][1] * b10) + (a[2][2] * b20);
    to[2][1] = (a[2][0] * b01) + (a[2][1] * b11) + (a[2][2] * b21);
    to[2][2] = (a[2][0] * b02) + (a[2][1] * b12) + (a[2][2] * b22);
    to[3][0] = (a[3][0] * b00) + (a[3][1] * b10) + (a[3][2] * b20) + b[3][0];
    to[3][1] = (a[3][0] * b01) + (a[3][1] * b11) + (a[3][2] * b21) + b[3][1];
    to[3][2] = (a[3][0] * b02) + (a[3][1] * b12) + (a[3][2] * b22) + b[3][2];
    return 0;
}
