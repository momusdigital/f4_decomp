// src/f4staging/f4blk_140f80000_c_f4_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "Setting.h"

// @f4 0x140f8cfb0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_140f8cfb0 {

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSInputEnableLayer;
class HandleManager;
class TESObjectANIO;
class SimpleAnimationGraphManagerLoadingTask;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PDB 1.10.155
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// src: PDB 1.10.155
class AutoMemContext
{
public:
    void Enter(MEM_CONTEXT context)
    {
        oldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = oldContext; }

private:
    uint32_t oldContext;
};

// src: PDB 1.10.155, reference count and deletion contract
class IOTask
{
public:
    virtual ~IOTask();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

private:
    uint64_t taskState08;
    uint64_t taskState10;
    uint64_t taskState18;
    uint64_t taskState20;
    uint64_t taskState28;
    long iRefCount;
};

// src: PDB 1.10.155
class QueuedAnimationObject : public IOTask
{
public:
    virtual ~QueuedAnimationObject();
};

// src: PDB 1.10.155, graph and loading task members
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

    BSAnimationGraphManager* spAnimationGraphManager;
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;
};

// src: PDB 1.10.155
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    ObjectRefHandle hRef;
    TESObjectANIO* pTESAnimObject;
    NiPointer<NiAVObject> spLoaded3D;
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;
    uint64_t BackupCheckOnRelease;
    bool bAttachVisible;
    bool bLoadOnFinishLoadSave;
};

// src: PDB 1.10.155, sleep backoff for contended locks
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Wait()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

private:
    unsigned int uiCounter;
};

// src: PDB 1.10.155, non-reentrant lock operations
template<class T>
struct NonReentrantLockPolicy
{
    static void Lock(T& lock)
    {
        BSSafeSleep sleeper;
        for (;;)
        {
            long previous = _InterlockedCompareExchange(reinterpret_cast<long*>(&lock.uiLock), 1, 0);
            if (!previous)
                break;
            sleeper.Wait();
        }
        _mm_mfence();
    }

    static void Unlock(T& lock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&lock.uiLock), 0);
    }
};

// src: reasoned name for the lock held while updating an animation object
class AnimationObjectLock
{
public:
    // Q14: Inline acquisition and release at their enclosing scope.
    explicit __forceinline AnimationObjectLock(BSNonReentrantSpinLock& lock) : pLock(&lock)
    {
        NonReentrantLockPolicy<BSNonReentrantSpinLock>::Lock(*pLock);
    }

    void Release()
    {
        if (pLock)
            NonReentrantLockPolicy<BSNonReentrantSpinLock>::Unlock(*pLock);
    }

private:
    BSNonReentrantSpinLock* pLock;
};

// src: PC_PDB_2019, handle resolution interface
struct BSHandleEntry
{
    BSHandleRefObject* pObject;
    uint32_t uiFlags;
};
extern BSHandleEntry DAT_1438cd030[];

template <class T, class U>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class U>
bool BSPointerHandleManagerInterface<T, U>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    uint32_t uiHandle = aHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        spSmartPointerOut = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            T* p = static_cast<T*>(spSmartPointerOut);
            if (p && (static_cast<uint32_t>(static_cast<BSHandleRefObject*>(p)->m_uiRefCount) >> 11) == uiIndex)
            {
                return static_cast<T*>(spSmartPointerOut) != 0;
            }
        }
        spSmartPointerOut = 0;
        return static_cast<T*>(spSmartPointerOut) != 0;
    }
    spSmartPointerOut = 0;
    return static_cast<T*>(spSmartPointerOut) != 0;
}

// src: PDB 1.10.155, intrusive ownership policy and storage
template <>
class BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>
{
public:
    ~BSTSmartPointer()
    {
        AnimationObject* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

    AnimationObject* operator->() const { return pPtr; }

    AnimationObject* pPtr;
};

typedef BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount> AnimationPtr;

// src: reasoned adaptation of the array's unordered removal
class AnimationArray : public BSTArray<AnimationPtr, BSTArrayHeapAllocator>
{
public:
    AnimationPtr& operator[](unsigned int index)
    {
        return static_cast<AnimationPtr*>(data)[index];
    }

    // Q14: Inline the unordered removal in its caller.
    __forceinline void RemoveFast(unsigned int index, unsigned int howMany)
    {
        unsigned int moveCount = size - index - howMany;
        moveCount = moveCount < howMany ? moveCount : howMany;
        AnimationPtr* item = &(*this)[index];
        for (unsigned int removed = 0; removed < howMany; ++removed, ++item)
            item->~AnimationPtr();
        MoveItems(data, index, size - moveCount, moveCount, sizeof(*item));
        size -= howMany;
    }
};

// src: PC_PDB_2019 0x140f8cfb0
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    void DrawAnimationObject(const ObjectRefHandle& ahRef, TESObjectANIO* apTESAnimObject);

    AnimationArray AnimObject;
    BSInputEnableLayer* pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// src: PC_PDB_2019 0x140f8cfb0
void AnimationObjects::DrawAnimationObject(const ObjectRefHandle& ahRef, TESObjectANIO* apTESAnimObject)
{
    AutoMemContext context;
    context.Enter(MC_GAME_ACTOR);
    AnimationObjectLock lock(ObjectALock);
    unsigned int count = AnimObject.size;
    for (unsigned int index = 0; index < count; ++index)
    {
        AnimationObject* object = AnimObject[index].pPtr;
        if (object && object->hRef == ahRef && object->pTESAnimObject == apTESAnimObject)
        {
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                AnimObject[index]->hRef, spRef);
            if (!spRef)
            {
                AnimObject[index]->spQueuedAnimObj = 0;
                AnimObject.RemoveFast(index, 1);
            }
            else
            {
                if (AnimObject[index]->spLoaded3D)
                {
                    AnimObject[index]->spQueuedAnimObj = 0;
                    AnimObject[index]->spLoaded3D->SetAppCulled(false);
                }
                else
                {
                    AnimObject[index]->bAttachVisible = true;
                }
            }
            break;
        }
    }
    lock.Release();
    context.Leave();
}
}   // namespace f4m_140f8cfb0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
