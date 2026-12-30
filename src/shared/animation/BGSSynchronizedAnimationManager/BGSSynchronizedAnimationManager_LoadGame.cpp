#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "types/BGSSynchronizedAnimationInstance.h"
#include "types/BGSLoadGameBuffer.h"


// BSReadWriteLock's writer lock (not declared by the shared header yet).
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

// Holds a read-write lock for writing while in scope.
// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

    BSReadWriteLock* pLock;
};



template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<BGSSynchronizedAnimationInstance>)
template <>
class BSTSmartPointer<BGSSynchronizedAnimationInstance, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BGSSynchronizedAnimationInstance* const pInstance = pPtr;
        if (pInstance && !_InterlockedDecrement(reinterpret_cast<long*>(&pInstance->uiRefCount)))
            delete pInstance;
    }
    BGSSynchronizedAnimationInstance* operator->() const { return pPtr; }

    BGSSynchronizedAnimationInstance* pPtr;   // 0x0
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance, ::BSTSmartPointerIntrusiveRefCount> SynchronizedAnimationPtr;

// Sets the buffer to hold auiCount items (BSTArray::SetAllocSize, inlined).
template <class T>
inline bool SetArrayAllocSize(BSTArray<T, BSTArrayHeapAllocator>& arArray, uint32_t auiCount)
{
    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
    return arArray.SetAllocSize(kFunctor, arArray.capacity, auiCount, sizeof(T));
}

// src: PC_PDB_2019 (BGSSynchronizedAnimationManager, 0x48 bytes)
class BGSSynchronizedAnimationManager
{
public:
    __declspec(noalias) void CreateSynchronizedAnimationInstance(SynchronizedAnimationPtr& arspInstance, unsigned int auiFlags);
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* pVTable00;                                                        // 0x00 (BSTEventSink<AnimationDataSetupEvent>)
    void* pVTable08;                                                        // 0x08 (BSTEventSink<AnimationDataCleanupEvent>)
    void* pSingletonData;                                                   // 0x10 (BSTSingletonSDM)
    BSTArray<SynchronizedAnimationPtr, BSTArrayHeapAllocator> CurrentSynchAnimA;   // 0x18
    BSReadWriteLock SynchAnimALock;                                         // 0x30
    int AtomicSyncLock;                                                     // 0x38
    BSSpinLock InternalsLock;                                               // 0x3c
};

extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;   // the manager singleton

// Replaces the running synchronized animations with the ones in the save game.
// src: PC_PDB_2019 0x140812110
void BGSSynchronizedAnimationManager::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSAutoWriteLock kLock(&SynchAnimALock);
    BSTArray<SynchronizedAnimationPtr, BSTArrayHeapAllocator>& rScenes = CurrentSynchAnimA;
    SynchronizedAnimationPtr* pScene = static_cast<SynchronizedAnimationPtr*>(rScenes.data);
    if (pScene)
    {
        const uint32_t uiSize = rScenes.size;
        for (uint32_t i = 0; i < uiSize; ++i, ++pScene)
            pScene->~SynchronizedAnimationPtr();
        rScenes.Deallocate();
        rScenes.size = 0;
    }
    unsigned int uisceneSize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisceneSize, sizeof(uisceneSize), sizeof(uisceneSize));
    SetArrayAllocSize(rScenes, uisceneSize);
    SynchronizedAnimationPtr spsynchScene;
    for (unsigned int i = 0; i < uisceneSize; ++i)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->CreateSynchronizedAnimationInstance(spsynchScene, 2);
        spsynchScene->LoadGame(apLoadGameBuffer);
    }
}
