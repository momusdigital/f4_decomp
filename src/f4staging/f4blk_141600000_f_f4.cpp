// src/f4staging/f4blk_141600000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14160fa50
namespace f4m_14160fa50 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSReadLocker {
public:
    explicit BSReadLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSReadLocker()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSWriteLocker {
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSWriteLocker()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class NiQuaternion {
public:
    float w;
    float x;
    float y;
    float z;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BoundAnimationData {
public:
    ~BoundAnimationData();

    static BoundAnimationData* Create(const BSFixedString& arAnimationPath, float aDuration,
                                      const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationData,
                                      const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationData,
                                      const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventA, bool abCreatedAtRuntime);

    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(T* apObject);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                RefManager::Acquire(arRhs.pPtr);
            pPtr = arRhs.pPtr;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    __forceinline Entry* Find(const Key& arKey) const
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (uint64_t)arKey.pData, 0);
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[uiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        do {
            if (pEntry->key.pData == arKey.pData)
                return pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return 0;

    }

    char pad00[0xc];
    uint32_t uiSize;
    char pad10[0x8];
    Entry* pSentinel;
    char pad20[0x8];
    Entry* pTable;
};

class AnimationClipDataSingleton {
private:
    bool AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                     const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                     const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                     const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                     bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                     BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding);

public:
    char pad00[0x48];
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;
    char pad78[0x30];
    BSReadWriteLock ClipDataSingletonLock;
};

// src: PC_PDB_2019
bool AnimationClipDataSingleton::AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                                             const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                                             const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                                             const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                                             bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                                             BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding)
{
    bool bResult = false;
    if (arAnimationPathC.QLength() != 0) {
        BSTSmartPointer<BoundAnimationData> spExisting;
        {
            BSReadLocker kLocker(&ClipDataSingletonLock);
            BSTScatterTableEntry<BSFixedString, BoundAnimationData*>* pEntry = mAnimationOffsetData.Find(arAnimationPathC);
            BoundAnimationData* pData = 0;
            if (pEntry)
                pData = pEntry->value;
            if (pData) {
                pData->IncRef();
                spExisting.pPtr = pData;
            }
    
        }

        if (!spExisting.pPtr) {
            if (abShouldBoundAnimationsLinkC) {
                BSWriteLocker kLocker(&ClipDataSingletonLock);
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, true);
            } else {
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, false);
            }
        } else {
            aspStoredBinding = spExisting;
        }

    bResult = aspStoredBinding.pPtr != 0;
    }
    return bResult;

}
}   // namespace f4m_14160fa50
