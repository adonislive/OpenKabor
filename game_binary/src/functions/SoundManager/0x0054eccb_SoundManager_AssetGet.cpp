// 0x0054eccb SoundManager::AssetGet (Mac, PPC, MMOBUGS; our earlier name FindSoundAssetByName): it finds an asset by name
#include <string.h>  // _stricmp (the real C runtime header)
#include "SoundManager.h"
#include "SoundAsset.h"
// 0x0054eccb
SoundAsset* SoundManager::AssetGet(char* searchName)   // 0x0054eccb (adds a reference to the asset it returns)
{
    SoundAsset* node = AssetList;
    while (node) {
        if (_stricmp(node->Name, searchName) == 0) {  // 0x005ca3d0
            node->AddRef(); // 0x00554f63
            return node;
        }
        node = node->Next;
    }
    return 0;
}
