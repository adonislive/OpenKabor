#include "Text.h"

// 0x1000c190, expanded here
inline void __cdecl textbox_make_room(UITextBox *box)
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

// 0x1000c0b0 -- adds an empty line to a text box and returns it. It contains the whole of 0x1000c190, hence the inline copy above
UITextLine * __cdecl textbox_add_line(UITextBox *box)
{
    UITextLine *line;

    line = (UITextLine *)malloc(sizeof(UITextLine));
    line->number = box->lineCount;
    box->lineCount++;
    line->font = box->font;
    line->height = box->lineHeight;
    initializeLinkedList(&line->runs);
    insertLinkedListNodeAfter(&box->lines, 0, line);
    if (box->firstShown == 0)
        box->firstShown = box->lines.first;
    textbox_make_room(box);
    return line;
}
