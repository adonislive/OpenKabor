/* 0x10080df0 t3dGetCPUSpeed: gives the speed of the processor in MHz as t3dInitializeLibrary 0x10080650 measured it; 0 before that and for a
   Cyrix. */
extern int nSpeed;   /* 0x10a47ec8 */

int t3dGetCPUSpeed(void)
{
    return nSpeed;   /* 0x10a47ec8 */
}
