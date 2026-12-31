#include <string.h>  // memset (the real C runtime header)
// 0x004d482a EqSoundManager::EqSoundManager (monster ctor, __EH_prolog SEH, this=ESI)
// 5x (member = new ThrowingClass(args)) -> EH states 0..4 + __EH_prolog frame



#include "EqSoundManager.h"
#include "EmitterManager.h"
#include "MusicManager.h"
#include "Mp3Manager.h"


struct FilePath {               // 8, passed by value
    int a, b;
    FilePath(const char* strAddr);      // 0x004d5659 (the definer's const char* parameter)
    FilePath(const FilePath& o);    // copy ctor -> forces in-place construct-as-arg
    ~FilePath() {}                  // inline empty dtor
};

struct PackFS {
    char addFileSystem(FilePath p);  // 0x00564f60 (the definer's declaration: ?addFileSystem@PackFS@@QAEDUFilePath@@@Z)
    PackFS();                       // 0x00564f30 the ctor (the same 1-byte size)
};


#include "SoundManager.h"
EqSoundManager::EqSoundManager(char p1, char p2, int p3)   // 0x004d482a
{
    int zero = 0;

    Mp3Mgr     = (Mp3Manager*)zero;
    MusicMgr   = (MusicManager*)zero;
    EmitterMgr = (EmitterManager*)zero;
    Disabled = p1;

    if (p1 == 0) {
        SoundManager* ss = new SoundManager(6, 6, 1, p2 ? 0xac44 : 0x5622, 0x10, 1, (SpeakerType)p3);   // 0x0054e6ee
        SoundMgr = ss;
        ss->AddPool((InstanceType)0, 1, 1); // 0x0054e98c
        SoundMgr->AddPool((InstanceType)1, 1, 2); // 0x0054e98c
        SoundMgr->AddPool((InstanceType)1, 2, 4); // 0x0054e98c

        MusicMgr   = new MusicManager();
        EmitterMgr = new EmitterManager(SoundMgr);
        Mp3Mgr     = new Mp3Manager(SoundMgr, MusicMgr);   // 0x00550090

        NextMusicId = 0x10;
        memset(ZoneName, zero, sizeof(ZoneName));  // 0x005c6810
        memset(Waves, zero, sizeof(Waves));  // 0x005c6810
        EffectsLevel = 1.0f;
        SoundVolume = 1.0f;
        EmitterCount = zero;
        ZoneMidiAsset = (SoundAsset*)zero;
        RainEmitter = (SoundEmitter*)zero;
        WindEmitter = (SoundEmitter*)zero;
        Raining = 0;
        Windy = 0;
        Indoors = 0;
        EnvState = zero;
        TimeOfDay = zero;
        EnvHigh = 2;
        EnvLow = 0xc;
        EnvOutside = 0x13;

        PackFiles = new PackFS();

        PackFiles->addFileSystem(FilePath("snd1.pfs"));   // 0x00564f60; 0x00608ba8
        PackFiles->addFileSystem(FilePath("snd2.pfs"));   // 0x00564f60; 0x00608b9c
        PackFiles->addFileSystem(FilePath("snd3.pfs"));   // 0x00564f60; 0x00608b90
        PackFiles->addFileSystem(FilePath("snd4.pfs"));   // 0x00564f60; 0x00608b84
        PackFiles->addFileSystem(FilePath("snd5.pfs"));   // 0x00564f60; 0x00608b78
        PackFiles->addFileSystem(FilePath("snd6.pfs"));   // 0x00564f60; 0x00608b6c
        PackFiles->addFileSystem(FilePath("snd7.pfs"));   // 0x00564f60; 0x00608b60
        PackFiles->addFileSystem(FilePath("snd8.pfs"));   // 0x00564f60; 0x00608b54
        PackFiles->addFileSystem(FilePath("snd9.pfs"));   // 0x00564f60; 0x00608b48
        PackFiles->addFileSystem(FilePath("snd10.pfs"));   // 0x00564f60; 0x00608b3c
        PackFiles->addFileSystem(FilePath("snd11.pfs"));   // 0x00564f60; 0x00608b30
        PackFiles->addFileSystem(FilePath("snd12.pfs"));   // 0x00564f60; 0x00608b24
        PackFiles->addFileSystem(FilePath("snd13.pfs"));   // 0x00564f60; 0x00608b18
        PackFiles->addFileSystem(FilePath("snd14.pfs"));   // 0x00564f60; 0x00608b0c

        OldMp3Init(); // 0x004d631a
        LoadGlobalMusic(); // 0x004d5253
        LoadGlobalWaves(); // 0x004d505a
        LoadGlobalEmitters(); // 0x004d4ebf
    }
}
