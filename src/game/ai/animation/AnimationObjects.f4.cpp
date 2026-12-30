// Functions of game/ai/animation/AnimationObjects in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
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
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <windows.h>
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/TESModel.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "shared/TESRegionList.h"
#include "shared/TESDataHandler.h"
#include "types/ShadowSceneNode.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSInputEnableLayer.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphManager.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TaskQueueInterface.h"
#include "types/TESObjectCELL.h"

// @f4 0x140f8c8f0  game/ai/animation/AnimationObjects.cpp:77
namespace ns_AnimationObject_dtor {
class TESObjectANIO;
class NiLight;







struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess

    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class BSTAnimationGraphDataChannel;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot08();  // placeholder: not used here
    virtual void VirtualSlot10();  // placeholder: not used here
    virtual void VirtualSlot18();  // placeholder: not used here
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;  // +08 guess
    unsigned __int64 uiUnknown10;                                       // +10 meaning unknown
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

// Only the bases up to the animation graph holder are needed here.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class QueuedAnimationObject
{
public:
    virtual ~QueuedAnimationObject();

    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    unsigned __int64 uiUnknown08;  // +08 meaning unknown
    unsigned __int64 uiUnknown10;  // +10 meaning unknown
    unsigned __int64 uiUnknown18;  // +18 meaning unknown
    unsigned __int64 uiUnknown20;  // +20 meaning unknown
    unsigned __int64 uiUnknown28;  // +28 meaning unknown
    unsigned int uiRefCount;       // +30
};


extern ShadowSceneNode* BSShaderManager_St;     // the main shadow scene node (guess)
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// Stands in for the source's lambda (it captures the shadow scene node by reference): it removes every light
// in the scene graph from the shadow scene node.
struct RemoveSceneLights
{
    ShadowSceneNode*& rpShadowSceneNode;

    RemoveSceneLights(ShadowSceneNode*& arpShadowSceneNode) : rpShadowSceneNode(arpShadowSceneNode) {}
};

// BSVisit::TraverseScenegraphAVObjects instantiated for that lambda.
int BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(NiAVObject* apObject, const RemoveSceneLights& arFunctor);

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;           // +1C
    TESObjectANIO* pTESAnimObject;                 // +20
    NiPointer<NiAVObject> spLoaded3D;              // +28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;  // +30
    unsigned __int64 BackupCheckOnRelease;         // +38
    bool bAttachVisible;                           // +40
    bool bLoadOnFinishLoadSave;                    // +41
};

// src: PC_PDB_2019 0x140f8c8f0
AnimationObject::~AnimationObject()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);

    if (spLoaded3D)
    {
        ShadowSceneNode* pssn = BSShaderManager_St;
        if (pssn)
        {
            BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(spLoaded3D, RemoveSceneLights(pssn));
        }
        TaskQueueInterface_pInstance->QueueNodeDetach(spLoaded3D);
    }

    BSTSmartPointer<BSAnimationGraphManager> spobjectAnimGraph;
    if (spref && GetAnimationGraphManager(spobjectAnimGraph))
    {
        BSTSmartPointer<BSAnimationGraphManager> spactorAnimGraph;
        if (spref->GetAnimationGraphManager(spactorAnimGraph))
            spactorAnimGraph->RemoveDependentManager(spobjectAnimGraph);
    }

    spLoaded3D = 0;
}
}   // namespace ns_AnimationObject_dtor

// @f4 0x140f8cce0  game/ai/animation/AnimationObjects.cpp:227
namespace ns_AnimationObjects_QueueAnimationObject {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the object.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// A lock that a thread may take only once.
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&iLock, 1, 0) != 0);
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






class TESObjectANIO : public TESForm, public TESModel
{
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The player's handle.
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
        pObject = arPointer.pObject;
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            pObject->DecRef();
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRef();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        }
    }
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH
};

class QueuedFile
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~QueuedFile();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            delete this;
        }
    }
    void QueueMe();

    uint8_t pad08[0x28];
    volatile long iRefCount;
};

