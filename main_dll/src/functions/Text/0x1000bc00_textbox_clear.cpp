#include "Text.h"

// 0x1000bc00 -- throws all lines of a text box away. The screen stays as it is
void __cdecl textbox_clear(UITextBox *box)
{
    UITextLine *line;
    UITextRun *run;

    while (box->lines.first != 0) {
        line = (UITextLine *)removeLinkedListNode(&box->lines, box->lines.first);
        while (line->runs.first != 0) {
            run = (UITextRun *)removeLinkedListNode(&line->runs, line->runs.first);
            free(run->text);
            free(run);
        }
        free(line);
    }
    box->lineCount = 0;
    box->firstShown = 0;
}
