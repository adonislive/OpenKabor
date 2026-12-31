#include "CEverQuest.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
// ===== REFERENCE IMAGE OVERRIDE =====
// This function was verified byte-exact against
//   
//   md5 407c65c30fa4e1791d8fbebb8422d5f3
// NOT against TAKPv22\eqgame.exe. Every byte was compared and
// nothing was masked; 5 byte(s) in this range are post-link hand
// edits in v22 and are not compiler output:
//   0x0054ca92  v22=2c  reference=30
//   0x0054cab0  v22=e8  reference=ea
//   0x0054cab5  v22=c3  reference=c2
//   0x0054cac8  v22=2c  reference=30
//   0x0054cacd  v22=c8  reference=c4
// Evidence: 
// Table: tools/ref_image.py (audit: py -3 tools/ref_image.py)
// ====================================
// 0x0054c9ac WorldAuthenticate

#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"   // g_test_server

extern "C" char g_0x007984a4[];   // sessionKey
extern "C" char g_0x007983a4[];   // password
extern "C" char g_0x00798324[];   // username
extern "C" char g_0x0062ffe0[];   // EmptyStringValue

int __cdecl net_connect(struct connection_t** connection, char* host, int port);   // net_connect -- the definer's C++ declaration; 0x0054cfb3
int __cdecl fdebug(const char* fmt, ...);   // fdebug -- the definer's C++ declaration; 0x00564b10
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
struct LoginMsg;
extern "C" void FillInLogin(LoginMsg*, char*, char*, char*); // 0x004ef72a
extern "C" int send_message(int*, int, char*, int, int);  // 0x0054e51a; send_message
int __cdecl wait_message(void);   // definer's C++ declaration; 0x0054cea7
void __cdecl net_shutdown(struct connection_t* conn);   // net_shutdown -- the definer's C++ declaration; 0x0054d0d8
extern "C" int showErrorDialog(int, int, char*, char*); // 0x0049eb7f; showErrorDialog
// msg_arrival_get_data 0x00561580 (rdplib.h)
struct connection_t;
int __cdecl HandleEncryptClient(char* data, connection_t* conn);   // the definer's C++ declaration; 0x004eefd6
int __cdecl msg_pq_update(Petition* petition);   // msg_pq_update -- the definer's C++ declaration; 0x004dce71
// fast_free 0x005613b0 (rdplib.h)
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, char*, char*, unsigned int);  // 0x005e3284 MessageBoxA
extern int g_0x006ec740; // best guess: pk_server_ptr
extern int g_0x00763ba8; // best guess: g_zoneRestrictionFlag
extern "C" int g_0x00798524;  // port/version
extern "C" int g_0x00798528;  // InWorldBool
extern int g_0x00799758; // best guess: g_zoneGravityOverride
extern int g_0x0079975c; // best guess: g_zoneWeatherType
extern int g_0x00799764; // best guess: null_00000000h_00799764
extern int g_0x00799768; // best guess: null_00000000h_00799768
extern int g_0x0079976c; // best guess: null_00000000h_0079976c
extern char g_0x00807e08; // headless flag

#include "Packets.h"   // LoginMsg 0x1858, loginKey 0x40FD (out)

struct Locals {   // the frame order; 0x1858 is built in loginInfoBuffer, 0x40FD across usernameBuffer .. sessionKeyBuffer (see the sends)
    char usernameBuffer[64];
    char passwordBuffer[32];
    char sessionKeyBuffer[292];
    char errorTitleBuffer[128];
    char errorDetailBuffer[128];   // TAKPv0.1 form (v22 / EQMule: 124)
    char loginInfoBuffer[196];   // TAKPv0.1 form: SOE packet 0x1858 is 196 bytes (v22 / EQMule: 200)
};

