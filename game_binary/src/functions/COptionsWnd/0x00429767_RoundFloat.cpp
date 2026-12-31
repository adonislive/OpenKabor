
// 0x00429767 RoundFloat (78B, medium)
// 0x00429767 RoundFloat
// Our name; no source names this address. A free function, not a member: it rounds half up, ceil when the fractional
// part is 0.5 or more, floor otherwise. Caller: SyncDisplayPage 0x0042a5e5 (the spell particles opacity slider).
// It opens COptionsWnd's address run, so the file stays in this folder.
extern "C" double __cdecl fmod(double, double);
extern "C" double __cdecl floor(double);
extern "C" double __cdecl ceil(double);
__int64 __cdecl RoundFloat(float value) {   // 0x00429767
    double dval = (double)value;
    float frac = (float)fmod(dval, 1.0);
    if (frac >= 0.5f)
        return (__int64)ceil(dval);
    else
        return (__int64)floor(dval);
}