class QueuedAnimationObject : public QueuedFile
{
public:
    QueuedAnimationObject(TESModel* apModel, IO_TASK_PRIORITY aePriority);

    uint8_t pad38[0xA8];
};

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();

public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    AnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO, const BSTSmartPointer<QueuedAnimationObject>& arspQueued)
        : hRef(ahRef), pANIO(apANIO), p3D(nullptr), spQueued(arspQueued), usFlags(0)
    {
    }
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pANIO;
    NiAVObject* p3D;
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    void* pUnknown38;
    uint16_t usFlags;
};

class AnimationObjects
{
public:
    void QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO);

    void* pUnknown00;
    BSTArray<BSTSmartPointer<AnimationObject> > Objects;
    uint8_t pad20[0xC];
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x140f8cce0
void AnimationObjects::QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apTESAnimObject)
{
    MemoryContextScope context(0x65);
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref)
    {
        {
            BSAutoLock<BSNonReentrantSpinLock> locker(Lock);
            for (uint32_t i = 0; i < Objects.size; ++i)
            {
                AnimationObject* pObject = Objects[i];
                if (pObject && pObject->hRef == ahRef && pObject->pANIO == apTESAnimObject)
                {
                    return;
                }
            }
            spQueued = new QueuedAnimationObject(apTESAnimObject, (ahRef == hPlayer_2) ? IO_TASK_PRIORITY_CRITICAL : IO_TASK_PRIORITY_HIGH);
            AnimationObject* pObject = new AnimationObject(ahRef, apTESAnimObject, spQueued);
            Objects.Add(pObject);
        }
        if (spQueued)
        {
            spQueued->QueueMe();
        }
    }
}
}   // namespace ns_AnimationObjects_QueueAnimationObject

// @f4 0x140f8cfb0  game/ai/animation/AnimationObjects.cpp:260
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_AnimationObjects_DrawAnimationObject {

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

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
        oldContext = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = oldContext; }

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
            long previous = _InterlockedCompareExchange(&lock.uiLock, 1, 0);
            if (!previous)
                break;
            sleeper.Wait();
        }
        _mm_mfence();
    }

    static void Unlock(T& lock)
    {
        _mm_mfence();
        _InterlockedExchange(&lock.uiLock, 0);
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
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        spSmartPointerOut = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            T* p = spSmartPointerOut;
            if (p && (static_cast<uint32_t>(p->m_uiRefCount) >> 11) == uiIndex)
            {
                return spSmartPointerOut != 0;
            }
        }
        spSmartPointerOut = 0;
        return spSmartPointerOut != 0;
    }
    spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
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
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                AnimObject[index]->hRef, spref);
            if (!spref)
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
}   // namespace ns_AnimationObjects_DrawAnimationObject
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x140f8d1c0  game/ai/animation/AnimationObjects.cpp:188
namespace ns_AnimationObjects_ReleaseAnimationObjectForRef {
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t auiNewContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiNewContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t uiSpinCount = 0;
        while (_InterlockedCompareExchange(
                   &uiLock, 1, 0) != 0) {
            if (uiSpinCount < 10000) {
                ++uiSpinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    uint32_t uiLock;
};

template <int Bits, int GenerationBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : iHandle(arOther.iHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const {
        return iHandle == arOther.iHandle;
    }

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};



class TESObjectANIO;
class QueuedAnimationObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void GetEditorLocation();
    virtual void GetEditorLocation1();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialogueWithPlayer();
    virtual void GetFullLODRef();
    virtual void GetFullLODRefConst();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void HasKeywordHelper();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void PauseCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void RemoveByType();
    virtual void EquipItem();
    virtual void UnequipItem();
    virtual void AddObjectToContainer();
    virtual void GetWornItem();
    virtual void GetInventoryItemCount();
    virtual void RemoveAllItems();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetWorldSpace();
    virtual void GetCurrentLocation();
    virtual void GetActorValueOwner();
    virtual void GetKeywordFormBase();
    virtual void IsCrimeToActivate();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetScale();
    virtual void SetScale();
    virtual void IsRefInWater();
    virtual void IsRefUnderwater();
    virtual void GetWaterLevel();
    virtual void GetSubmergedLevel();
    virtual void GetRef3DLoaded();
    virtual void SetRef3DLoaded();
    virtual void Load3D();
    virtual void Release3D();
    virtual void Set3D();
    virtual void Set3DUpdateFlag();
    virtual void Clear3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void Get3DUpdateFlag();
    virtual void Set3DPosition();
    virtual void Set3DRotation();
    virtual void Update3D();
    virtual void GetCurrent3D();
    virtual NiAVObject* Get3D() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T>& arHandle,
        NiPointer<T>& arspRef);
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            p->ReleaseRef();
        }
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class SimpleAnimationGraphManagerLoadingTask;
class AnimationObject {
public:
    virtual ~AnimationObject();

