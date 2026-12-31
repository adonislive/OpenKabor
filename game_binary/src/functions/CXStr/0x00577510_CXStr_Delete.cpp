// 0x00577510 CXStr_Delete
// Source shape: the narrow case's loop reads through the member rep and the clamp reads r->length, as the original's registers.
#include "CXStr.h"
#pragma optimize("t", on)
void CXStr::Delete(long start, long count) {   // 0x00577510
    int* r = (int*)rep;
    int len;
    if (r) len = *(int*)((char*)r + 8);
    else len = 0;
    if (start >= len) return;
    if (!r) return;
    int cap;
    if (r) cap = *(int*)((char*)r + 8);
    else cap = 0;
    Assure(cap, *(int*)((char*)r + 0xC));
    r = (int*)rep;
    if (!r) return;
    int totalLen = *(int*)((char*)r + 8);
    if (count > totalLen - start) {
        count = *(int*)((char*)r + 8);
        count -= start;
    }
    int enc = *(int*)((char*)r + 0xC);
    int endIdx = start + count;
    switch (enc) {
    case 0:
        if (endIdx < totalLen) {
            do {
                char character = *((char*)rep + 0x14 + endIdx);
                *((char*)rep + 0x14 + start) = character;
                start++;
                endIdx++;
            } while (endIdx < *(int*)((char*)rep + 8));
        }
        r = (int*)rep;
        *(int*)((char*)r + 8) -= count;
        r = (int*)rep;
        *((char*)r + 0x14 + *(int*)((char*)r + 8)) = 0;
        return;
    case 1:
        if (endIdx < totalLen) {
            int dstOff = start + start + 0x14;
            int srcOff = endIdx + endIdx + 0x14;
            do {
                short wch = *(short*)((char*)r + srcOff);
                *(short*)((char*)r + dstOff) = wch;
                r = (int*)rep;
                dstOff += 2;
                srcOff += 2;
                endIdx++;
            } while (endIdx < *(int*)((char*)r + 8));
        }
        r = (int*)rep;
        *(int*)((char*)r + 8) -= count;
        r = (int*)rep;
        *(short*)((char*)r + 0x14 + *(int*)((char*)r + 8) * 2) = 0;
        return;
    }
}
#pragma optimize("", on)
