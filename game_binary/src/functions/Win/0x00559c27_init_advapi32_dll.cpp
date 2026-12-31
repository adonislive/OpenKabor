// 0x00559c27 init_advapi32_dll
// __cdecl, EBP frame, 8B local (BYTE acl[8])
// the function pointer it looks up is cached in a local, for CSE and three callee-saved registers

typedef int (__stdcall *PROC_t)();
typedef PROC_t (__stdcall *PGETPROC)(void*, const char*);

extern "C" __declspec(dllimport) void*  __stdcall LoadLibraryA(const char*);   // 0x005e3120 LoadLibraryA
extern "C" __declspec(dllimport) PROC_t __stdcall GetProcAddress(void*, const char*);   // 0x005e3124 GetProcAddress
extern "C" __declspec(dllimport) void*  __stdcall GetCurrentProcess(void);   // 0x005e321c GetCurrentProcess


typedef int  (__stdcall *PINITACL)(void*, unsigned long, unsigned long);
typedef long (__stdcall *PSETSI)(void*, int, unsigned long, void*, void*, void*, void*);

extern "C" void __cdecl init_advapi32_dll()   // 0x00559c27
{
    unsigned char acl[8];
    void *hMod = LoadLibraryA("advapi32.dll"); // 0x005e3120; 0x0062626c
    if (hMod) {
        PGETPROC pGP = GetProcAddress; // 0x005e3124
        PROC_t pInit = pGP(hMod, "InitializeAcl");   // 0x0062625c
        PROC_t pSet  = pGP(hMod, "SetSecurityInfo");   // 0x0062624c
        if (pInit && pSet) {
            ((PINITACL)pInit)(acl, 8, 2);   // cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            ((PSETSI)pSet)(GetCurrentProcess(), 6, 4, 0, 0, acl, 0); // 0x005e321c; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        }
    }
}
