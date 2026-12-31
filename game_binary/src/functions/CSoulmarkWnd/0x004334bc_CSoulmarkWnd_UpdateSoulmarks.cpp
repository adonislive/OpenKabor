// 0x004334bc CSoulmarkWnd_UpdateSoulmarks
// COMPILE_FLAGS: /O1

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int size);


#pragma optimize("y", off)

#include "CSoulmarkWnd.h"
// 0x004334bc
void CSoulmarkWnd::UpdateSoulmarks(soulMarkList* list)   // 0x004334bc; message 0x41D0 in
{
    Clear(); // 0x00433cfb
    int remaining = 0xc;
    int i = 0;
    do {
        Marks[i].category = 0;
        if (list->marks[i].category != 0) {
            int* count = &Count;
            memcpy(&Marks[*count], &list->marks[i], sizeof(sMark));
            *count = *count + 1;
        }
        i++;
        remaining--;
    } while (remaining != 0);
    UpdateList(); // 0x00433536
}
