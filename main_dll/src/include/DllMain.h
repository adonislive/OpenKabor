// DllMain.h -- starting and closing the DLL (0x100234a0..0x10025cb3). dll_main, new_dll_main and the texts in new_dll_main's trace
// ("Login", "EQ Passwd", "return_code", "sessionID" ...) are the DLL's own names; the other names are ours.
#ifndef DLLMAIN_H
#define DLLMAIN_H

#include "UI.h"
#include "Keyboard.h"
#include "DelayedMessage.h"
#include "Options.h"
#include "Screens.h"

extern DelayedMessage pcDelay;              // 0x101805a0 (the Mac client's name): the server's text while the player has to wait
extern IDirectDraw *directDraw;             // 0x101c06ac: DirectDraw
extern IDirectDrawSurface *primarySurface;  // 0x101c06b0: the screen
extern HWND frontendWindow;                 // 0x101c06b4: the DLL's own window

extern HRESULT directXResult;             // 0x1007fb70: what DirectInput or DirectDraw answered last
extern WNDCLASSA windowClass;             // 0x1007fc00: the class of the DLL's own window, "gifeclass"
extern DDSURFACEDESC primarySurfaceDesc;  // 0x1007fda8: what the screen's surface is made from
extern GUID *displayAdapterGuid;          // 0x101c070c: the display adapter for DirectDraw; nothing sets it, so it is always the default one

class PackFS;
// the pack files with the pictures and texts; the languages' packs may be missing
extern PackFS *eqfeart1Pack;            // 0x101c06c0: eqfeart1.pak
extern PackFS *eqfeart2Pack;            // 0x101c06c4: eqfeart2.pak
extern PackFS *eqfeart3Pack;            // 0x101c06c8: eqfeart3.pak
extern PackFS *eqfeart4Pack;            // 0x101c06cc: eqfeart4.pak
extern PackFS *eqfeart5Pack;            // 0x101c06d0: eqfeart5.pak
extern PackFS *eqfeart6Pack;            // 0x101c06d4: eqfeart6.pak
extern PackFS *eqfeart7Pack;            // 0x101c06d8: eqfeart7.pak
extern PackFS *eqfeart8Pack;            // 0x101c06dc: eqfeart8.pak
extern PackFS *eqfeart9Pack;            // 0x101c06e0: eqfeart9.pak
extern PackFS *eqfeart10Pack;           // 0x101c06e4: eqfeart10.pak
extern PackFS *eqfeart11Pack;           // 0x101c06e8: eqfeart11.pak; closed at the end, but nothing opens it
extern PackFS *eqfeartFrenchPack;       // 0x101c06ec: eqfeart_french.pak
extern PackFS *eqfeartGermanPack;       // 0x101c06f0: eqfeart_german.pak
extern PackFS *eqfeartJapanesePack;     // 0x101c06f4: eqfeart_japanese.pak
extern PackFS *eqfeartKoreanPack;       // 0x101c06f8: eqfeart_korean.pak
extern PackFS *eqfeartFrench2Pack;      // 0x101c06fc: eqfeart_french2.pak
extern PackFS *eqfeartGerman2Pack;      // 0x101c0700: eqfeart_german2.pak
extern PackFS *eqfeartJapanese2Pack;    // 0x101c0704: eqfeart_japanese2.pak
extern PackFS *eqfeartKorean2Pack;      // 0x101c0708: eqfeart_korean2.pak

// the start-up and exit code of the global objects (0x100234a0..0x1002355f) comes from DllMain_data.cpp

void __cdecl cleanupGraphicsAndWindow(bool destroyWindow);
void __cdecl cleanupGameResources(bool destroyWindow);
bool __cdecl alwaysTrue();
bool __cdecl initializeGameResources(bool createWindow);
void __cdecl clearBadServerAddress(wchar_t *address);

// The record eqgame.exe hands over and gets back, 0x9b8 bytes: it lies at 0x00807418 there and is cleared at the start. The Mac client
// calls it _EQLogin and fills the same offsets. eqgame.exe takes its values from its command line (/ticket:, /server:, /name:).
struct _EQLogin {
    GraphicsAdapters adapters;          // +0x000: the display adapters, "# devices" is their count
    HWND window;                        // +0x404: eqgame.exe's window
    int returnCode;                     // +0x408: 1 at the start, later what the game ended with; -1 and -2 have a text on the server list
    char login[0x80];                   // +0x40c: the station name
    char stationPassword[0x80];         // +0x48c: "EQ Passwd"
    char password[0x80];                // +0x50c
    char server[0x80];                  // +0x58c: the address of the chosen server
    char accountKey[0x80];              // +0x60c: goes from sisa_account_key to the game
    int adapter;                        // +0x68c: the display adapter chosen, -1 when the game is not to start
    char lastZone[0x20];                // +0x690: the zone the player was in last
    char currentHandle[0x20];           // +0x6b0: the account's name, sisa_current_handle
    char exe[0x20];                     // +0x6d0: the file name of eqgame.exe, or "test"
    char commandLine[0x1c0];            // +0x6f0: eqgame.exe's command line; this DLL doesn't read it
    char field_8b0[0x80];               // +0x8b0: not known: neither the DLL nor eqgame.exe uses it
    char session[0x40];                 // +0x930: "sessionID": the ticket
    char character[0x40];               // +0x970: the character to enter with; the DLL only passes it to logMessage, which does nothing
    int field_9b0;                      // +0x9b0: not known: neither the DLL nor eqgame.exe uses it
    int timeLeft;                       // +0x9b4: eqgame.exe opens its window for the time left when this is over 0; the DLL doesn't touch it
};
extern int dllModule;                   // 0x101c0b10: the DLL's own module handle, from eqgame.exe
extern bool noScreens;                  // 0x101c0b14: started with a session and a server but no name and password: no window and no screen is made
extern bool startedWithSession;         // 0x101c0b15: started with a session
extern _EQLogin *eqLogin;               // 0x1007fb6c: the record eqgame.exe handed over
extern HWND gameWindow;                 // 0x101c06b8: eqgame.exe's window
extern char sessionId[];                // 0x1007fe14: the session that eqgame.exe handed over (/ticket: on its command line)
extern bool useOwnWindow;               // 0x10058784: make a window for the DLL at the start and destroy it at the end; nothing changes it

// the exported entries; eqgame.exe calls new_dll_main, and dll_main only when that is missing. module is the DLL's own handle, size
// that of the record. 0: the game can start; -1: the player left; -2: the record has the wrong size
extern "C" int __cdecl dll_main(int module, _EQLogin *record);
extern "C" int __cdecl new_dll_main(int module, _EQLogin *record, int size);

#endif
