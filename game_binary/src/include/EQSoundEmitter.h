// EQSoundEmitter.h -- shared class header (EQSoundEmitter pass), shaped like EQMoneyList.h.
//
// The original source's EQSoundEmitter (Mac names: EQSoundEmitter.cpp, EQSoundEmitter::top, ~EQSoundEmitter).
// Intrusive linked list with static head EQSoundEmitter::top at 0x007f94c0. This client keeps only the list and
// the destructor: nothing creates one (the binary references top only in StopWorldDisplay, ~EQSoundEmitter and
// ~CEverQuest), so the list stays empty. Not the Miles SoundEmitter (SoundEmitter.h), which has a vtable at +0x00.
// sizeof unknown: no new and no ctor in our code, and nothing reads past +0x04.

#ifndef EQSOUNDEMITTER_H
#define EQSOUNDEMITTER_H

class EQSoundEmitter {
public:
    EQSoundEmitter* prev;           // +0x00  intrusive prev
    EQSoundEmitter* next;           // +0x04  intrusive next

    ~EQSoundEmitter();              // 0x00520f43  unlinks it from the list

    static EQSoundEmitter* top;     // 0x007f94c0  list head
};

#endif // EQSOUNDEMITTER_H
