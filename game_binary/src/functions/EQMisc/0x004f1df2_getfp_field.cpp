
// 0x004f1df2 getfp_field (PPC's getfp_field(char*): the next field of the line, through getnextfield 0x004f1d6b, as a floating-point number; ours was parseFloatFromString)
int __cdecl getnextfield(char* sourceString, char* destBuffer);   // definer's C++ declaration; 0x004f1d6b
extern "C" double __cdecl atof(const char*);

extern "C" double __cdecl getfp_field(char* inputString)   // 0x004f1df2
{
    char buffer[256];
    getnextfield(inputString, buffer);   // 0x004f1d6b
    return atof(buffer);
}