int WorldAuthenticate(struct HWND__* hwnd, struct HINSTANCE__* showErrorDialogs)   // 0x0054c9ac
{
    int zero = 0;
    Locals L;
    volatile int authenticationSuccessful;
    char connectionFailed;
    int connectionHandle;

    int connectResult;
    unsigned int len;
    int message_ptr;
    int messageData;
    int code;

    connectionHandle = zero;
    authenticationSuccessful = zero;

    while (true) {
        if (g_0x00798528 == zero) {
            if (g_0x00807e08 == 0) {
                g_0x00798528 = 1;
                g_pEverQuest->AbortRequested = 1;
                return 0;
            }
            g_0x00798528 = 1;
            g_pEverQuest->AbortRequested = 1;
            fdebug("*** WorldAuthenticate.  Checkpoint 3...\n");   // 0x00564b10; 0x0061a4c8
            return 0;
        }
        connectionFailed = (char)zero;
        connectResult = ((int (__cdecl*)(int*, char*, short))net_connect)(&connectionHandle, g_ServerHost, (short)g_0x00798524);   // 0x00798424; 0x0054cfb3 (called in this file's own form)
        if (connectResult != zero) {
            fdebug("*** WorldAuthenticate.  Error %ld (0x%08x) connecting to %s:%d\n", connectResult, connectResult, g_ServerHost, g_0x00798524);   // 0x00564b10; 0x00798424; 0x0061a900
            EQTRACE("* * ERROR: result != URESULT_OK\n");   // 0x00402314; 0x0061a8dc
            if (g_0x00807e08 != 0) {
                g_pEverQuest->AbortRequested = 1;
                fdebug("*** ERROR: WorldAuthenticate has failed after attempting to connect.\n");   // 0x00564b10; 0x0061a480
                return 0;
            }
            g_0x00798528 = zero;
            continue;
        }
        len = strlen(g_0x007984a4);  // 0x005c69d0
        if (len < 0x19) {
            len = strlen(g_0x007983a4);  // 0x005c69d0
            if (len < 4) {
                if (g_0x00807e08 == 0)
                    MessageBoxA(zero, "Passwords must be at least 4 characters long.", "EverQuest", 0x40000); // 0x005e3284; 0x0061a8ac; 0x0060c7ac
                g_0x00798528 = zero;
                fdebug("*** ERROR: Password entered was less than four characters. ldialog.laccount < 25\n");   // 0x00564b10; 0x0061a858
                g_pEverQuest->AbortRequested = 1;
                continue;
            }
            LoginMsg& login = *(LoginMsg*)L.loginInfoBuffer;   // message 0x1858: the account name and password
            FillInLogin(&login, g_0x00798324, g_0x007983a4, g_0x0062ffe0);   // 0x004ef72a
            login.zone_server = (unsigned char)g_ZoneServer;   // 0x00799776
            login.port = (char)zero;
            login.version = 0xc2;
            fdebug("WorldAuthenticate.  sending on conn 0x%08x...\n", connectionHandle);   // 0x00564b10; 0x0061a828
            send_message(&connectionHandle, OP_SendLoginInfo, (char*)&login, sizeof(login), 1);   // 0x0054e51a
            if (connectionHandle == zero)
                fdebug("*** ERROR: WorldAuthenticate.  My message send failed.  My connection is now NULL...\n");   // 0x00564b10; 0x0061a7d0
        } else {
            len = strlen(g_0x007983a4);  // 0x005c69d0
            if (len < 4) {
                if (g_0x00807e08 == 0)
                    MessageBoxA(zero, "Passwords must be at least 4 characters long.", "EverQuest", 0x40000); // 0x005e3284; 0x0061a8ac; 0x0060c7ac
                g_0x00798528 = zero;
                fdebug("*** ERROR: Password entered was less than four characters.ldialog.laccount > 25\n");   // 0x00564b10; 0x0061a77c
                g_pEverQuest->AbortRequested = 1;
                continue;
            }
            loginKey& key = *(loginKey*)L.usernameBuffer;   // message 0x40FD: the account name, password and session key
            strcpy(key.name, g_0x00798324);  // 0x005c63c0
            strcpy(key.pword, g_0x007983a4);  // 0x005c63c0
            strcpy(key.keycode, g_0x007984a4);  // 0x005c63c0
            fdebug("WorldAuthenticate.  Sending to the worldserver...\n");   // 0x00564b10; 0x0061a748
            send_message(&connectionHandle, OP_WorldAuthenticate, (char*)&key, sizeof(key), 1);   // 0x0054e51a
            if (connectionHandle == zero)
                fdebug("*** ERROR: WorldAuthenticate.  My keycode send failed.  My connection is now NULL...\n");   // 0x00564b10; 0x0061a6f0
        }

        while (1) {
            if (connectionFailed != (char)zero)
                break;
            message_ptr = wait_message();   // 0x0054cea7
            if (message_ptr == zero) {
                if (connectionHandle != zero) {
                    ((int (__cdecl*)(int))net_shutdown)(connectionHandle);   // 0x0054d0d8 (called in this file's own form)
                    connectionHandle = zero;
                }
                if (g_0x00807e08 == 0) {
                    strcpy(L.errorTitleBuffer, "Can't Connect to Server");  // 0x005c63c0; 0x0061a6d8
                    strcpy(L.errorDetailBuffer, "Try Again Later.  Cause May Be: \n\n1> Server Down  \n2> Your Internet Connection Down  \n3> Firewall/Network Problem Exists");  // 0x005c63c0; 0x0061a65c
                    showErrorDialog((int)showErrorDialogs, (int)hwnd, L.errorTitleBuffer, L.errorDetailBuffer);   // 0x0049eb7f
                }
                connectionFailed = 1;
                fdebug("*** ERROR: WorldAuthenticate.  My message arrival was NULL, the net has been shutdown...\n");   // 0x00564b10; 0x0061a600
                if ((int)hwnd == zero) {
                    g_pEverQuest->AbortRequested = 1;
                    fdebug("*** ERROR: WorldAuthenticate. world isn't there...\n");   // 0x00564b10; 0x0061a44c
                    return 0;
                }
                g_0x00798528 = zero;
            } else {
                messageData = (int)msg_arrival_get_data((msg_arrival_t*)message_ptr) + 2;   // 0x00561580
                fdebug("WorldAuthenticate.  I got a message of type %x...\n", *(unsigned short*)msg_arrival_get_data((msg_arrival_t*)message_ptr));   // 0x00564b10; 0x0061a5cc; 0x00561580 msg_arrival_get_data
                code = *(unsigned short*)msg_arrival_get_data((msg_arrival_t*)message_ptr);   // 0x00561580
                switch (code) {
                case 0x41e5:
                    ((void (__cdecl*)(int, int))HandleEncryptClient)(messageData, connectionHandle);   // 0x004eefd6 (called in this file's own form)
                case 0x1007:
                    authenticationSuccessful = 1;
                    fdebug("WorldAuthenticate.  Access granted.\n");   // 0x00564b10; 0x0061a56c
                    break;
                case 0x41c3:
                    {
                        rpServer* rules = (rpServer*)messageData;   // message 0x41C3: the server's rules (HandleWorldMessage reads the same)
                        int pkActive = rules->pk_active;
                        g_0x006ec740 = pkActive;
                        int rpActive = rules->rp_active;
                        g_0x00763ba8 = rpActive;
                        g_0x00799758 = pkActive;
                        g_0x0079975c = rpActive;
                        g_AutoIdentify = rules->AutoIdentify;   // 0x00799764
                        g_NameGen = rules->NameGen;   // 0x00799768
                        g_Gibberish = rules->Gibberish;   // 0x0079976c
                        g_test_server = rules->test_server;
                    }
                    break;
                case 0x400f:
                    fdebug("WorldAuthenticate.  P Update\n");   // 0x00564b10; 0x0061a54c
                    msg_pq_update((Petition*)messageData);   // 0x004dce71
                    break;
                case 0x1005:
                    ((int (__cdecl*)(int))net_shutdown)(connectionHandle);   // 0x0054d0d8 (called in this file's own form)
                    connectionHandle = zero;
                    if (g_0x00807e08 == 0)
                        MessageBoxA(zero, "Invalid Login or Password", "EverQuest", 0x40000); // 0x005e3284; 0x0061a530; 0x0060c7ac
                    g_0x00798528 = zero;
                    connectionFailed = 1;
                    fdebug("*** ERROR: WorldAuthenticate.  Worldserver rejected me...\n");   // 0x00564b10; 0x0061a4f4
                    break;
                case 0x41ed:
                    ((int (__cdecl*)(int))net_shutdown)(connectionHandle);   // 0x0054d0d8 (called in this file's own form)
                    g_pEverQuest->AbortRequested = 2;
                    return 0;
                default:
                    fdebug("*** ERROR: WorldAuthenticate.  \?\?\? UNKNOWN MESSAGE \n");   // 0x00564b10; 0x0061a594
                    break;
                }
                fast_free((void*)(message_ptr));
            }
            if (authenticationSuccessful != zero)
                break;
        }

        if (authenticationSuccessful != zero) {
            if (connectionHandle != zero && authenticationSuccessful == zero) {
                fdebug("*** ERROR: WorldAuthenticate.  This connection failed its authentication\n");   // 0x00564b10; 0x0061a400
                ((int (__cdecl*)(int))net_shutdown)(connectionHandle);   // 0x0054d0d8 (called in this file's own form)
                connectionHandle = zero;
            }
            return connectionHandle;
        }
    }
}
