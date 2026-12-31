#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen, strcat (the real C runtime header)
// 0x004ef4be MakeNPCCorpseName (free, as Mac and PPC have it; the label and the file said EQ_PC_MakeNPCCorpseName)
// __cdecl, 2 params: char* nameBuffer + unsigned short id (MOVZX word [EBP+0xc])
// EBP frame, 64-byte local buffer corpseSuffix[64]


extern "C" {

}
char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a

int __cdecl MakeNPCCorpseName(char* nameBuffer, unsigned short id)   // 0x004ef4be
{
    int nameLength;
    int length;
    int maxRemainingChars;
    char corpseSuffix[64];
    char charToCheck;

    sprintf(corpseSuffix, "'s_corpse%u", id);  // 0x005c5f6c; 0x0060c0ec
    // the strlen(nameBuffer) call MUST sit between `nameLength = strlen+1`
    // and `maxRem = 0x40 - nameLength`. The cross-call lifetime keeps (n+1) materialized
    // (INC EAX) and stops dag_const_fold from reassociating 0x40-(n+1) -> 0x3F-n.
    // Any other order folds and is 1 byte short..
    nameLength = strlen(corpseSuffix) + 1;  // 0x005c69d0
    length = strlen(nameBuffer);  // 0x005c69d0
    maxRemainingChars = 0x40 - nameLength;
    if (length > maxRemainingChars) {
        UTF8_truncate(nameBuffer, maxRemainingChars);   // 0x0055601a
    }
    length = strlen(nameBuffer);  // 0x005c69d0
    if (2 < length) {
        charToCheck = nameBuffer[length - 3];
        if ((charToCheck >= '0') && (charToCheck <= '9')) {
            nameBuffer[length - 3] = '\0';
        }
        if ((nameBuffer[length - 2] >= '0') && (nameBuffer[length - 2] <= '9')) {
            nameBuffer[length - 2] = '\0';
        }
        if ((nameBuffer[length - 1] >= '0') && (nameBuffer[length - 1] <= '9')) {
            nameBuffer[length - 1] = '\0';
        }
    }
    strcat(nameBuffer, corpseSuffix);  // 0x005c63d0
    return 1;
}
