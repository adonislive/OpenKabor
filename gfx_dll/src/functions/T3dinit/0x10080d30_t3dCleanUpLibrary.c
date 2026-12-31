/* 0x10080d30 t3dCleanUpLibrary: frees the tables of the math functions, which t3dInitializeLibrary 0x10080650 made. Always gives 0. */
void _t3dFreeMathGlobals(void);   /* 0x1007bde0 */

int t3dCleanUpLibrary(void)
{
    _t3dFreeMathGlobals();
    return 0;
}
