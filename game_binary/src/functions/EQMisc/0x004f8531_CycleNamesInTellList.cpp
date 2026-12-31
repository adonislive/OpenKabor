extern char g_0x007cf09c; // best guess: TELL_LIST_TOP
// u15: the two requirements are in conflict only while ONE expression serves both copies of
// the rotated condition:
//   - the GUARD copy must be alias-free (symbol base) so S4 can sink the store into the
//     cmp->jcc gap  -> every symbol form did hoist the cmp (u5/u6/u9/u10/u11)
//   - the LATCH copy must NOT be symbol-based or c2 strength-reduces it to a pointer walk
//     (mov ecx,0x7cf09c / sub ecx,0x40), which costs ECX and the dec flags (145B)
// A loop-carried pointer splits them: at the guard p is the constant symbol &g_0x007cf09c
// (== tellList[49], alias-free, folds to `cmp byte[0x7cf09c],CL`); in the body p is
// recomputed from the opaque integer base, so no address IV can form.

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_LastTell
extern "C" char g_0x007ce45c[50][64];   // g_LastTell (EQMisc.h)
extern "C" void CycleNamesInTellList(int direction);   // 0x004f8531

void CycleNamesInTellList(int direction)   // 0x004f8531
{
    if (g_LastTell[0][0] == 0) {
        void* s = g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(s)); // 0x005380fd
        return;
    }
    if (direction == 1) {
        if (last_tell_index > 0) { --last_tell_index; return; }
        int i = 0x31;
        const char* p = &g_0x007cf09c;
        last_tell_index = i;
        while (*p == 0) {
            i = --last_tell_index;
            if (i < 0) goto reset;
            if (i >= 0x32) goto reset;
            p = g_0x007ce45c[i];   // 0x007ce45c
        }
        return;
    }
    if (last_tell_index >= 0x31) goto reset;
    if (g_LastTell[last_tell_index + 1][0] != 0) { ++last_tell_index; return; }
reset:
    last_tell_index = 0;
}