    void ReleaseRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    BSAnimationGraphManager* pLoadCallback;
    SimpleAnimationGraphManagerLoadingTask* pDrawCallback;
    uint32_t uiRefCount;
    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pAnio;
    QueuedAnimationObject* pQueuedObj;
    NiAVObject* pObject3D;
    NiAVObject* pAttachParent;
    bool bLoaded;
    bool bUnloaded;
};

class BSInputEnableLayer {
public:
    uint32_t DecRef();

    void ReleaseRef() {
        if (DecRef() == 0) {
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t QSize() const { return this->size; }

    __forceinline void RemoveFast(uint32_t auiIndex) {
        uint32_t uiMoveCount = 1;
        uint32_t uiTailCount = this->size - auiIndex - 1;
        if (uiTailCount < uiMoveCount) {
            uiMoveCount = uiTailCount;
        }
        T* pElem = static_cast<T*>(this->data) + auiIndex;
        pElem->~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};



class TESObjectList;
class BGSAddonNode;


extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint32_t hPlayer_2;

class AnimationObjects
    : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void ReleaseAnimationObjectForRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    BSTArray<
        BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator>
        AnimObject;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>
        pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// src: PC_PDB_2019 0x140f8d1c0
void AnimationObjects::ReleaseAnimationObjectForRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    AutoMemContext kMemContext(101);
    BSAutoLock<BSNonReentrantSpinLock> kLock(ObjectALock);

    bool bRemoved = false;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        ahRef, sprefr);
    NiAVObject* p3D = sprefr ? sprefr->Get3D() : 0;

    for (uint32_t i = 0; i < AnimObject.QSize(); ++i) {
        BSTSmartPointer<AnimationObject>& rspObj = AnimObject[i];
        if (rspObj && (rspObj->hRef == ahRef || rspObj->pAttachParent == p3D) && !rspObj->bUnloaded) {
            AnimObject.RemoveFast(i);
            --i;
            bRemoved = true;
        }
    }

    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData && ahRef.iHandle == hPlayer_2 && bRemoved) {
        BSInputEnableLayer* pLayer = pInputEnableLayer.pObject;
        if (pLayer) {
            pInputEnableLayer.pObject = 0;
            if (pLayer->DecRef() == 0) {
                MemoryManager::Instance().Deallocate(pLayer, false);
            }
        }
        iInputLayerID = 0x7FFFFFFFu;
    }
}
}   // namespace ns_AnimationObjects_ReleaseAnimationObjectForRef

// @f4 0x140f8df20  game/ai/animation/AnimationObjects.cpp:529
namespace ns_AnimationObjects_SaveGame {
class AnimationObject;
class NiAVObject;

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: whole-program knowledge that GetSmartPointer does not capture &arSmartPointer
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;      // 0x08
    unsigned int iBufferSize;      // 0x10
    unsigned int iBufferPosition;  // 0x14

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void SaveFormID(unsigned int auiFormID, unsigned int aUnusedMetaData = 0);
    void SaveFormID(const TESForm* apForm, unsigned int aUnusedMetaData = 0);

