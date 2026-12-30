// Functions of shared/ai/ActorCause in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "shared/BSTArrayIteratorBase.h"

// @f4 0x140699d50  shared/ai/ActorCause.cpp:144
// addr: 0x140699d50

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: reasoned from PC_PDB_2019 0x140699d50 (ActorCause::GetActorCauseByID, Shared/AI/ActorCause.cpp)
// ActorCause::GetActorCauseByID: under the cause lock, finds the registered cause with this ID (none for a negative ID).

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class LocalBSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class ActorCauseArray
{
public:
    struct LocalIterator : BSTArrayIteratorBase {
        LocalIterator(T* a) : p(a) {}
        T* p;
        T& operator*() const { return *p; }
        LocalIterator& operator++() { ++p; return *this; }
        bool operator!=(T* o) const { return p != o; }
    };
    T* beginptr() { T* p = pData; if (!uiSize) p = 0; return p; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0C
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorCause)
class LocalActorCause
{
public:
    static LocalActorCause* ActorCause_GetActorCauseByID(int aiActorCauseID);

    uint32_t hActor;        // 00
    float kOrigin[3];       // 04
    int iActorCauseID;      // 10
    int iRefCount;          // 14
};

extern LocalBSNonReentrantSpinLock kCauseLock;          // kCauseLock
extern ActorCauseArray<LocalActorCause*> kCauseList;    // kCauseList

LocalActorCause* LocalActorCause::ActorCause_GetActorCauseByID(int aiActorCauseID)
{
    if (aiActorCauseID < 0)
        return 0;

    BSAutoLock<LocalBSNonReentrantSpinLock> kLock(kCauseLock);
    ActorCauseArray<LocalActorCause*>::LocalIterator it(kCauseList.beginptr());
    LocalActorCause** last = kCauseList.end();
    for (; it != last; ++it)
    {
        LocalActorCause* pCause = *it;
        if (pCause->iActorCauseID == aiActorCauseID)
            return pCause;
    }
    return 0;
}
