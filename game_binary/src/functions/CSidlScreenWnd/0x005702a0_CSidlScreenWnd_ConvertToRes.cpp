// 0x005702a0 CSidlScreenWnd_ConvertToRes

#pragma optimize("t", on)

#include "CSidlScreenWnd.h"
int CSidlScreenWnd::ConvertToRes(int pos, int size, int oldMax, int newMax)   // 0x005702a0
{
    int result = pos;
    int end;
    int half;

    do {
        if (oldMax == newMax) break;
        if (pos <= 0) { result = 0; goto L_fd; }
        end = pos + size;
        if (end >= oldMax) {
            result = newMax - size;
        } else {
            half = oldMax / 2;
            if (pos > half) { result = end - size - oldMax + newMax; break; }
            if (end > half) { result = newMax / 2 - half + pos; break; }
            result = pos;
        }
    } while (0);
L_f7:
    if (result >= 0) goto L_fd;
L_fb:
    result = 0;
L_fd:
    if (result + size > newMax) {
        result = newMax - size;
    }
    return result;
}

#pragma optimize("", on)
