#include "Chat.h"

// 0x1001c640 -- adds a line to the chat on the screen, and to chat.txt when that is written. The arguments language and kind aren't used
void __cdecl showChatMessage(wchar_t *text, int language, unsigned short kind)
{
    int count;

    if (chatLogFile != 0)   // 0x100633d8
        writeChatMessageToFile(text);
    textbox_add_lines(chatTextBox, text);   // 0x10063234
    count = min(chatTextBox->lineCount, chatTextBox->maxLines);   // 0x10063234
    chatTextScrollbar->count = max(1, count - chatTextBox->linesShown + 1);   // 0x10061c58, 0x10063234
    chatTextScrollbar->position = ((UITextLine *)chatTextBox->firstShown->data)->number;   // 0x10061c58, 0x10063234
    scrollbar_draw(chatTextScrollbar);   // 0x10061c58
}
