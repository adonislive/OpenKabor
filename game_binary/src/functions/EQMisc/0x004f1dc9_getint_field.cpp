
// 0x004f1dc9 getint_field (PPC's getint_field(char*): the next field of the line, through getnextfield 0x004f1d6b, as an int; ours was parseIntFromString)
int __cdecl getnextfield(char* sourceString, char* destBuffer);   // definer's C++ declaration; 0x004f1d6b
extern "C" int __cdecl atoi(const char*);

extern "C" int __cdecl getint_field(char* inputString)   // 0x004f1dc9
{
    char buffer[256];
    getnextfield(inputString, buffer);   // 0x004f1d6b
    return atoi(buffer);
}
