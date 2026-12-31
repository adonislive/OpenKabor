#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wchar.h>
#include "ServerList.h"
#include "Login.h"
#include "DllMain.h"
#include "Text.h"
#include "Image.h"

// 0x100275d0 -- the screen with the servers: PLAY, REGISTER EXPANSION, NEWS, CHAT, ADMIN and EXIT. Asks for the list again every minute. Returns the
// next screen. Mistake of the DLL: it looks for the last chosen server while the list is still empty, and compares its name with addresses. It
// doesn't show: when the list comes, sorting it (0x10027110, 0x10027250) finds that server by its name
short __cdecl displayServerSelectionScreen()
{
    bool done = false;
    UIButton *playButton = 0;
    UIButton *chatButton = 0;
    UIButton *adminButton = 0;
    UIButton *expansionButton = 0;
    bool listReady = false;
    int expansionFont = 0x14;
    int next = SCREEN_PLAY;   // with short, as the function returns it, the bytes differ

    serverCount = 0;   // 0x101e859e
    saveLoadServerOptions(false);
    surface_background(screenSurface, L"selserver.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txselserver.bmp"), 0, 0);   // 0x1005e1b0
    serverMessageBackground = surface_create(0x17c, 0x14, 0x10);   // 0x101e6e1c
    surface_blit(serverMessageBackground, 0, 0, screenSurface, 0x74, 0x16a, 0x17c, 0x14, 0);   // 0x101e6e1c, 0x1005e1b0
    UIButton *exitButton = button_create_standard(screenSurface, 0xb, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    UIButton *newsButton = button_create_standard(screenSurface, 0x109, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_EXITBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_NEWSBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_CHATBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
    button_text(newsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEWSBUTTON], font, 0);   // 0x1007ff60
    serverMessageLine = button_create(screenSurface, 0xf0, 0x168, 0, L"selserver_overlay.bmp", L"selserver_overlay.bmp",   // 0x101e6d10, 0x1005e1b0
        L"selserver_overlay.bmp");
    serverNameList = listbox_create(screenSurface, 0x82, 0x64, 0x117, 0xd4, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x101e6d18, 0x1005e1b0
    serverScrollbar = scrollbar_create(screenSurface, 0x36, 0x37, 0x10, 0x128, 0);   // 0x101e6d14, 0x1005e1b0
    serverPlayersList = listbox_create(screenSurface, 0x19a, 0x64, 0x78, 0xd4, UILIST_NO_SELECTION, TEXTCOLOR_LIGHT_BROWN);   // 0x101de208, 0x1005e1b0

    UICheckbox *checkboxes[3];   // only two are used, but with [2] the bytes differ
    text_draw(screenSurface, 0xd2, 0x52, TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_SERVER_NAME], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    checkboxes[0] = checkbox_create(screenSurface, 0xbe, 0x52, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
                                    serverSort == SERVERSORT_NAME, TEXTCOLOR_WHITE,   // 0x100589cc
                                    emptyWideText, TEXTSIZE_NORMAL, 0);   // 0x1005e12c
    text_draw(screenSurface, 0x14a, 0x52, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
        eqText.strings[SISATEXT_SERVER_PLAYERS], TEXTSIZE_NORMAL, 0);   // 0x1007ff60
    checkboxes[1] = checkbox_create(screenSurface, 0x136, 0x52, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
                                    serverSort == SERVERSORT_PLAYERS, TEXTCOLOR_WHITE,   // 0x100589cc
                                    emptyWideText, TEXTSIZE_NORMAL, 0);   // 0x1005e12c
    UICheckbox *selected = checkboxes[serverSort];   // 0x100589cc

    statusBackground = surface_create(0x118, 0x14, 0x10);   // 0x1007fb24
    surface_blit(statusBackground, 0, 0, screenSurface, 0x82, 0x139, 0x118, 0x14, 0);   // 0x1007fb24, 0x1005e1b0
    sendNetworkCommand(SISAMSG_BANNER);
    serverListOpen = true;   // 0x101e859b
    requestGameServerList(serverCount);   // 0x101e859e
    cursorVisible = true;   // 0x1005e174
    gfx_update();

    serverNameList->selected = 0;   // 0x101e6d18
    for (short i = 0; i < serverCount; i++) {   // 0x101e859e
        if (wcscmp(chosenServer, serverList[i].address) == 0)   // 0x101e85b0, 0x101de610
            serverNameList->selected = i;   // 0x101e6d18
    }

    time_t lastRequest;
    time_t now;
    time(&lastRequest);
    switch (eqLogin->returnCode) {   // 0x1007fb6c
    case -1:   // the game couldn't log in
        eqLogin->returnCode = 0;   // 0x1007fb6c
        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_EQ_ERROR_RETURN], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
        break;
    case -2:   // the player's character is still in the game
        eqLogin->returnCode = 0;   // 0x1007fb6c
        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_EQ_LINKDEAD_RETURN], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
        break;
    }

    do {
        switch (SisaServerMsgLoop()) {
        case SISAMSG_LIST_EQSERVERS:
            showServerMessage(eqText.strings[GREEN_SERVER_SHORT], false);   // 0x1007ff60
            if (showAdminButton && adminButton == 0) {   // 0x101e85a8
                adminButton = button_create_standard(screenSurface, 0xb, 0x186, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
                button_text(adminButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_ADMINBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
            }
            if (expansionsKnown && expansionButton == 0 && !done   // 0x101e85ac
                && getExpansionFlags(accountExpansions) != (EXPANSION_KUNARK | EXPANSION_VELIOUS | EXPANSION_LUCLIN)) {   // 0x101e6e20
                expansionFont = text_fit_font(screenSurface, 0xd2, 0x22, getExpansionButtonText(accountExpansions),   // 0x1005e1b0, 0x101e6e20
                    expansionFont,
                    FW_SEMIBOLD);
                expansionButton = button_create_standard(screenSurface, 0x8e, 0x186, 0, UISTANDARD_LARGE);   // 0x1005e1b0
                button_text(expansionButton, TEXTCOLOR_BLACK, getExpansionButtonText(accountExpansions), expansionFont, FW_SEMIBOLD);   // 0x101e6e20
                showExpansionStatus();
            }
            if (chatButton == 0 && wcslen(chatServerAddress) != 0) {   // 0x101de20c
                chatButton = button_create_standard(screenSurface, 0x8a, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
                button_text(chatButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_CHATBUTTON], font, 0);   // 0x1007ff60
            }
            if (playButton == 0 && serverCount > 0) {   // 0x101e859e
                wchar_t normalImage[0x20];
                wchar_t pressedImage[0x20];
                wchar_t hotImage[0x20];
                wcscpy(normalImage, getLocalizedImageName(L"eqbutton1.bmp"));
                wcscpy(pressedImage, getLocalizedImageName(L"eqbutton2.bmp"));
                wcscpy(hotImage, getLocalizedImageName(L"eqbutton3.bmp"));
                playButton = button_create(screenSurface, 0x1a5, 0x185, 0, normalImage, pressedImage, hotImage);   // 0x1005e1b0
            }
            if (!listReady) {
                if (serverNameList->selected > serverCount - 15) {   // 0x101e6d18, 0x101e859e
                    serverNameList->first = serverCount - 15;   // 0x101e6d18, 0x101e859e
                    serverPlayersList->first = serverCount - 15;   // 0x101de208, 0x101e859e
                    serverScrollbar->position = serverCount - 15;   // 0x101e6d14, 0x101e859e
                } else {
                    serverNameList->first = serverNameList->selected;   // 0x101e6d18
                    serverPlayersList->first = serverNameList->selected;   // 0x101de208, 0x101e6d18
                    serverScrollbar->position = serverNameList->selected;   // 0x101e6d14, 0x101e6d18
                }
            }
            listReady = true;
            break;
        case SISAMSG_BANNER:
            banner_show(getLocalizedImageName(L"sbanner.bmp"));
            break;
        case SISAMSG_VOTE:
            clearServerMessage();
            if (voteAnswerCount > 3) {   // 0x101e6e24
                done = true;
                next = SCREEN_POLL;
                returnScreen = SCREEN_SERVER_SELECT;   // 0x1005877e
            } else if (voteAnswerCount > 0) {   // 0x101e6e24
                voteAnswer = showVoteDialog(screenSurface, voteText, voteAnswerCount);   // 0x100589c8, 0x1005e1b0, 0x101e6e28, 0x101e6e24
                if (voteAnswer > -1) {   // 0x100589c8
                    pack_begin(SISAMSG_VOTE);
                    pack_long(voteAnswer);   // 0x100589c8
                    sendPackedMessage();
                }
                voteAnswerCount = 0;   // 0x101e6e24
            }
            break;
        case SISAMSG_ERROR:
            clearServerMessage();
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            next = SCREEN_LOGIN;
            done = true;
            break;
        case SISAMSG_SERVER_DOWN:
            clearServerMessage();
            wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_WORLD_DOWN]);   // 0x101eb590, 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            break;
        case SISAMSG_PLAY_GAME:
            done = true;
            next = SCREEN_PLAY;
            wcscpy(sisa_account_key, L"0");   // 0x1022b590
            break;
        case SISAMSG_DRAW_SERVERS:
            redrawServers = true;   // 0x101e85a4
            break;
        case SISAMSG_PLAYER_NOT_IN_GAME:
            showServerMessage(eqText.strings[SUBMITING_PLAYER], true);   // 0x1007ff60
            SisaRequestPlayGame();
            break;
        case SISAMSG_PLAYER_ON_SERVER:
            if (wcsicmp(requestedServer, eq_server_selected) == 0) {   // 0x101e6d1c, 0x1007fc28
                if (accountExpansions != 0)   // 0x101e6e20
                    text_draw(screenSurface, 0x74, 0x16a, getExpansionColor(accountExpansions),   // 0x1005e1b0, 0x101e6e20
                        getExpansionText(accountExpansions), TEXTSIZE_NORMAL, 0);   // 0x101e6e20
                showServerMessage(eqText.strings[SUBMITING_PLAYER], true);   // 0x1007ff60
                SisaRequestPlayGame();
            } else {
                ServerInfo *server = findServerByAddress(eq_server_selected);   // 0x1007fc28
                if (server == 0) {
                    showConfirmationDialog(screenSurface,   // 0x1005e1b0
                                           L"Error 1100: You cannot enter Test Server while you have an active character on a live server.",
                        eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                } else {
                    clearServerMessage();
                    swprintf(sisaScratchBuffer, eqText.strings[SISAMSG_ALREADY_ON_SERVER], server->name, server->name);   // 0x101eb590, 0x1007ff60
                    if (showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                            eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1007ff60
                        showServerMessage(eqText.strings[SUBMITING_PLAYER], true);   // 0x1007ff60
                        SisaRequestPlayGame();
                    }
                }
            }
            break;
        case SISAMSG_REGISTER:
            if (next == SCREEN_BILLING_LEGENDS) {
                closeNetworkLibrary();
                SisaOpenComms(L"reg");
                showServerMessage(eqText.strings[PREP_REG], true);   // 0x1007ff60
                screenAfterLogin = next;   // 0x1005877c
                attemptLogin(sisa_current_handle, accountPassword);   // 0x1022b714, 0x1022c96c
            }
            break;
        case SISAMSG_ABOUT_PREMIUM:
            {
                int answer = showLegendsOnlyDialog();
                if (answer == SCREEN_BILLING_LEGENDS) {
                    requestPlans();
                    next = SCREEN_BILLING_LEGENDS;
                } else if (answer == SCREEN_QUIT) {
                    next = SCREEN_QUIT;
                    done = true;
                }
            }
            break;
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_OPTION_LOGIN:   // the answer to attemptLogin above; next is SCREEN_BILLING_LEGENDS
            done = true;
            break;
        }

        time(&now);
        if (now > lastRequest + 60) {
            lastRequest = now;
            requestGameServerList(serverCount);   // 0x101e859e
        }
        if (redrawServers) {   // 0x101e85a4
            updateServerLists();
            redrawServers = false;   // 0x101e85a4
        }
        banner_update();

        UIEvent *event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ESCAPE:
                    gfx_update();
                    next = SCREEN_START_MENU;
                    done = true;
                    break;
                case UIKEY_ENTER:
                    if (listReady) {
                        wcscpy(eq_server_selected, serverList[serverNameList->selected].address);   // 0x1007fc28, 0x101de610, 0x101e6d18
                        wcscpy(requestedServer, eq_server_selected);   // 0x101e6d1c, 0x1007fc28
                        showServerMessage(eqText.strings[SCANNING_WORLD], true);   // 0x1007ff60
                        SisaIsPlayerInGame();
                    }
                    break;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == serverScrollbar) {   // 0x101e6d14
                    if (serverScrollbar->position < 0)   // 0x101e6d14
                        serverScrollbar->position = 0;   // 0x101e6d14
                    serverNameList->first = serverScrollbar->position;   // 0x101e6d18, 0x101e6d14
                    serverPlayersList->first = serverScrollbar->position;   // 0x101de208, 0x101e6d14
                    listbox_draw(serverNameList);   // 0x101e6d18
                    listbox_draw(serverPlayersList);   // 0x101de208
                } else if (event->element == serverNameList) {   // 0x101e6d18
                    redrawServers = true;   // 0x101e85a4
                } else {
                    short index = checkbox_select((UICheckbox *)event->element, checkboxes, 2, &selected);
                    if (index != -1) {
                        serverSort = index;   // 0x100589cc
                        selected = checkboxes[index];
                        sortServers();
                        serverNameList->first = 0;   // 0x101e6d18
                        serverPlayersList->first = 0;   // 0x101de208
                    }
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == playButton) {
                    if (showLuclinWarningDialog(accountExpansions))   // 0x101e6e20
                        WritePrivateProfileStringA("Defaults", "LuclinWarning", "1", ".\\eqclient.ini");
                    wcscpy(eq_server_selected, serverList[serverNameList->selected].address);   // 0x1007fc28, 0x101de610, 0x101e6d18
                    wcscpy(requestedServer, eq_server_selected);   // 0x101e6d1c, 0x1007fc28
                    showServerMessage(eqText.strings[SCANNING_WORLD], true);   // 0x1007ff60
                    SisaIsPlayerInGame();
                } else if (event->element == exitButton) {
                    next = SCREEN_START_MENU;
                    done = true;
                } else if (event->element == adminButton) {
                    next = SCREEN_ADMIN_CHAT;
                    done = true;
                } else if (event->element == chatButton) {
                    next = SCREEN_CHAT;
                    done = true;
                } else if (event->element == newsButton) {
                    next = SCREEN_NEWS;
                    returnScreen = SCREEN_SERVER_SELECT;   // 0x1005877e
                    done = true;
                } else if (event->element == expansionButton) {
                    next = getExpansionScreen(accountExpansions);   // 0x101e6e20
                    returnScreen = SCREEN_SERVER_SELECT;   // 0x1005877e
                    done = true;
                }
                break;
            }
            free(event);
        }
    } while (!done);

    serverListOpen = false;   // 0x101e859b
    banner_close();
    cursorVisible = false;   // 0x1005e174
    element_destroy_all(screenSurface);   // 0x1005e1b0
    surface_release(serverMessageBackground);   // 0x101e6e1c
    surface_release(statusBackground);   // 0x1007fb24
    event_clear(0);
    saveLoadServerOptions(true);
    pcDelay.filled = false;   // 0x101805a0
    return next;
}
