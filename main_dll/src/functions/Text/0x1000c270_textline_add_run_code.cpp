#include "Text.h"

// 0x1000c270 -- adds an empty run in the color that a letter stands for
UITextRun * __cdecl textline_add_run_code(UITextLine *line, wchar_t code)
{
    UITextRun *run;

    run = textline_add_run(line);
    run->code = code;
    run->color = 0;
    return run;
}