    template <class T>
    void SaveSimpleData(T aData)
    {
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        // Q14: local destination pointer keeps the game's SIB operand order at the second array reload
        char* pDst = Buffer.pBuffer + iBufferPosition;
        *reinterpret_cast<T*>(pDst) = aData;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aUnusedMetaData);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class NiAVObject : public NiRefObject
{
public:
    BSFixedString m_kName;         // 0x10
    NiTimeController* m_spControllers;         // 0x18
    NiExtraDataContainer* m_ppkExtra;              // 0x20
    NiNode* m_pkParent;            // 0x28
    NiTransform m_kLocal;          // 0x30
    NiTransform m_kWorld;          // 0x70
    NiPoint3 m_kWorldBoundCenter;  // 0xb0
    float m_fWorldBoundRadius;     // 0xbc
    NiTransform m_kPreviousWorld;  // 0xc0
    NiCollisionObject* m_spCollisionObject;     // 0x100
    unsigned __int64 m_uFlags;     // 0x108

    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
};

class SimpleAnimationGraphManagerLoadingTask;
class QueuedAnimationObject;
class AnimationObject : public IAnimationGraphManagerHolder
{
public:
    BSAnimationGraphManager* spAnimationGraphManager;                                         // 0x08
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;                                                   // 0x10
    unsigned int uiRefCount;                                               // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x1c
    TESForm* pTESAnimObject;                                               // 0x20
    NiPointer<NiAVObject> spLoaded3D;                                      // 0x28
    QueuedAnimationObject* spQueuedAnimObj;                                                 // 0x30
    unsigned __int64 BackupCheckOnRelease;                                 // 0x38
    bool bAttachVisible;                                                   // 0x40
    bool bLoadOnFinishLoadSave;                                            // 0x41
};

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;   // 0x08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                          // 0x20
    unsigned int iInputLayerID;                                                                                       // 0x28
    BSNonReentrantSpinLock ObjectALock;                                                                               // 0x2c

    BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>& AnimAt(unsigned int i)
    {
        return static_cast<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>*>(AnimObject.data)[i];
    }

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the input-enable layer id and each animation object's reference form id, animation form id, and visibility.
void AnimationObjects::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)   // src: PC_PDB_2019 0x140f8df20
{
    apSaveGameBuffer->SaveData(&iInputLayerID, sizeof(iInputLayerID), 0);

    unsigned int icount = AnimObject.size;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 0);

    for (unsigned int i = 0; i < icount; i++)
    {
        if (AnimAt(i))
        {
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = AnimAt(i)->hRef;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                apSaveGameBuffer->SaveFormID(spRef.m_pObject, 0);
            }
            apSaveGameBuffer->SaveFormID(AnimAt(i)->pTESAnimObject->GetFormID(), 0);

            bool bvisible = AnimAt(i)->bAttachVisible;
            if (AnimAt(i)->spLoaded3D.m_pObject && !AnimAt(i)->spLoaded3D.m_pObject->GetAppCulled())
                bvisible = true;

            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
        else
        {
            apSaveGameBuffer->SaveFormID(BSUntypedPointerHandle_21_5_hNull.iBits, 0);
            apSaveGameBuffer->SaveFormID(0U, 0);

            bool bvisible = false;
            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
    }
}
}   // namespace ns_AnimationObjects_SaveGame

// @f4 0x140f8e370  game/ai/animation/AnimationObjects.cpp:608
namespace ns_AnimationObjects_SaveAnimation {

// src: PC_PDB_2019 (TESObjectANIO: an animation object form)
class TESObjectANIO : public TESForm
{
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};


// src: PC_PDB_2019 (IAnimationStreamWrite: the writer the animation graphs save through)
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
    virtual bool WriteFloat(const float& arValue) = 0;
    virtual bool WriteInt(const int& arValue) = 0;
    virtual bool WriteString(const char* apValue) = 0;
    virtual bool WriteFixedString(const void* apValue) = 0;
    virtual bool WritePoint3(const void* apValue) = 0;
    virtual bool WriteQuaternion(const void* apValue) = 0;
    virtual bool WriteBool(const bool& arValue) = 0;
    virtual bool WriteChar(const char& arValue) = 0;
    virtual bool WriteUChar(const unsigned char& arValue) = 0;
    virtual bool WriteShort(const short& arValue) = 0;
    virtual bool WriteUShort(const unsigned short& arValue) = 0;
    virtual bool WriteUInt(const unsigned int& arValue) = 0;
};

