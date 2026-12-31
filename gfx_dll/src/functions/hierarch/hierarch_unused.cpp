// COMPILE_FLAGS: /O2
/* A function no code calls. The DLL has the constant 0.25 (0x100c7468) between those of _t3dPaintHSprite 0x10044510 and
   0x10044800, though only CParticleSystem::ProcessFrame 0x10055ef0 uses it: so a function here did too.
   The linker drops it, so the DLL has no code of it; what it did beyond this, and its name, are not known. */

float __cdecl unused_0x100c7468(float x)
{
    return x * 0.25f;
}
