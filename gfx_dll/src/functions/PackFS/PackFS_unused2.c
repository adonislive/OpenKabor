/* COMPILE_FLAGS: /O2 */
/* A function no code calls. The DLL has the C library's start code for a DLL (0x100bb07a) between the code brought by t3dReallocateMemory
   0x10081280 (0x100bad4b) and by _PackFileData::readBlock 0x100824f0 (0x100bb223), though the linker brings it last by itself: so a function
   here named it already. The linker drops it, so the DLL has no code of it; what it did, and its name, are not known. */
int __stdcall _DllMainCRTStartup(void* module, unsigned long reason, void* reserved);

void __cdecl unused_0x100bb07a(void)
{
    _DllMainCRTStartup(0, 0, 0);
}
