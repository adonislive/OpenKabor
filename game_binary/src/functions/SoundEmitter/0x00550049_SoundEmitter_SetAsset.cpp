// 0x00550049 SoundEmitter::SetAsset (Mac SoundEmitter::SetAsset)
#include "SoundManager.h"
#include "SoundEmitter.h"
#include "SoundAsset.h"
void SoundEmitter::SetAsset(SoundAsset* asset)   // 0x00550049
{
    if (Asset == asset) return;
    ReleaseLoopingSound();   // 0x0054ff89
    SoundAsset* old = Asset;
    if (old) old->Release(); // 0x0054efb2
    Asset = asset;
    if (asset) asset->AddRef(); // 0x00554f63
}
