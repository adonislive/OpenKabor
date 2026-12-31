/* 0x10024e80 t3dDestroyPlane: frees a plane. Gives 0. t3dDestroySphere, t3dDestroySphylinder, t3dDestroyXYZSphere and
   t3dDestroyXYZSphylinder have the same code; the linker kept one copy. */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */

int __cdecl t3dDestroyPlane(void* plane)   /* 0x10024e80 */
{
    if (plane)
        t3dFreeMemory(plane);
    return 0;
}
