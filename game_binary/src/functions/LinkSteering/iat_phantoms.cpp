// Link-steering item, NOT recovered source: an
// unreferenced selectany table, no code. Its relocations name 22 phantom imports' thunk symbols (none of them eqgame
// imports, none loaded by the control link), so each import member loads where its one-member piece sits in the library
// order and takes part in the linker's IAT sort; /OPT:REF then drops the table and the imports (0 bytes in the image).
extern "C" int __stdcall AbortSystemShutdownA(int);   // ADVAPI32.DLL
extern "C" int __stdcall AbortSystemShutdownW(int);   // ADVAPI32.DLL
extern "C" int __stdcall ImmAssociateContextEx(int, int, int);   // IMM32.DLL
extern "C" int __stdcall AddAtomA(int);   // KERNEL32.DLL
extern "C" int __stdcall AddAtomW(int);   // KERNEL32.DLL
extern "C" int __stdcall AddConsoleAliasA(int, int, int);   // KERNEL32.DLL
extern "C" int __stdcall AddConsoleAliasW(int, int, int);   // KERNEL32.DLL
extern "C" int __stdcall AIL_3D_distance_factor(int);   // MSS32.DLL
extern "C" int __stdcall AIL_3D_doppler_factor(int);   // MSS32.DLL
extern "C" int __stdcall AIL_3D_orientation(int, int, int, int, int, int, int);   // MSS32.DLL
extern "C" int __stdcall AIL_3D_position(int, int, int, int);   // MSS32.DLL
extern "C" int __stdcall AIL_3D_provider_attribute(int, int, int);   // MSS32.DLL
extern "C" int __stdcall AIL_3D_rolloff_factor(int);   // MSS32.DLL
extern "C" int __stdcall BindMoniker(int, int, int, int);   // OLE32.DLL
extern "C" int __stdcall CLIPFORMAT_UserFree(int, int);   // OLE32.DLL
extern "C" int __stdcall ActivateKeyboardLayout(int, int);   // USER32.DLL
extern "C" int __stdcall AdjustWindowRect(int, int, int);   // USER32.DLL
extern "C" int __stdcall AdjustWindowRectEx(int, int, int, int);   // USER32.DLL
extern "C" int __stdcall AllowSetForegroundWindow(int);   // USER32.DLL
extern "C" int __stdcall CloseDriver(int, int, int);   // WINMM.DLL
extern "C" int __stdcall AcceptEx(int, int, int, int, int, int, int, int);   // WSOCK32.DLL
extern "C" int __stdcall EnumProtocolsA(int, int, int);   // WSOCK32.DLL
__declspec(selectany) void* tu_context_iat_phantoms[22] = {
    (void*)&AbortSystemShutdownA,
    (void*)&AbortSystemShutdownW,
    (void*)&ImmAssociateContextEx,
    (void*)&AddAtomA,
    (void*)&AddAtomW,
    (void*)&AddConsoleAliasA,
    (void*)&AddConsoleAliasW,
    (void*)&AIL_3D_distance_factor,
    (void*)&AIL_3D_doppler_factor,
    (void*)&AIL_3D_orientation,
    (void*)&AIL_3D_position,
    (void*)&AIL_3D_provider_attribute,
    (void*)&AIL_3D_rolloff_factor,
    (void*)&BindMoniker,
    (void*)&CLIPFORMAT_UserFree,
    (void*)&ActivateKeyboardLayout,
    (void*)&AdjustWindowRect,
    (void*)&AdjustWindowRectEx,
    (void*)&AllowSetForegroundWindow,
    (void*)&CloseDriver,
    (void*)&AcceptEx,
    (void*)&EnumProtocolsA,
};
