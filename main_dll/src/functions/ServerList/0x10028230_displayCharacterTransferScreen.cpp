#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wchar.h>
#include "ServerList.h"
#include "Login.h"
#include "Text.h"
#include "Image.h"

// 0x10028230 -- the screen that moves all characters to another server. Returns the next screen. Mistake of the DLL: the same as in 0x100275d0
short __cdecl displayCharacterTransferScreen()
{
    bool done = false;
    UIButton *transferButton = 0;
    short next = SCREEN_SERVER_SELECT;
    bool listReady = false;
    bool sent = false;

    serverCount = 0;   // 0x101e859e
    saveLoadServerOptions(false);
    surface_background(screenSurface, L"selserver.bmp", 0x10);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txeq_chartrans.bmp"), 0, 0);   // 0x1005e1b0
    serverMessageBackground = surface_create(0x17c, 0x14, 0x10);   // 0x101e6e1c
    surface_blit(serverMessageBackground, 0, 0, screenSurface, 0x74, 0x16a, 0x17c, 0x14, 0);   // 0x101e6e1c, 0x1005e1b0
    UIButton *exitButton = button_create_standard(screenSurface, 0xb, 0x1b1, 0, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[SISATEXT_EXITBUTTON], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(exitButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_EXITBUTTON], font, 0);   // 0x1007ff60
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
    transferScreenOpen = true;   // 0x101e859c
    requestTransferServerList(serverCount);   // 0x101e859e
    cursorVisible = true;   // 0x1005e174
    gfx_update();

    serverNameList->selected = 0;   // 0x101e6d18
    for (short i = 0; i < serverCount; i++) {   // 0x101e859e
        if (wcscmp(chosenServer, serverList[i].address) == 0)   // 0x101e85b0, 0x101de610
            serverNameList->selected = i;   // 0x101e6d18
    }

    time_t lastRequest;
    time(&lastRequest);
    do {
        switch (SisaServerMsgLoop()) {
        case SISAMSG_LIST_TRANSFER_SERVERS:
            showServerMessage(eqText.strings[GREEN_SERVER_SHORT], false);   // 0x1007ff60
            if (transferButton == 0 && serverCount > 0) {   // 0x101e859e
                wchar_t normalImage[0x20];
                wchar_t pressedImage[0x20];
                wchar_t hotImage[0x20];
                wcscpy(normalImage, getLocalizedImageName(L"eqtransfer1.bmp"));
                wcscpy(pressedImage, getLocalizedImageName(L"eqtransfer2.bmp"));
                wcscpy(hotImage, getLocalizedImageName(L"eqtransfer3.bmp"));
                transferButton = button_create(screenSurface, 0x1a5, 0x185, 0, normalImage, pressedImage, hotImage);   // 0x1005e1b0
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
        case SISAMSG_TRANSFER_ANSWER:
        case SISAMSG_TRANSFER_ANSWER2:
            clearServerMessage();
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            next = SCREEN_SERVER_SELECT;
            done = true;
            break;
        case SISAMSG_ERROR:
            clearServerMessage();
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            next = SCREEN_LOGIN;
            done = true;
            break;
        case SISAMSG_QUIT:
            next = SCREEN_QUIT;
            done = true;
            break;
        case SISAMSG_DRAW_SERVERS:
            redrawServers = true;   // 0x101e85a4
            break;
        }

        time_t now;
        time(&now);
        if (now > lastRequest + 60) {
            lastRequest = now;
            requestTransferServerList(serverCount);   // 0x101e859e
        }
        if (redrawServers) {   // 0x101e85a4
            updateServerLists();
            redrawServers = false;   // 0x101e85a4
        }

        UIEvent *event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    next = SCREEN_START_MENU;
                    done = true;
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
                if (event->element == transferButton && !sent) {
                    swprintf(sisaScratchBuffer, eqText.strings[TRANSFER_AUTHORIZE],   // 0x101eb590, 0x1007ff60
                        serverList[serverNameList->selected].name);   // 0x101de610, 0x101e6d18
                    if (showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_YESBUTTON],   // 0x1005e1b0, 0x101eb590, 0x1007ff60
                            eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1007ff60
                        requestCharacterTransfer(serverList[serverNameList->selected].id);   // 0x101de610, 0x101e6d18
                        showServerMessage(eqText.strings[SISATEXT_TRANSFERING], true);   // 0x1007ff60
                        sent = true;
                    }
                } else if (event->element == exitButton) {
                    next = SCREEN_START_MENU;
                    done = true;
                }
                break;
            }
            free(event);
        }
    } while (!done);

    transferScreenOpen = false;   // 0x101e859c
    cursorVisible = false;   // 0x1005e174
    element_destroy_all(screenSurface);   // 0x1005e1b0
    surface_release(serverMessageBackground);   // 0x101e6e1c
    surface_release(statusBackground);   // 0x1007fb24
    event_clear(0);
    saveLoadServerOptions(true);
    return next;
}
