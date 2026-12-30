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
#include "BSIntrusiveRefCounted.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSModelMaterialSwap.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8de20 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the loop index and the local below are ours)

class BSAnimationGraphManager;
class BSInputEnableLayer;
class NiAVObject;
class QueuedAnimationObject;
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;

// src: PDB 1.10.155 (base, the copy constructor and the default constructor): a private stand-in
// because the shared header declares the layout only, with no constructors
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};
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

// src: PDB 1.10.155 (enumeration)
enum DEBUGTEXT_LOCATION
{
    DTL_LEFT = 0,
    DTL_RIGHT = 1,
    DTL_CENTER = 2,
    DTL_COUNT = 3
};

// src: PDB 1.10.155 (enumeration)
enum DEBUGTEXT_JUSTIFY
{
    DTJ_LEFT = 1,
    DTJ_CENTER = 2,
    DTJ_RIGHT = 3,
    DTJ_COUNT = 4
};

class NiColorA;

// src: PDB 1.10.155 (class: virtual slots 0 to 15)
class IDebugText
{
public:
    virtual ~IDebugText();
    virtual void Reset() = 0;
    virtual void SkipLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int PrintX(int, const char*, ...) = 0;
    virtual int PrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int VAPrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, char*, const NiColorA*) = 0;
    virtual int PrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int VAPrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, char*, const NiColorA*) = 0;
    virtual int PrintXC(int, const NiColorA&, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int PrintXC(int, const NiColorA&, const char*, ...) = 0;
    virtual int PrintLineC(const NiColorA&, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int GetCurrentLine(DEBUGTEXT_LOCATION) = 0;
    virtual void SetCurrentLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int GetLineHeight() const = 0;
    virtual const char* GetText(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, int) = 0;
    virtual bool ClearText(int, int, DEBUGTEXT_JUSTIFY) = 0;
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
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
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
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = this->QBuffer();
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
    void ShowDebugText(IDebugText* apDebugText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SaveGame(class BGSSaveGameBuffer* apSaveGameBuffer);

    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;  // 08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                        // 20
    unsigned int iInputLayerID;                                                                                     // 28
    BSNonReentrantSpinLock ObjectALock;                                                                             // 2c
};

// src: PC_PDB_2019 0x140f8de20
void AnimationObjects::ShowDebugText(IDebugText* apDebugText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BSAutoLock<BSNonReentrantSpinLock> autoLock(ObjectALock);
    for (unsigned int uiIndex = 0; uiIndex < AnimObject.size; ++uiIndex)
    {
        AnimationObject* pAnimObject = AnimObject[uiIndex].GetPtr();
        if (pAnimObject && pAnimObject->hRef.iBits == ahRef.iBits)
        {
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "AnimObj - '%s'", pAnimObject->pTESAnimObject->GetFormEditorID());
        }
    }
}
