// Link-steering item, NOT recovered source (for the IsBadReadPtr import).
// A member added to crt_main.lib and loaded by an /INCLUDE of the anchor placed between the
// C runtime list's __sopen (open.obj) and __mtinit (tidtable.obj): its reference to IsBadReadPtr then enters the
// import resolution order between GetFileType and TlsAlloc, as in eqgame (KERNEL32 #79).
// The anchor is an empty function (one ret) so that identical-code folding merges it into the existing ret group;
// the referencing function is never called, so /OPT:REF drops it.
extern "C" __declspec(dllimport) int __stdcall IsBadReadPtr(const void*, unsigned int);
extern "C" void w3_steer_ibrp(void) {}
extern "C" int w3_steer_ibrp_ref(void) { return IsBadReadPtr(0, 0); }
