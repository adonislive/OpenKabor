#include <string.h>
#include <wchar.h>
#include "Expansion.h"

// 0x10028d50 -- the screen of a vote with more than 3 answers, a button for each; the answer is sent. With more than 17 answers nothing is shown.
// Returns true when the server says to quit
bool __cdecl displayVoteScreen()
{
    bool done = false;
    bool quit = false;

    if (voteAnswerCount > 17)   // 0x101e6e24
        return false;
    wchar_t *text = wcstok(voteText, L"\n");   // 0x101e6e28
    if (text == 0)
        return false;

    surface_background(screenSurface, L"eqvote.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txvote.bmp"), 0, 0);   // 0x1005e1b0
    UIInputField *question = input_create(screenSurface, 0x3c, 0x4a, 0x212, 0x2a, 0x1f4, 0, TEXTSIZE_NORMAL, TEXTCOLOR_BLUE, UIINPUT_READONLY);   // 0x1005e1b0
    input_insert(question, text, true);

    int spacing;
    int y;
    if (voteAnswerCount > 14) {   // 0x101e6e24
        spacing = 0x16;
        y = 0x66;
    } else if (voteAnswerCount > 13) {   // 0x101e6e24
        spacing = 0x16;
        y = 0x76;
    } else {
        spacing = 0x13c / voteAnswerCount;   // 0x101e6e24
        y = spacing / 2 + 0x6a;
    }

    UIButton *buttons[17];
    memset(buttons, 0, sizeof(buttons));
    int i;
    for (i = 0; i < voteAnswerCount; i++) {   // 0x101e6e24
        buttons[i] = button_create_standard(screenSurface, 0, y, UIPLACE_CENTER_X, UISTANDARD_ANSWER);   // 0x1005e1b0
        wchar_t *answer = wcstok(0, L"\n");
        if (answer != 0)
            button_text(buttons[i], TEXTCOLOR_BLACK, answer, TEXTSIZE_NORMAL, 0);
        y += spacing;
    }

    cursorVisible = true;   // 0x1005e174
    gfx_update();
    do {
        if (SisaServerMsgLoop() == SISAMSG_QUIT) {
            quit = true;
            done = true;
        }
        UIEvent *event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                for (i = 0; i < voteAnswerCount; i++) {   // 0x101e6e24
                    if (buttons[i] == event->element) {
                        voteAnswer = i;   // 0x100589c8
                        voteAnswerCount = 0;   // 0x101e6e24
                        pack_begin(SISAMSG_VOTE);
                        pack_long(voteAnswer);   // 0x100589c8
                        sendPackedMessage();
                        gfx_update();
                        done = true;
                        break;
                    }
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            }
            free(event);
        }
    } while (!done);
    cursorVisible = false;   // 0x1005e174

    for (i = 0; i < 17; i++) {
        if (buttons[i] != 0) {
            button_destroy(buttons[i]);
            buttons[i] = 0;
        }
    }
    if (question != 0)
        input_destroy(question);
    event_clear(0);
    return quit;
}
