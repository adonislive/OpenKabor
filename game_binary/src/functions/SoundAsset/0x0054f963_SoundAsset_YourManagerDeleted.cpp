
// 0x0054f963 SoundAsset::YourManagerDeleted (was labelled SoundObject::clearSoundBitArrays: it runs on each asset
// when its SoundManager is deleted, and no bit arrays are involved; MMOBUGS SoundAsset::YourManagerDeleted)
#include "SoundAsset.h"

#include "AudioObject.h"
struct stub_0x0055645b { void resetBitArray(); };   // definer's declaration (?resetBitArray@stub_0x0055645b@@QAEXXZ, 5 bytes: clears +0x08, here each instance's SoundManager)
// On purpose a stand-in (AudioObject pass): 0x0055645b is BitArray's function (BitArray files call it); on an
// instance it is AudioObject's YourManagerDeleted (MMOBUGS SoundInstance::YourManagerDeleted), the same code folded. A separate
// AudioObject::YourManagerDeleted definition was tried: the added code COMDAT moved CXStr::Empty's fold group (build 0 of 4).
// The name waits for BitArray's own pass.
// 0x0054f963
void SoundAsset::YourManagerDeleted()   // 0x0054f963 (~SoundManager calls it on each asset)
{
    AudioObject* node = Instances;
    if (node) {
        do {
            AudioObject* next = node->Next;
            ((stub_0x0055645b*)node)->resetBitArray();   // 0x0055645b
            node = next;
        } while (node);
    }
    Manager = 0;
}
