#include "Text.h"

// 0x1000c290 -- adds an empty run in any color
UITextRun * __cdecl textline_add_run_color(UITextLine *line, int color)
{
    UITextRun *run;

    run = textline_add_run(line);
    run->code = 0;
    run->color = color;
    return run;
}
