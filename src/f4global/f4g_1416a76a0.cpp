#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x1416a76a0
// `anonymous namespace'::GetIndexForLoadedAnimGraph (BSAnimation/AnimationFileManagerSingleton.cpp): under the
// loaded-idle read lock, finds the loaded idle entry of the animation graph (and file, when given) that is still free.

bool operator==(const BSFixedString& arString, const char* apString);

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;           // 00
    volatile uint32_t uiLockCount;     // 04
};

// src: PC_PDB_2019 (LoadedIdleAnimData, reduced to what this search reads)
struct LoadedIdleAnimData
{
    BSFixedString strFilename;       // 00
    void* pAnimationData;            // 08
    void* pBindingData;              // 10
    uint64_t uiLoadedHandle;         // 18
    uint64_t uiAnimationGraph;       // 20
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;   // LoadedHandleAndBindingA (src: PC_PDB_2019 data name)
extern BSReadWriteLock DAT_145b02f50;                // LoadedIdleLock (src: PC_PDB_2019 data name)

namespace
{
    unsigned int GetIndexForLoadedAnimGraph(unsigned __int64 auiAnimationGraph, const char* apFilename)
    {
        DAT_145b02f50.LockForRead();
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; uiIndex == 0xFFFFFFFF && i < DAT_145b02f38.GetSize(); ++i) {
            if (DAT_145b02f38[i].uiAnimationGraph == auiAnimationGraph
                && (!apFilename || DAT_145b02f38[i].strFilename == apFilename)
                && DAT_145b02f38[i].uiLoadedHandle == 0xFFFFFFFF) {
                uiIndex = i;
            }
        }
        DAT_145b02f50.UnlockRead();
        return uiIndex;
    }
}
