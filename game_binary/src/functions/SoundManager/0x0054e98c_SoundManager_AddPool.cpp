// 0x0054e98c SoundManager::AddPool(InstanceType type, int index, int count) (Mac, PPC, MMOBUGS; our earlier name AddSamples): it adds
// count sample instances of a type to pool number index
// Source shape: a separate register loop counter (int i) takes the const 0 into a live induction variable, so the dispatch
//   zero stays in ECX instead of pooling into callee-saved EDI across the new in the loop; with the count parameter as the
//   counter the const 0 pools.

#include "SoundManager.h"

#include "SampleSound.h"
#include "Audio3DSample.h"

// 0x0054e98c
void SoundManager::AddPool(InstanceType type, int index, int count)   // 0x0054e98c (type 0 flat, 1 3D; index = the pool number)
{
    switch (type) {
    case 0:
        if (DigitalDriver != 0) {
            int* counter = &PoolSizesFlat[index];
            *counter += count;
            for (int i = 0; i < *counter; ++i) {
                SampleSound* obj = new SampleSound(this);   // 0x0054f033
                obj->SetPoolNumber(index);
                obj->Next = PoolsFlat[index];
                PoolsFlat[index] = obj;
            }
        }
        break;
    case 1:
        if (Provider3D != 0) {
            int* counter = &PoolSizes3D[index];
            *counter += count;
            for (int i = 0; i < *counter; ++i) {
                Audio3DSample* obj = new Audio3DSample(this);   // 0x0054f290
                obj->SetPoolNumber(index);
                obj->Next = Pools3D[index];
                Pools3D[index] = obj;
            }
        }
        break;
    }
}
