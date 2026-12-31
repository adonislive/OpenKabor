#include "Chat.h"
#include "ServerList.h"
#include "Screens.h"

// 0x1001bc40 -- the chat screen, on the chat server (SCREEN_CHAT) or, when chatServer is false, on the login server's connection (SCREEN_ADMIN_CHAT).
// Returns the number of the next screen. Mistake of the DLL: with fewer rooms or people than fit, scrollbar_draw can set the scrollbar's position
// below 0, and that becomes the list's first row; then a click on a row chooses one above it or none
short __cdecl displayChatScreen(bool chatServer)
{
    short next;
    bool done;
    UIButton *exitButton;
    UIButton *helpButton;
    UIButton *newsButton;
    UIButton *guildsButton;
    UIButton *playButton;
    UIInputField *field;
    UIEvent *event;
    UIListItem *item;
    LinkedListNode *node;
    int font;
    int i;

    next = SCREEN_START_MENU;
    done = false;
    scrollToCurrentRoom = true;   // 0x10057fca
    if (chatServer && !enterChatServer(&next))
        return next;

    surface_background(screenSurface, L"chat.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txchat.bmp"), 0, 0);   // 0x1005e1b0
    exitButton = button_create_standard(screenSurface, 0xb, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    helpButton = button_create_standard(screenSurface, 0x8a, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    newsButton = button_create_standard(screenSurface, 0x109, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    guildsButton = button_create_standard(screenSurface, 0x186, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    playButton = button_create_standard(screenSurface, 0x203, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_EXITBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_HELPBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEWSBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_PLAYBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_GUILDSBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
    button_text(helpButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_HELPBUTTON], font, 0);   // 0x1007ff60
    button_text(newsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEWSBUTTON], font, 0);   // 0x1007ff60
    if (guildsButton != 0)
        button_text(guildsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_GUILDSBUTTON], font, 0);   // 0x1007ff60
    button_text(playButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PLAYBUTTON], font, 0);   // 0x1007ff60
    field = input_create(screenSurface, 0x18, 0x18b, 0x178, 0x10, 0xfe, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LIGHT_BROWN, 0);   // 0x1005e1b0
    input_focus(field);
    clearTypedLines();
    clearReplyNames();
    chatTextScrollbar = scrollbar_create(screenSurface, 0x1a7, 0x32, 0x10, 0x145, 0);   // 0x10061c58, 0x1005e1b0
    chatTextBox = textbox_create(screenSurface, 0x26, 0x4c, 0x15c, 0x112, 0x12c, TEXTCOLOR_DARK_BROWN,   // 0x10063234, 0x1005e1b0
                                normalFont, chatTextScrollbar);   // 0x1005e1c0, 0x10061c58
    peopleList = listbox_create(screenSurface, 0x1d7, 0xd2, 0x70, 0xbc, 0, TEXTCOLOR_DARK_BROWN);   // 0x10063238, 0x1005e1b0
    peopleScrollbar = scrollbar_create(screenSurface, 0x265, 0xc6, 0x10, 0xe5, 0);   // 0x10063034, 0x1005e1b0
    roomList = listbox_create(screenSurface, 0x1d7, 0x49, 0x70, 0x6a, 0, TEXTCOLOR_DARK_BROWN);   // 0x1006323c, 0x1005e1b0
    roomScrollbar = scrollbar_create(screenSurface, 0x265, 0x32, 0x10, 0x91, 0);   // 0x1005e7d8, 0x1005e1b0
    initializeChatSystem();
    cursorVisible = true;   // 0x1005e174
    gfx_update();

    while (!done) {
        switch (handleChatServerMessages()) {
        case SISAMSG_VOTE:
            if (!chatServer) {
                if (voteAnswerCount > 3) {   // 0x101e6e24
                    done = true;
                    next = SCREEN_POLL;
                } else if (voteAnswerCount > 0) {   // 0x101e6e24
                    voteAnswer = showVoteDialog(screenSurface, voteText, voteAnswerCount);   // 0x100589c8, 0x1005e1b0, 0x101e6e28, 0x101e6e24
                    if (voteAnswer > -1) {   // 0x100589c8
                        pack_begin(SISAMSG_VOTE);
                        pack_long(voteAnswer);   // 0x100589c8
                        sendPackedMessage();
                    }
                    voteAnswerCount = 0;   // 0x101e6e24
                }
            }
            break;
        case SISAMSG_MACRO:
            showMacroListDialog(field->text, sisaScratchBuffer);   // 0x101eb590
            field->cursor = wcslen(field->text);
            element_draw(field);
            break;
        case SISAMSG_GUILD:
            if (chatServer) {
                next = SCREEN_GUILD_FORM;
                done = true;
            }
            break;
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_BANNER:
            banner_show(L"chattop1.bmp");
            break;
        case SISAMSG_END_CHAT:
        case SISAMSG_LANGUAGE:
            next = SCREEN_START_MENU;
            done = true;
            break;
        case SISAMSG_END_CHAT_TEXT:
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            next = SCREEN_SERVER_SELECT;
            done = true;
            break;
        }
        banner_update();

        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                switch ((unsigned char)event->key) {   // the bytes need the cast
                case UIKEY_ESCAPE:
                    gfx_update();
                    done = true;
                    break;
                case UIKEY_TAB:
                    if (replyNameCount != 0) {   // 0x100633d4
                        focusedField->cursor = 0;   // 0x1005e1bc
                        wcscpy(sisaScratchBuffer, L"/");   // 0x101eb590
                        wcscat(sisaScratchBuffer, getNextReplyName());   // 0x101eb590
                        wcscat(sisaScratchBuffer, L" ");   // 0x101eb590
                        wcscpy(field->text, sisaScratchBuffer);   // 0x101eb590
                        focusedField->cursor += wcslen(sisaScratchBuffer);   // 0x1005e1bc, 0x101eb590
                    }
                    break;
                case UIKEY_UP:
                    if (shownTypedLine > 0)   // 0x100633d2
                        shownTypedLine--;   // 0x100633d2
                    input_clear(field);
                    input_insert(field, typedLines[shownTypedLine], true);   // 0x10061c5c, 0x100633d2
                    break;
                case UIKEY_DOWN:
                    if (shownTypedLine < typedLineCount)   // 0x100633d2, 0x100633d0
                        shownTypedLine++;   // 0x100633d2
                    input_clear(field);
                    if (shownTypedLine < typedLineCount)   // 0x100633d2, 0x100633d0
                        input_insert(field, typedLines[shownTypedLine], true);   // 0x10061c5c, 0x100633d2
                    break;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == chatTextScrollbar) {   // 0x10061c58
                    node = chatTextBox->lines.first;   // 0x10063234
                    for (i = 0; i < chatTextScrollbar->position && node != 0; i++)   // 0x10061c58
                        node = node->next;
                    chatTextBox->firstShown = node;   // 0x10063234
                    textbox_draw(chatTextBox);   // 0x10063234
                } else if (event->element == peopleScrollbar) {   // 0x10063034
                    peopleList->first = peopleScrollbar->position;   // 0x10063238, 0x10063034
                    listbox_draw(peopleList);   // 0x10063238
                    scrollbar_draw(peopleScrollbar);   // 0x10063034
                } else if (event->element == roomScrollbar) {   // 0x1005e7d8
                    roomList->first = roomScrollbar->position;   // 0x1006323c, 0x1005e7d8
                    listbox_draw(roomList);   // 0x1006323c
                    scrollbar_draw(roomScrollbar);   // 0x1005e7d8
                } else if (event->element == peopleList) {   // 0x10063238
                    item = listbox_get_selected_row(peopleList);   // 0x10063238
                    if (item != 0 && wcslen(item->text) != 0) {
                        if (wcslen(field->text) == 0) {
                            input_insert(field, L"/", true);
                            input_insert(field, item->text, true);
                            input_insert(field, L" ", true);
                        } else {
                            input_insert(field, item->text, true);
                        }
                        peopleList->selected = -1;   // 0x10063238
                        listbox_draw(peopleList);   // 0x10063238
                    }
                } else if (event->element == roomList) {   // 0x1006323c
                    enterChatRoom(roomList->selected);   // 0x1006323c
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == field) {
                    normalizeSpaces(field->text);
                    lowerCaseIfShouting(field->text);
                    if (field->text[0] == L'#') {
                        processReplyCommand(field->text);
                        processVersionCommand(field->text);
                    }
                    sendChatMessage(field->text);
                    addTypedLine(field->text);
                    input_clear(field);
                } else if (event->element == exitButton) {
                    next = SCREEN_START_MENU;
                    done = true;
                } else if (event->element == helpButton) {
                    next = SCREEN_CHAT_HELP;
                    done = true;
                } else if (event->element == newsButton) {
                    next = SCREEN_NEWS;
                    done = true;
                } else if (event->element == guildsButton && chatServer) {
                    next = SCREEN_GUILDS;
                    done = true;
                } else if (event->element == playButton) {
                    next = SCREEN_SERVER_SELECT;
                    done = true;
                }
                break;
            }
            free(event);
        }
    }

    cursorVisible = false;   // 0x1005e174
    focusedField = 0;   // 0x1005e1bc
    cleanupChatSystem();
    banner_close();
    button_destroy(helpButton);
    button_destroy(exitButton);
    button_destroy(newsButton);
    if (guildsButton != 0)
        button_destroy(guildsButton);
    button_destroy(playButton);
    textbox_destroy(chatTextBox);   // 0x10063234
    input_destroy(field);
    scrollbar_destroy(chatTextScrollbar);   // 0x10061c58
    listbox_destroy(peopleList);   // 0x10063238
    scrollbar_destroy(peopleScrollbar);   // 0x10063034
    listbox_destroy(roomList);   // 0x1006323c
    scrollbar_destroy(roomScrollbar);   // 0x1005e7d8
    event_clear(0);
    returnScreen = chatServer ? SCREEN_CHAT : SCREEN_ADMIN_CHAT;   // 0x1005877e
    if (chatServer && next == SCREEN_SERVER_SELECT)
        leaveChatServer(&next);
    else if (next == SCREEN_START_MENU)
        onChatServer = false;   // 0x100633e0
    return next;
}
