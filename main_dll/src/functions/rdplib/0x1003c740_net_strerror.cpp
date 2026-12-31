#include <stdio.h>
#include "rdplib.h"

// 0x1003c740 net_strerror (the Mac client's name) -- a Winsock error's name, or its number when it has none here; that stands in net_error_string
// until the next call
char* __cdecl net_strerror(unsigned int errorCode)
{
    char* result = net_error_string;   // 0x102a5ce8
    switch (errorCode) {
    case WSAEINTR: result = "WSAEINTR"; break;   // 10004, the text at 0x1005add8
    case WSAEBADF: result = "WSAEBADF"; break;   // 10009, the text at 0x1005adcc
    case WSAEACCES: result = "WSAEACCES"; break;   // 10013, the text at 0x1005adc0
    case WSAEFAULT: result = "WSAEFAULT"; break;   // 10014, the text at 0x1005adb4
    case WSAEINVAL: result = "WSAEINVAL"; break;   // 10022, the text at 0x1005ada8
    case WSAEMFILE: result = "WSAEMFILE"; break;   // 10024, the text at 0x1005ad9c
    case WSAEWOULDBLOCK: result = "WSAEWOULDBLOCK"; break;   // 10035, the text at 0x1005ad8c
    case WSAEINPROGRESS: result = "WSAEINPROGRESS"; break;   // 10036, the text at 0x1005ad7c
    case WSAEALREADY: result = "WSAEALREADY"; break;   // 10037, the text at 0x1005ad70
    case WSAEDESTADDRREQ: result = "WSAEDESTADDRREQ"; break;   // 10039, the text at 0x1005ad60
    case WSAEMSGSIZE: result = "WSAEMSGSIZE"; break;   // 10040, the text at 0x1005ad54
    case WSAEPROTOTYPE: result = "WSAEPROTOTYPE"; break;   // 10041, the text at 0x1005ad44
    case WSAENOPROTOOPT: result = "WSAENOPROTOOPT"; break;   // 10042, the text at 0x1005ad34
    case WSAEPROTONOSUPPORT: result = "WSAEPROTONOSUPPORT"; break;   // 10043, the text at 0x1005ad20
    case WSAESOCKTNOSUPPORT: result = "WSAESOCKTNOSUPPORT"; break;   // 10044, the text at 0x1005ad0c
    case WSAEOPNOTSUPP: result = "WSAEOPNOTSUPP"; break;   // 10045, the text at 0x1005acfc
    case WSAEPFNOSUPPORT: result = "WSAEPFNOSUPPORT"; break;   // 10046, the text at 0x1005acec
    case WSAEAFNOSUPPORT: result = "WSAEAFNOSUPPORT"; break;   // 10047, the text at 0x1005acdc
    case WSAEADDRINUSE: result = "WSAEADDRINUSE"; break;   // 10048, the text at 0x1005accc
    case WSAEADDRNOTAVAIL: result = "WSAEADDRNOTAVAIL"; break;   // 10049, the text at 0x1005acb8
    case WSAENETDOWN: result = "WSAENETDOWN"; break;   // 10050, the text at 0x1005acac
    case WSAENETUNREACH: result = "WSAENETUNREACH"; break;   // 10051, the text at 0x1005ac9c
    case WSAENETRESET: result = "WSAENETRESET"; break;   // 10052, the text at 0x1005ac8c
    case WSAECONNABORTED: result = "WSAECONNABORTED"; break;   // 10053, the text at 0x1005ac7c
    case WSAECONNRESET: result = "WSAECONNRESET"; break;   // 10054, the text at 0x1005ac6c
    case WSAEISCONN: result = "WSAEISCONN"; break;   // 10056, the text at 0x1005ac60
    case WSAENOTCONN: result = "WSAENOTCONN"; break;   // 10057, the text at 0x1005ac54
    case WSAESHUTDOWN: result = "WSAESHUTDOWN"; break;   // 10058, the text at 0x1005ac44
    case WSAETOOMANYREFS: result = "WSAETOOMANYREFS"; break;   // 10059, the text at 0x1005ac34
    case WSAETIMEDOUT: result = "WSAETIMEDOUT"; break;   // 10060, the text at 0x1005ac24
    case WSAECONNREFUSED: result = "WSAECONNREFUSED"; break;   // 10061, the text at 0x1005ac14
    case WSAELOOP: result = "WSAELOOP"; break;   // 10062, the text at 0x1005ac08
    case WSAENAMETOOLONG: result = "WSAENAMETOOLONG"; break;   // 10063, the text at 0x1005abf8
    case WSAEHOSTDOWN: result = "WSAEHOSTDOWN"; break;   // 10064, the text at 0x1005abe8
    case WSAEHOSTUNREACH: result = "WSAEHOSTUNREACH"; break;   // 10065, the text at 0x1005abd8
    case WSAENOTEMPTY: result = "WSAENOTEMPTY"; break;   // 10066, the text at 0x1005abc8
    case WSAEPROCLIM: result = "WSAEPROCLIM"; break;   // 10067, the text at 0x1005abbc
    case WSAEUSERS: result = "WSAEUSERS"; break;   // 10068, the text at 0x1005abb0
    case WSAEDQUOT: result = "WSAEDQUOT"; break;   // 10069, the text at 0x1005aba4
    case WSAESTALE: result = "WSAESTALE"; break;   // 10070, the text at 0x1005ab98
    case WSAEREMOTE: result = "WSAEREMOTE"; break;   // 10071, the text at 0x1005ab8c
    case WSASYSNOTREADY: result = "WSASYSNOTREADY"; break;   // 10091, the text at 0x1005ab7c
    case WSAVERNOTSUPPORTED: result = "WSAVERNOTSUPPORTED"; break;   // 10092, the text at 0x1005ab68
    case WSANOTINITIALISED: result = "WSANOTINITIALISED"; break;   // 10093, the text at 0x1005ab54
    case WSAEDISCON: result = "WSAEDISCON"; break;   // 10101, the text at 0x1005ab48
    case WSAHOST_NOT_FOUND: result = "WSAHOST_NOT_FOUND"; break;   // 11001, the text at 0x1005ab34
    case WSATRY_AGAIN: result = "WSATRY_AGAIN"; break;   // 11002, the text at 0x1005ab24
    case WSANO_RECOVERY: result = "WSANO_RECOVERY"; break;   // 11003, the text at 0x1005ab14
    case WSANO_DATA: result = "WSANO_DATA"; break;   // 11004, the text at 0x1005ab08
    default:
        sprintf(net_error_string, "%u", errorCode);   // 0x102a5ce8
        break;
    }
    return result;
}
