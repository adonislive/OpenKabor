/* 0x1007cd90 t3dPostMultiplyXYZBy3x3Matrix: to = m * v. For a rotation it is the way back of t3dMultiplyXYZBy3x3Matrix 0x1007cd30. to
   must not be v. Gives 0. Neither the DLL nor eqgame calls it. */
int t3dPostMultiplyXYZBy3x3Matrix(float* v, float m[3][3], float* to)
{
    to[0] = (v[0] * m[0][0]) + (v[1] * m[0][1]) + (v[2] * m[0][2]);
    to[1] = (v[0] * m[1][0]) + (v[1] * m[1][1]) + (v[2] * m[1][2]);
    to[2] = (v[0] * m[2][0]) + (v[1] * m[2][1]) + (v[2] * m[2][2]);
    return 0;
}
