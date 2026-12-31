/* 0x1007ca50 t3dDotProduct: the dot product of two vectors of three numbers. Neither the DLL nor eqgame calls it. */
float t3dDotProduct(float* a, float* b)
{
    return (a[0] * b[0]) + (a[1] * b[1]) + (a[2] * b[2]);
}
