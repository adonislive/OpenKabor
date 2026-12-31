#include <string.h>
#include <wchar.h>
#include "DllMain.h"
#include "Account.h"
#include "Chat.h"
#include "Expansion.h"
#include "Hardware.h"
#include "IntroVideo.h"
#include "libdes.h"
#include "LocalizedText.h"
#include "Login.h"
#include "News.h"

// 0x10006570, in UI. Only this function uses it, and in UI.h it would change Options 0x1001fc80 (see the note there)
LRESULT CALLBACK frontend_wndproc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

// 0x10025300 -- the DLL's entry: reads eqgame.exe's record, shows one screen after the other and writes the result into the record. Returns 0 when the
// game can start (the record says how), -1 when the player left, -2 when the record has the wrong size. When a pack file, the window or DirectX fails,
// cleanupGameResources 0x100235c0 shows why and ends the whole program, so the -2 after it isn't reached. Mistake of the DLL: started with a session and
// a server but no name and password, it never ends (SCREEN_SESSION below)
extern "C" int __cdecl new_dll_main(int module, _EQLogin *record, int size)
{
    if (size != sizeof(_EQLogin))
        return -2;

    bool signedIn = false;
    short screen;
    logMessage("trace.txt");
    dllModule = module;   // 0x101c0b10
    SetEcryptionKey("Np(z02GIwMJD%K:[d#Y");
    wcscpy(sisa_current_handle, emptyWideText);   // 0x1022b714, 0x1005e12c
    wcscpy(accountPassword, emptyWideText);   // 0x1022c96c, 0x1005e12c
    logMessage("Passed from .exe:\n# devices = %d\nwindow = %x", record->adapters.count, record->window);
    logMessage("Login = %s\nEQ Passwd = %s, Password = %s\nreturn_code = %d", record->login, record->stationPassword, record->password,
        record->returnCode);
    logMessage("Server = %s\nLast Zone = %s\n", record->server, record->lastZone);
    logMessage("EXE = %s", record->exe);
    logMessage("sessionID = %s\ncharacter = %s", record->session, record->character);
    eqLogin = record;   // 0x1007fb6c
    gameWindow = record->window;   // 0x101c06b8
    copyAdapterDescriptions(&record->adapters);
    fillLanguageNames();
    wcscpy(sisa_current_handle, IncommingConvert(record->currentHandle));   // 0x1022b714
    wcscpy(accountPassword, IncommingConvert(record->password));   // 0x1022c96c
    wcscpy(eq_server_selected, IncommingConvert(record->server));   // 0x1007fc28
    wcscpy(exeName, IncommingConvert(record->exe));   // 0x1007fd28
    strcpy(sessionId, record->session);   // 0x1007fe14
    if (strlen(sessionId)) {   // 0x1007fe14
        startedWithSession = true;   // 0x101c0b15
        if (wcslen(eq_server_selected) && !wcslen(sisa_current_handle) && !wcslen(accountPassword))   // 0x1007fc28, 0x1022b714, 0x1022c96c
            noScreens = true;   // 0x101c0b14
    }

    if (!noScreens) {   // 0x101c0b14
        if (!initializeGameResources(useOwnWindow)) {   // 0x10058784
            cleanupGameResources(useOwnWindow);   // 0x10058784
            record->adapter = -1;
            return -2;
        }
        initializeCpuInfo();
        gfx_start(frontendWindow, directDraw, primarySurface);   // 0x101c06b4, 0x101c06ac, 0x101c06b0
        SetWindowLongA(frontendWindow, GWL_WNDPROC, (LONG)frontend_wndproc);   // 0x101c06b4
        if (wcslen(sisa_current_handle) && wcslen(accountPassword) || startedWithSession) {   // 0x1022b714, 0x1022c96c, 0x101c0b15
            clearBadServerAddress(eq_server_selected);   // 0x1007fc28
            showConnectingScreen();
            if (!startedWithSession) {   // 0x101c0b15; the bytes need the inner ifs: with signedIn = the answer they differ
                if (attemptLoginWithCredentials(sisa_current_handle, accountPassword, eq_server_selected))   // 0x1022b714, 0x1022c96c, 0x1007fc28
                    signedIn = true;
            } else {
                if (attemptLoginWithSession(sessionId))   // 0x1007fe14
                    signedIn = true;
            }
            endConnectingScreen();
        } else if (!displayLicenseAgreements()) {
            closeNetworkLibrary();
            cleanupGameResources(useOwnWindow);   // 0x10058784
            record->adapter = -1;
            return -1;
        }
        if (!signedIn) {
            displaySplashScreen(L"pauseAndPlaySplash1.bmp", eqText.strings[STATION_SPLASH1], eqText.strings[STATION_SPLASH2]);   // 0x1007ff60
            displaySplashScreen(L"verant.bmp", eqText.strings[VERANT_SPLASH1], eqText.strings[VERANT_SPLASH2]);   // 0x1007ff60
            playIntroVideo();
        }
        if (!loadSavedAdapter()) {
            showAdapterDialog();
            showLanguageDialog();
            displayOptionsScreens(false);
        }
        screen = signedIn ? SCREEN_NEWS_CHECK : SCREEN_START_MENU;
    } else {
        screen = SCREEN_SESSION;         // the switch below has no case for it: the loop goes round for ever
    }

    while (1) {   // the bytes need the test for SCREEN_PLAY inside the loop
        if (screen == SCREEN_PLAY)
            break;
        switch (screen) {
        case SCREEN_POLL:
            if (displayVoteScreen())
                screen = SCREEN_QUIT;
            else
                screen = returnScreen;   // 0x1005877e
            break;
        case SCREEN_LOGIN:
            screen = displayLoginScreen();
            break;
        case SCREEN_CHAT:
            screen = displayChatScreen(true);
            break;
        case SCREEN_ADMIN_CHAT:
            screen = displayChatScreen(false);
            break;
        case SCREEN_GUILDS:
            screen = displayGuildListScreen();
            break;
        case SCREEN_GUILD_FORM:
            screen = displayGuildFormScreen();
            break;
        case SCREEN_CHAT_HELP: {
            char name[0x20];            // each file has its own: with one name for all the bytes differ
            strcpy(name, getLocalizedFileName("chathelp.txt"));
            if (displayTextFileConnected(name, eqText.strings[SISATEXT_NOHELP], getLocalizedImageName(L"txhelp2.bmp"), 1))   // 0x1007ff60
                screen = SCREEN_QUIT;
            else
                screen = returnScreen;   // 0x1005877e
            break;
        }
        case SCREEN_NEWS:
            if (testServer) {   // 0x101e8598; the bytes need both halves in full
                char name[0x20];
                strcpy(name, getLocalizedFileName("testeqnews.txt"));
                if (displayTextFileConnected(name, eqText.strings[SISATEXT_NONEWS], getLocalizedImageName(L"txnews2.bmp"), 1))   // 0x1007ff60
                    screen = SCREEN_QUIT;
                else
                    screen = returnScreen;   // 0x1005877e
            } else {
                char name[0x20];
                strcpy(name, getLocalizedFileName("eqnews.txt"));
                if (displayTextFileConnected(name, eqText.strings[SISATEXT_NONEWS], getLocalizedImageName(L"txnews2.bmp"), 1))   // 0x1007ff60
                    screen = SCREEN_QUIT;
                else
                    screen = returnScreen;   // 0x1005877e
            }
            break;
        case SCREEN_LOGIN_HELP: {
            char name[0x20];
            strcpy(name, getLocalizedFileName("loghelp.txt"));
            if (displayTextFileConnected(name, eqText.strings[SISATEXT_NOHELP], getLocalizedImageName(L"txhelp2.bmp"), 1))   // 0x1007ff60
                screen = SCREEN_QUIT;
            else
                screen = SCREEN_LOGIN;
            break;
        }
        case SCREEN_NEWS_CHECK:
            if (checkAndDisplayNewsUpdates())
                screen = SCREEN_QUIT;
            else
                screen = SCREEN_SERVER_SELECT;
            break;
        case SCREEN_START_MENU:
            if (!GetEQClientIniFlag("Defaults", "VisitedLuclinOptions", "FALSE"))
                screen = SCREEN_OPTIONS;
            else
                screen = displayStartMenu();
            break;
        case SCREEN_ACCOUNT:
            screen = displayAccountMenu();
            break;
        case SCREEN_REGISTER_PERSON:
            screen = displayRegisterPersonScreen();
            break;
        case SCREEN_REGISTER_COMPUTER:
            screen = displayRegisterComputerScreen();
            break;
        case SCREEN_REGISTER_ACCOUNT:
            screen = displayRegisterAccountScreen();
            if (screen < 0) {   // after a key for Luclin: the graphics options first
                screen = -screen;
                displayOptionsScreens(false);
            }
            break;
        case SCREEN_BILLING:
        case SCREEN_EDIT_BILLING:
            screen = displayBillingScreen(SCREEN_BILLING);
            break;
        case SCREEN_CHANGE_ACCOUNT:
            screen = displayChangeAccountMenu();
            break;
        case SCREEN_CANCEL_ACCOUNT:
            screen = displayEndBillingScreen();
            break;
        case SCREEN_ACCOUNT_HISTORY:
            screen = displayAccountHistoryScreen();
            break;
        case SCREEN_BILLING_LEGENDS:
            screen = displayBillingScreen(SCREEN_BILLING_LEGENDS);
            break;
        case SCREEN_BILLING_EQ:
            screen = displayBillingScreen(SCREEN_BILLING_EQ);
            break;
        case SCREEN_SERVER_SELECT:
            screen = displayServerSelectionScreen();
            break;
        case SCREEN_CHARACTER_TRANSFER:
            screen = displayCharacterTransferScreen();
            break;
        case SCREEN_EXPANSION_KEY:
            screen = displayExpansionKeyScreen();
            break;
        case SCREEN_EXPANSIONS:
            screen = displayExpansionChoiceScreen();
            break;
        case SCREEN_KUNARK:
            screen = displayKunarkUpgradeScreen();
            break;
        case SCREEN_VELIOUS:
            screen = displayVeliousUpgradeScreen();
            break;
        case SCREEN_LUCLIN:
            screen = displayLuclinUpgradeScreen();
            if (screen < 0) {   // after a key for Luclin: the graphics options first
                displayOptionsScreens(true);
                screen = -screen;
            }
            break;
        case SCREEN_TRILOGY:
            screen = displayTrilogyUpgradeScreen();
            break;
        case SCREEN_CREDITS:
            displayCreditsScreen();
            screen = SCREEN_START_MENU;
            break;
        case SCREEN_OPTIONS:
            showAdapterDialog();
            showLanguageDialog();
            displayOptionsScreens(false);
            screen = SCREEN_START_MENU;
            break;
        case SCREEN_PIN_CHANGE:
            displayPINChangeScreen();
            screen = SCREEN_START_MENU;
            break;
        case SCREEN_NEXT_CODE:
            displayNextCodeScreen();
            screen = SCREEN_START_MENU;
            break;
        }
        if (screen == SCREEN_QUIT)
            break;
    }

    if (!noScreens) {   // 0x101c0b14
        SetWindowPos(frontendWindow, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOREDRAW);   // 0x101c06b4
        if (gameWindow)   // 0x101c06b8
            SetWindowPos(gameWindow, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOREDRAW);   // 0x101c06b8
        cleanupGameResources(useOwnWindow);   // 0x10058784
    }
    if (screen == SCREEN_PLAY) {
        strcpy(record->login, OutgoingConvert(wcslwr(sisa_station_id)));   // 0x1007fb28
        strcpy(record->currentHandle, OutgoingConvert(wcslwr(sisa_current_handle)));   // 0x1022b714
        strcpy(record->stationPassword, OutgoingConvert(sisa_eqpassword));   // 0x1022b73c
        strcpy(record->password, OutgoingConvert(accountPassword));   // 0x1022c96c
        strcpy(record->server, OutgoingConvert(eq_server_selected));   // 0x1007fc28
        strcpy(record->accountKey, OutgoingConvert(sisa_account_key));   // 0x1022b590
        record->adapter = chosenAdapter;   // 0x10067968
        return 0;
    }
    record->adapter = -1;
    return -1;
}
