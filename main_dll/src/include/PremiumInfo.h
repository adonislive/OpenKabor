// PremiumInfo.h -- the account's standing for Legends, the server with a fee of its own ("premium" in the names of the texts). The message
// SISAMSG_REQUEST_PREMIUM_INFO brings it (0x1002d360, 0x10030de0); the login screen (0x100226b0) and the billing screen (0x100188c0) use it.
// The names are ours.
#ifndef PREMIUMINFO_H
#define PREMIUMINFO_H

// PremiumInfo.status, by the text that the billing screen shows for it
#define PREMIUMSTATUS_NOT_LISTED 0      // PREMIUM_WAITING_LIST_INFO: has to go on the waiting list first
#define PREMIUMSTATUS_INVITED 1         // no text, the screen opens; the login screen asks whether to buy, ON_PREMIUM_WAITING_LIST
#define PREMIUMSTATUS_NOT_READY 2       // PREMIUM_BILLING_NOT_READY; no message sets it
#define PREMIUMSTATUS_IN_LINE 3         // PREMIUM_BILLING_ALREADY_IN_LINE: waits for a place
#define PREMIUMSTATUS_NOT_ACTIVE 4      // PREMIUM_BILLING_REQUIRES_ACTIVE_ACCOUNT; no message sets it
#define PREMIUMSTATUS_UNFINISHED 5      // PREMIUM_FINISH_SIGNUP: has begun to sign up
#define PREMIUMSTATUS_START_OVER 6      // PREMIUM_START_SIGNUP_OVER
#define PREMIUMSTATUS_ALLOWED 7         // no text, the screen opens

struct PremiumInfo {                    // 0x0c bytes
    PremiumInfo() : status(PREMIUMSTATUS_NOT_LISTED), daysLeft(-1), checkStatus(true), received(false) {}

    int status;                         // +0x00: PREMIUMSTATUS_...
    int daysLeft;                       // +0x04: days until the account goes off the waiting list
    bool checkStatus;                   // +0x08: false: the billing screen opens whatever the status is
    bool received;                      // +0x09: the message has come
};

extern PremiumInfo premiumInfo;         // 0x10294168: the account's standing for Legends, from SISAMSG_REQUEST_PREMIUM_INFO

#endif