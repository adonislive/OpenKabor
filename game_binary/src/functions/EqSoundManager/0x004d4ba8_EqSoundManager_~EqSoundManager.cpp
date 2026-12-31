// 0x004d4ba8 EqSoundManager::~EqSoundManager
// COMPILE_FLAGS: /O1 /GX
// 14x removeFileSystem(FilePath byval) = compareObjects idiom (0x004b4bc8)



#include "EqSoundManager.h"

// FilePath: 8-byte class with declared ctor + copy ctor + empty inline dtor,
// passed by value to thiscall removeFileSystem (= compareObjects pattern)
struct FilePath {   // the class 0x004d5659 defines (FilePath(const char*)); struct, as the PackFS::removeFileSystem parameter is mangled
    int f0;
    int f1;
    FilePath(const char* path);          // 0x004d5659
    FilePath(const FilePath &o);       // copy ctor (elided)
    ~FilePath() {}                       // empty dtor -> temp tracking, no SEH frame
};

struct FilePath;   // 0x00565510 definer's parameter type
struct PackFS {   // definer's declaration (0x00565510_PackFS_removeFileSystem.cpp: ?removeFileSystem@PackFS@@QAEXUFilePath@@@Z)
    void removeFileSystem(FilePath path);   // 0x00565510
};
#include "Mp3Manager.h"
#include "SoundObject.h"
#include "MusicManager.h"
#include "SoundAsset.h"
#include "EmitterManager.h"
#include "SoundEmitter.h"
#include "SoundManager.h"
EqSoundManager::~EqSoundManager()   // 0x004d4ba8
{
    int zero = 0;
    if (Disabled)
        return;

    SetCurrentZone((char*)(zero));                    // SetCurrentZone((char*)(0)) ; 0x004d5512
    OldMp3Terminate();                                 // 0x004d641b

    if (RainEmitter != (SoundEmitter*)zero) {
        EmitterMgr->Remove(RainEmitter); // 0x005508fb
        RainEmitter->Release(); // 0x0054efb2
        RainEmitter = (SoundEmitter*)zero;
    }
    if (WindEmitter != (SoundEmitter*)zero) {
        EmitterMgr->Remove(WindEmitter); // 0x005508fb
        WindEmitter->Release(); // 0x0054efb2
        WindEmitter = (SoundEmitter*)zero;
    }

    for (int i = 0; i < 0xfa0; i++) {
        if (Waves[i].Asset != (SoundAsset*)zero) {
            Waves[i].Asset->AdjustVolume(0.0f, zero); // 0x0054f9fc
            Waves[i].Asset->Release(); // 0x0054efb2
            Waves[i].Asset = (SoundAsset*)zero;
        }
    }

    if (GlobalMidiAsset != (SoundAsset*)zero) {
        GlobalMidiAsset->AdjustVolume(0.0f, zero); // 0x0054f9fc
        GlobalMidiAsset->Release(); // 0x0054efb2
        GlobalMidiAsset = (SoundAsset*)zero;
    }
    if (OpenerAsset != (SoundAsset*)zero) {
        OpenerAsset->AdjustVolume(0.0f, zero); // 0x0054f9fc
        OpenerAsset->Release(); // 0x0054efb2
        OpenerAsset = (SoundAsset*)zero;
    }
    if (ThemeAsset != (SoundAsset*)zero) {
        ThemeAsset->AdjustVolume(0.0f, zero); // 0x0054f9fc
        ThemeAsset->Release(); // 0x0054efb2
        ThemeAsset = (SoundAsset*)zero;
    }
    if (CombatAsset != (SoundAsset*)zero) {
        CombatAsset->AdjustVolume(0.0f, zero); // 0x0054f9fc
        CombatAsset->Release(); // 0x0054efb2
        CombatAsset = (SoundAsset*)zero;
    }
    if (DeathAsset != (SoundAsset*)zero) {
        DeathAsset->AdjustVolume(0.0f, zero); // 0x0054f9fc
        DeathAsset->Release(); // 0x0054efb2
        DeathAsset = (SoundAsset*)zero;
    }

    PackFiles->removeFileSystem(FilePath("snd1.pfs"));   // 0x00565510; 0x00608ba8
    PackFiles->removeFileSystem(FilePath("snd2.pfs"));   // 0x00565510; 0x00608b9c
    PackFiles->removeFileSystem(FilePath("snd3.pfs"));   // 0x00565510; 0x00608b90
    PackFiles->removeFileSystem(FilePath("snd4.pfs"));   // 0x00565510; 0x00608b84
    PackFiles->removeFileSystem(FilePath("snd5.pfs"));   // 0x00565510; 0x00608b78
    PackFiles->removeFileSystem(FilePath("snd6.pfs"));   // 0x00565510; 0x00608b6c
    PackFiles->removeFileSystem(FilePath("snd7.pfs"));   // 0x00565510; 0x00608b60
    PackFiles->removeFileSystem(FilePath("snd8.pfs"));   // 0x00565510; 0x00608b54
    PackFiles->removeFileSystem(FilePath("snd9.pfs"));   // 0x00565510; 0x00608b48
    PackFiles->removeFileSystem(FilePath("snd10.pfs"));   // 0x00565510; 0x00608b3c
    PackFiles->removeFileSystem(FilePath("snd11.pfs"));   // 0x00565510; 0x00608b30
    PackFiles->removeFileSystem(FilePath("snd12.pfs"));   // 0x00565510; 0x00608b24
    PackFiles->removeFileSystem(FilePath("snd13.pfs"));   // 0x00565510; 0x00608b18
    PackFiles->removeFileSystem(FilePath("snd14.pfs"));   // 0x00565510; 0x00608b0c

    ::operator delete(PackFiles);  // 0x005c63b3; operator delete(packFS)

    Mp3Manager* mp3 = Mp3Mgr;
    if (mp3 != (Mp3Manager*)zero) {
        mp3->~Mp3Manager(); // 0x005500ba
        ::operator delete(mp3);  // 0x005c63b3
    }
    EmitterManager* em = EmitterMgr;
    if (em != (EmitterManager*)zero) {
        em->~EmitterManager(); // 0x005508b9
        ::operator delete(em);  // 0x005c63b3
    }
    MusicManager* mm = MusicMgr;
    if (mm != (MusicManager*)zero) {
        mm->~MusicManager(); // 0x00550988
        ::operator delete(mm);  // 0x005c63b3
    }
    SoundManager* sm = SoundMgr;
    if (sm != (SoundManager*)zero) {
        sm->~SoundManager(); // 0x0054e89a
        ::operator delete(sm);  // 0x005c63b3
    }
}
