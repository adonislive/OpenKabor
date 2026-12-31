// Registration.h -- messages of the registration, billing and server list screens (0x10030af0..0x10031422).
// The names are ours.
#ifndef REGISTRATION_H
#define REGISTRATION_H

#include "Comms.h"
#include "LocalizedText.h"

int __cdecl parseIntegerFromBuffer(wchar_t **at);
wchar_t * __cdecl extractNextLine(wchar_t **at);
void __cdecl freeRegStrings();
int __cdecl processRegistrationMessages();
void __cdecl trimAndEncodeSpaces(char *text);
bool __cdecl sendRegistration();
bool __cdecl sendBilling();
bool __cdecl sendCouponBilling();
void __cdecl requestCouponValue(const char *coupon);
void __cdecl sendEndBilling();
void __cdecl requestAccountHistory(int first, int count);
void __cdecl requestPlans();
void __cdecl requestRegistrationReport();
void __cdecl requestGameServerList(int count);
void __cdecl requestTransferServerList(int count);

#endif
