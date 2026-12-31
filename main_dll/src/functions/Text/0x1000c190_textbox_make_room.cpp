#include "Text.h"

// 0x1000c190 -- after a new line: moves on by one and draws the box when the lines shown are full, unless the player has scrolled back, and
// throws the oldest line away when there are more than maxLines
void __cdecl textbox_make_room(UITextBox *box)
{
    UITextLine *line;
    LinkedListNode *node;

    if (box->lineCount > box->linesShown && (box->scrollbar == 0 || box->scrollbar->position >= box->scrollbar->count - 1))
        textbox_scroll_line(box);
    if (box->lineCount > box->maxLines) {
        if (box->firstShown == box->lines.first)
            textbox_scroll_line(box);
        line = (UITextLine *)removeLinkedListNode(&box->lines, box->lines.first);
        while (line->runs.first != 0) {
            node = line->runs.first;
            free(((UITextRun *)node->data)->text);
            free(removeLinkedListNode(&line->runs, node));
        }
        free(line);
    }
}
