/* 0x1007cdf0 t3dMultiplyXYZBy4x3Matrix: to = v * m, and then m's last row, the offset, added. to must not be v. Gives 0. Neither the DLL
   nor eqgame calls it. */
int t3dMultiplyXYZBy4x3Matrix(float* v, float m[4][3], float* to)
{
    to[0] = (v[0] * m[0][0]) + (v[1] * m[1][0]) + (v[2] * m[2][0]) + m[3][0];
    to[1] = (v[0] * m[0][1]) + (v[1] * m[1][1]) + (v[2] * m[2][1]) + m[3][1];
    to[2] = (v[0] * m[0][2]) + (v[1] * m[1][2]) + (v[2] * m[2][2]) + m[3][2];
    return 0;
}