// src: PC_PDB_2019 (AnimationStreamSaveGame: writes into a save game buffer)
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual ~AnimationStreamSaveGame();
    virtual bool WriteFloat(const float& arValue);
    virtual bool WriteInt(const int& arValue);
    virtual bool WriteString(const char* apValue);
    virtual bool WriteFixedString(const void* apValue);
    virtual bool WritePoint3(const void* apValue);
    virtual bool WriteQuaternion(const void* apValue);
    virtual bool WriteBool(const bool& arValue);
    virtual bool WriteChar(const char& arValue);
    virtual bool WriteUChar(const unsigned char& arValue);
    virtual bool WriteShort(const short& arValue);
    virtual bool WriteUShort(const unsigned short& arValue);
    virtual bool WriteUInt(const unsigned int& arValue);

    BGSSaveGameBuffer* pBuffer;   // 0x08
};

// src: PC_PDB_2019 (AnimationObject: an animation object held by a reference)
class AnimationObject
{
public:
    // IAnimationGraphManagerHolder::SaveAnimationGraphManager (AnimationObject derives from it first)
    bool IAnimationGraphManagerHolder_SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveGraph) const;

    void* pVTable;                // 0x00
    char cData08[0x1c - 0x08];
    ObjectRefHandle hRef;         // 0x1c
    TESObjectANIO* pAnimObject;   // 0x20
};

// src: PC_PDB_2019 (the save game version holder)
struct SaveGameVersion
{
    char cData00[0x18];
    unsigned int uiVersion;   // 0x18
};
extern SaveGameVersion* BSTSingletonSDMBase_pinstanceS_AnimationObjects;

// src: PC_PDB_2019 (AnimationObjects, 0x30 bytes)
class AnimationObjects
{
public:
    // A position in the animation object array.
    class iterator
    {
    public:
        explicit iterator(AnimationObject** appItem) : ppItem(appItem) {}
        AnimationObject*& operator*() const { return *ppItem; }
        iterator& operator++() { ++ppItem; return *this; }
        bool operator!=(const iterator& arOther) const { return ppItem != arOther.ppItem; }

        AnimationObject** ppItem;
    };

    iterator begin()
    {
        AnimationObject** ppFirst = 0;
        if (uiSize)
            ppFirst = pData;
        return iterator(ppFirst);
    }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    void SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer);

    void* pVTable;                       // 0x00
    AnimationObject** pData;             // 0x08 (AnimObject: BSTArray<BSTSmartPointer<AnimationObject>>)
    unsigned int uiCapacity;             // 0x10
    unsigned int uiPad14;
    unsigned int uiSize;                 // 0x18
    unsigned int uiPad1c;
    BSInputEnableLayer* pInputEnableLayer;             // 0x20
    unsigned int iInputLayerID;          // 0x28
    unsigned int ObjectALock;            // 0x2c
};

