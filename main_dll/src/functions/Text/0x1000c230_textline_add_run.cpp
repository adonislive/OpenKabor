#include "Text.h"

// 0x1000c230 -- adds an empty run to a line, with room for 160 characters
UITextRun * __cdecl textline_add_run(UITextLine *line)
{
    UITextRun *run;

    run = (UITextRun *)malloc(sizeof(UITextRun));
    run->text = (wchar_t *)malloc(0x140);   // 160 characters
    memset(run->text, 0, 0x140);
    run->width = 0;
    insertLinkedListNodeAfter(&line->runs, 0, run);
    return run;
}
