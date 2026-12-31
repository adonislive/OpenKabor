// 0x00550f4f StringTable::findItem
// Source shape: the else arm's inner test is the enclosing test negated and spelled differently. Its dead arm is a
// second use of n, which keeps n a real variable beside size, so the original copies out (mov ecx,eax / sub ecx,edx /
// dec ecx). With one use, copy propagation renames n to size and c2 accumulates into it instead (sub eax,[esp+0x14] /
// dec eax / mov edi,eax), and size loses EBX.
//
// on the shared StringTable.h.

#include "StringTable.h"

StringItem* StringTable::findItem(unsigned long key, int startIdx, int size)   // 0x00550f4f
{
    while (size != 0) {
        int mid = size / 2 + startIdx;
        StringItem* entry = StringItems[mid];
        if (entry->ID == key) {
            return entry;
        }
        if (entry->ID > key) {
            size = size / 2;
        } else {
            int n = size - size / 2 - 1;
            startIdx = mid + 1;
            if (entry->ID <= key) {
                size = n;
            } else {
                size = n - size;
            }
        }
    }
    return 0;
}
