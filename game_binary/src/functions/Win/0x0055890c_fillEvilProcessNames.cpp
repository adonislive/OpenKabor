// 0x0055890c fillEvilProcessNames
// A single offset IV, the address computed inline: the strength-reduced IVs come in argument-evaluation
// (right-to-left) order, as in its twin 0x004f1c59 (src add first).

extern "C" void* __cdecl memset(void* dst, int val, unsigned int n);
extern "C" char* __cdecl strcpy(char* dst, const char* src);

extern char g_processNameBuffer[0x1000];  // at 0x807e90

void fillEvilProcessNames(struct prohibExe* nameList) {   // 0x0055890c; message 0x4025 (Mac MSG_PROHIBITEXES): a short count, then count 64-byte process names from +2. Mac's parameter is a prohibExe*; no source gives its layout (Mac, Zeal, MMOBUGS, Server), so the body reads it as shorts
    int zero = 0;
    memset(g_processNameBuffer, zero, 0x1000);

    if (nameList == (struct prohibExe*)zero) return;
    int count = *(short*)nameList;
    int i = zero;
    if (count <= 0) return;

    int offset = zero;
    do {
        strcpy(g_processNameBuffer + offset, (char*)((short*)nameList + 1) + offset);   // name i: 64 bytes each after the count
        count = *(short*)nameList;
        i++;
        offset += 0x40;
    } while (i < count);
}
