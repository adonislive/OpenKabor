// 0x0054f989 SoundAsset::GiveTime (PPC, MMOBUGS; our earlier name ProcessSoundObjects, labelled on SoundManager): it runs on each asset
#include "SoundObject.h"
#include "SoundManager.h"
#include "SoundAsset.h"
#include "AudioObject.h"


// 0x0054f989
void SoundAsset::GiveTime()   // 0x0054f989 (SoundManager::AssetGiveTime 0x0054ec4e calls it on each asset)
{
    AudioObject** prev = &Instances;
    AudioObject* node = Instances;
    while (node) {
        AudioObject* nxt = node->Next;
        if (!node->GiveTime()) {          // AudioObject slot 3: false once finished
            node->Next = 0;
            node->SetSoundAsset(0);       // AudioObject slot 1
            if (Manager)
                Manager->ReturnInstance(node); // 0x0054ec05
            node->Release(); // 0x0054efb2
            *prev = nxt;
        } else {
            prev = &node->Next;
        }
        node = nxt;
    }
}
