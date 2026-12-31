/* 0x1007ca70 t3dCrossProduct: to = a x b, the cross product. to must not be a or b, which are still read while it is written. Gives 0.
   Neither the DLL nor eqgame calls it.
   The parentheses around the products are needed: without them two factors load in the other order. */
int t3dCrossProduct(float* a, float* b, float* to)
{
    to[0] = (a[1] * b[2]) - (a[2] * b[1]);
    to[1] = (a[2] * b[0]) - (a[0] * b[2]);
    to[2] = (a[0] * b[1]) - (a[1] * b[0]);
    return 0;
}
