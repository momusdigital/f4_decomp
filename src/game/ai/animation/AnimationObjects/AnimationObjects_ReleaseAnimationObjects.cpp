#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BSInputEnableLayer.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8d410 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the guard local below is ours)

class BSAnimationGraphManager;
class NiAVObject : public NiRefObject {};
class QueuedAnimationObject : public NiRefObject {};
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;

template <class T> class BSScrapArray;

// src: PDB 1.10.155 (member, the default and pointer constructors, the destructor, the assignment from
// a pointer, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// etMemContextS (src: PDB 1.10.155): the thread-local memory context at TLS offset 0x9c0, which the
// shared map does not name here
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

class TESObjectANIO;

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the
// dereference, GetPtr and the comparisons with a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template over the kit's allocator and base: operator[] and Clear with
// its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct templates: the singleton's storage operations, its traits and its base)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};


// src: PDB 1.10.155 (bases, members, the size, 0x70)
class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    BSFixedString cFormEditorID;    // 60
    BSFixedString UnloadEventName;  // 68
};

// src: PDB 1.10.155 (class, virtual slots 0 to 15, the protected SetAnimationGraphTargets with its
// parameters; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<class BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                            const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

protected:
    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, const bool abMapBonesC);
};

// src: PDB 1.10.155 (base, members, the virtual functions that override or are new; the size, 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void BackgroundTaskFinishedLoading();

    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 08
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;                                     // 10
};

// src: PDB 1.10.155 (bases, members, the virtual BackgroundTaskFinishedLoading; the size, 0x48)
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual void BackgroundTaskFinishedLoading();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 1c
    TESObjectANIO* pTESAnimObject;                                        // 20
    NiPointer<NiAVObject> spLoaded3D;                                     // 28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;                     // 30
    unsigned __int64 BackupCheckOnRelease;                                // 38
    bool bAttachVisible;                                                  // 40
    bool bLoadOnFinishLoadSave;                                           // 41
};

// src: PDB 1.10.155 (base, members, the size, 0x30)
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ReleaseAnimationObjects();

    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;  // 08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                        // 20
    unsigned int iInputLayerID;                                                                                     // 28
    BSNonReentrantSpinLock ObjectALock;                                                                             // 2c
};

// src: PC_PDB_2019 0x140f8d410
void AnimationObjects::ReleaseAnimationObjects()
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock> autoLock(ObjectALock);
    AnimObject.Clear(true);
}
