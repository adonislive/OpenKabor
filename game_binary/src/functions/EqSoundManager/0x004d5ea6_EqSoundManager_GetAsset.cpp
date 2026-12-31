#include <io.h>  // _access (the real C runtime header)
struct PackFSInner;
struct PackFileSystem {   // the 4-byte pack-file holder
    PackFSInner* inner;   // +0x00 the open PackFS object
    PackFileSystem() { inner = 0; }   // ctor zeroes inner before EH state set
    ~PackFileSystem();                // 0x00565740
    int ReadPackFileData(char* destBuffer, unsigned int bytesToRead);   // 0x005657c0
};
// 0x004d5ea6 EqSoundManager_GetAsset

extern "C" {
}

struct PackFS;   // first, before EqSoundManager.h's `class PackFS;`: the definer of 0x005658f0 spells it a struct (link name PAUPackFS)
#include "EqSoundManager.h"
#include "SoundAsset.h"

struct FilePath {
    int a, b;
    FilePath(const char *name);           // 0x004d5659 (the definer's current class FilePath)
    FilePath(const FilePath&);         // forces in-place thiscall construction
};

struct SP;
struct PackFSMgr {   // definer's declaration (?CreatePackFileSystem@PackFSMgr@@QAE_NUSP@@IPAPAUPackFS@@@Z, CreatePackFileSystem)
    bool CreatePackFileSystem(SP filePathStr, unsigned flags, PackFS** outPackFS);   // 0x005658f0
};

// 0x004d5ea6 EqSoundManager_GetAsset
#include "SoundManager.h"
class stub_0x005657b0 { public:
 int GetPackFileSize(); };   // definer's declaration (?GetPackFileSize@stub_0x005657b0@@QAEHXZ)
SoundAsset* EqSoundManager::GetAsset(char *name)   // 0x004d5ea6
{
    int zero = 0;
    SoundAsset* result;
    if (Disabled)
        return 0;
    result = SoundMgr->AssetGet(name); // 0x0054eccb
    if (result == (SoundAsset*)zero) {
        if (_access(name, zero) == 0) {  // 0x005d8048
            result = new SoundAsset(SoundMgr, name, (char*)zero, zero);   // 0x0054f757
        } else {
            PackFileSystem pf;
            char ok = (((PackFSMgr *)PackFiles)->*(char (PackFSMgr::*)(FilePath, PackFileSystem*))&PackFSMgr::CreatePackFileSystem)(FilePath(name), &pf);   // 0x005658f0 (definer takes SP, unsigned, PackFS**)
            if (ok != zero) {
                int size = ((stub_0x005657b0*)(&pf))->GetPackFileSize();   // 0x005657b0
                char *buffer = (char *)operator new(size);
                pf.ReadPackFileData(buffer, size);   // 0x005657c0
                result = new SoundAsset(SoundMgr, name, buffer, size);
                operator delete(buffer);
            }
        }
    }
    return result;
}