// Saves each animation object: the reference it plays on, its animation form and its graph, or empty entries.
// src: PC_PDB_2019 0x140f8e370
void AnimationObjects::SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        AnimationStreamSaveGame saveStream(apSaveGameBuffer);
        const unsigned int uiVersion = BSTSingletonSDMBase_pinstanceS_AnimationObjects->uiVersion;
        static_cast<IAnimationStreamWrite&>(saveStream).WriteUInt(uiVersion);
        BGSSaveGameBuffer*& rpBuffer = apSaveGameBuffer;   // Q14: the loop reaches the buffer through a reference
        iterator it = begin();
        iterator& rit = it;   // Q14: the loop steps through a reference to the iterator
        for (const iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (*rit && (*rit)->pAnimObject)
            {
                {
                    ObjectRefHandle hRef = (*rit)->hRef;
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                    rpBuffer->SaveFormID(spRef, 0);
                }
                rpBuffer->SaveFormID((*rit)->pAnimObject->iFormID, 0);
                (*rit)->IAnimationGraphManagerHolder_SaveAnimationGraphManager(saveStream, true);
            }
            else
            {
                rpBuffer->SaveFormID(0u, 0);
                rpBuffer->SaveFormID(0u, 0);
                const bool bSaveGraph = false;
                static_cast<IAnimationStreamWrite&>(saveStream).WriteBool(bSaveGraph);
            }
        }
    }
}
}   // namespace ns_AnimationObjects_SaveAnimation

// @f4 0x140f8e510  game/ai/animation/AnimationObjects.cpp:632
namespace ns_AnimationObjects_LoadAnimation {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    char pad08[0x28 - 8];
    uint32_t uiRefCount;   // 28
};

class TESObjectANIO : public TESForm {
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}


struct IAnimationStreamRead_AnimationStreamLoadGame_dtor {
    virtual void Unk00();
    ~IAnimationStreamRead_AnimationStreamLoadGame_dtor();
};

class IAnimationStreamRead : public IAnimationStreamRead_AnimationStreamLoadGame_dtor {
public:
    virtual void DoGetVersion();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool ReadImpl(unsigned int& arValue) = 0;

    bool Read(unsigned int& arValue) { return ReadImpl(arValue); }
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual bool ReadImpl(unsigned int& arValue);

    BGSLoadGameBuffer* pBuffer;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    long iRefCount;   // 08
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arManager);
};

class QueuedAnimationObject;

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    char pad08[0x1c - 8];
    BSPointerHandle<TESObjectREFR> hRef;     // 1c
    TESObjectANIO* pANIO;                    // 20
    NiAVObject* pLoaded;                           // 28
    QueuedAnimationObject* pQueued;          // 30
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};



class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    bool Loaded(QueuedAnimationObject* apQueued, bool abForce);

    BSTArray<BSTSmartPointer<AnimationObject>, BSTArrayHeapAllocator> AnimObject;   // 08
    BSTSmartPointer<BSInputEnableLayer> pInputEnableLayer;                          // 20
    unsigned int iInputLayerID;                                                     // 28
    uint32_t ObjectALock;                                                           // 2c
};

// src: PC_PDB_2019 0x140f8e510
void AnimationObjects::LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer && apLoadGameBuffer->GetVersion() >= 0x11) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        unsigned int count = 0;
        loadStream.Read(count);
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int refID = 0;
            apLoadGameBuffer->LoadFormID(refID);
            BSPointerHandle<TESObjectREFR> href;
            href = GetHandle(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(refID)));
            unsigned int anioID = 0;
            apLoadGameBuffer->LoadFormID(anioID);
            TESObjectANIO* panio = dynamic_cast<TESObjectANIO*>(TESForm::GetFormByNumericID(anioID));
            for (unsigned int j = 0; j < AnimObject.size; ++j) {
                AnimationObject* pobject = AnimObject[j];
                if (pobject && pobject->hRef == href && pobject->pANIO == panio && !pobject->pLoaded)
                    Loaded(pobject->pQueued, false);
            }
            bool bfound = false;
            bool* apfound[1] = { &bfound };
            for (BSTSmartPointer<AnimationObject>& spobject : AnimObject) {
                if (spobject && spobject->hRef == href && spobject->pANIO) {
                    spobject->LoadAnimationGraphManager(loadStream);
                    *apfound[0] = true;
                    break;
                }
            }
            if (!bfound) {
                BSTSmartPointer<BSAnimationGraphManager> spmanager;
                IAnimationGraphManagerHolder::LoadAnimationGraphManager(loadStream, spmanager);
            }
        }
    } else {
        LoadGame(apLoadGameBuffer);
    }
}
}   // namespace ns_AnimationObjects_LoadAnimation
