// COMPILE_FLAGS: /O2
// DllMain: the zero-filled variables from 0x1007fb28 to 0x101c0b15. The section names give them their addresses. "= 0" would put a variable
// elsewhere, unless data_seg names the same section too; then VC6 also keeps the variables in the order of the lines, which it does not do otherwise.
// Variables that share one 4-byte word need that order, so they have both. What the variables are for: the modules' headers.
#include <wchar.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "DllMain.h"
#include "Comms.h"
#include "News.h"
#include "Account.h"
#include "Errors.h"
#include "FilePath.h"
#include "LocalizedText.h"
#include "PackFS.h"
#include "Fonts.h"
#include "Text.h"

#pragma bss_seg(".datz$1007fb28")
wchar_t sisa_station_id[0x22];          // 0x1007fb28 (the Mac client's name): the station id, from the answer to the login; goes on to the game
#pragma bss_seg(".datz$1007fb6c")
_EQLogin *eqLogin;                      // 0x1007fb6c (our name): the record eqgame.exe handed over
#pragma bss_seg(".datz$1007fb70")
HRESULT directXResult;                  // 0x1007fb70 (our name): what DirectInput or DirectDraw answered last
#pragma bss_seg(".datz$1007fb74")
char g_0x1007fb74[0x8c];                // 0x1007fb74: no code uses it
#pragma bss_seg(".datz$1007fc00")
WNDCLASSA windowClass;                  // 0x1007fc00 (our name): the class of the DLL's own window, "gifeclass"
#pragma bss_seg(".datz$1007fc28")
wchar_t eq_server_selected[0x80];       // 0x1007fc28 (the Mac client's name): the address of the server to play on
#pragma bss_seg(".datz$1007fd28")
wchar_t exeName[0x40];                  // 0x1007fd28 (our name): the file name of eqgame.exe, which hands it over; with "test" in it: the test server
#pragma bss_seg(".datz$1007fda8")
DDSURFACEDESC primarySurfaceDesc;       // 0x1007fda8 (our name): what the screen's surface is made from
#pragma bss_seg(".datz$1007fe14")
char sessionId[0x44];                   // 0x1007fe14 (our name): the session that eqgame.exe handed over (/ticket: on its command line)
#pragma bss_seg(".datz$101c05ac")
char g_0x101c05ac[0x100];               // 0x101c05ac: no code uses it
#pragma bss_seg(".datz$101c06ac")
IDirectDraw *directDraw;                // 0x101c06ac (our name): DirectDraw
#pragma bss_seg(".datz$101c06b0")
IDirectDrawSurface *primarySurface;     // 0x101c06b0 (our name): the screen
#pragma bss_seg(".datz$101c06b4")
HWND frontendWindow;                    // 0x101c06b4 (our name): the DLL's own window
#pragma bss_seg(".datz$101c06b8")
HWND gameWindow;                        // 0x101c06b8 (our name): eqgame.exe's window
#pragma bss_seg(".datz$101c06bc")
bool editingRegistration;               // 0x101c06bc (our name): an account that exists is being changed (EDIT REGISTRATION): the forms' checks are left out
#pragma bss_seg(".datz$101c06c0")
PackFS *eqfeart1Pack;                   // 0x101c06c0 (our name): eqfeart1.pak
#pragma bss_seg(".datz$101c06c4")
PackFS *eqfeart2Pack;                   // 0x101c06c4 (our name): eqfeart2.pak
#pragma bss_seg(".datz$101c06c8")
PackFS *eqfeart3Pack;                   // 0x101c06c8 (our name): eqfeart3.pak
#pragma bss_seg(".datz$101c06cc")
PackFS *eqfeart4Pack;                   // 0x101c06cc (our name): eqfeart4.pak
#pragma bss_seg(".datz$101c06d0")
PackFS *eqfeart5Pack;                   // 0x101c06d0 (our name): eqfeart5.pak
#pragma bss_seg(".datz$101c06d4")
PackFS *eqfeart6Pack;                   // 0x101c06d4 (our name): eqfeart6.pak
#pragma bss_seg(".datz$101c06d8")
PackFS *eqfeart7Pack;                   // 0x101c06d8 (our name): eqfeart7.pak
#pragma bss_seg(".datz$101c06dc")
PackFS *eqfeart8Pack;                   // 0x101c06dc (our name): eqfeart8.pak
#pragma bss_seg(".datz$101c06e0")
PackFS *eqfeart9Pack;                   // 0x101c06e0 (our name): eqfeart9.pak
#pragma bss_seg(".datz$101c06e4")
PackFS *eqfeart10Pack;                  // 0x101c06e4 (our name): eqfeart10.pak
#pragma bss_seg(".datz$101c06e8")
PackFS *eqfeart11Pack;                  // 0x101c06e8 (our name): eqfeart11.pak; closed at the end, but nothing opens it
#pragma bss_seg(".datz$101c06ec")
PackFS *eqfeartFrenchPack;              // 0x101c06ec (our name): eqfeart_french.pak
#pragma bss_seg(".datz$101c06f0")
PackFS *eqfeartGermanPack;              // 0x101c06f0 (our name): eqfeart_german.pak
#pragma bss_seg(".datz$101c06f4")
PackFS *eqfeartJapanesePack;            // 0x101c06f4 (our name): eqfeart_japanese.pak
#pragma bss_seg(".datz$101c06f8")
PackFS *eqfeartKoreanPack;              // 0x101c06f8 (our name): eqfeart_korean.pak
#pragma bss_seg(".datz$101c06fc")
PackFS *eqfeartFrench2Pack;             // 0x101c06fc (our name): eqfeart_french2.pak
#pragma bss_seg(".datz$101c0700")
PackFS *eqfeartGerman2Pack;             // 0x101c0700 (our name): eqfeart_german2.pak
#pragma bss_seg(".datz$101c0704")
PackFS *eqfeartJapanese2Pack;           // 0x101c0704 (our name): eqfeart_japanese2.pak
#pragma bss_seg(".datz$101c0708")
PackFS *eqfeartKorean2Pack;             // 0x101c0708 (our name): eqfeart_korean2.pak
#pragma bss_seg(".datz$101c070c")
GUID *displayAdapterGuid;               // 0x101c070c (our name): the display adapter for DirectDraw; nothing sets it, so it is always the default one
#pragma bss_seg(".datz$101c0710")
wchar_t fatalErrorText[0x200];          // 0x101c0710 (our name): why the DLL must stop; cleanupGameResources shows it
#pragma bss_seg(".datz$101c0b10")
int dllModule;                          // 0x101c0b10 (our name): the DLL's own module handle, from eqgame.exe
#pragma bss_seg(".datz$101c0b14")
#pragma data_seg(".datz$101c0b14")
bool noScreens = 0;                     // 0x101c0b14 (our name): started with a session and a server but no name and password: no window and no screen is made
bool startedWithSession = 0;            // 0x101c0b15 (our name): started with a session
#pragma data_seg()
#pragma bss_seg()
