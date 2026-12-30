#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "BSNonReentrantSpinLock.h"
#include "types/BSInputEnableLayer.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSModelMaterialSwap.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8cb00 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

class QueuedAnimationObject;
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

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
    bool operator!=(T* apObject) const { return m_pObject != apObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template: member Flags, GetBit with its parameter aMask)
template <class TFlagsType, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned __int64 aMask) const { return (Flags & aMask) != 0; }

    TFlagsType Flags;
};

// src: PDB 1.10.155 (base, the app-culled mask and GetAppCulled, members at their offsets; the size, 0x120)
class NiAVObject : public NiRefObject
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 1;

    bool GetAppCulled() const { return m_uFlags.GetBit(APP_CULLED_MASK); }

    uint8_t unknown010[0xf8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint8_t unknown110[0x10];
};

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

// src: PDB 1.10.155 (bases, AddDependentManager with its parameters; the size, 0xe0)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManager,
                             const bool abLinkChannelsC);

    uint8_t unknown010[0xd0];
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




// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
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

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount and QHandleEntryIndex): a private stand-in
// because the shared header declares the layout only, without QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) DeleteThis(); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (bases at their offsets; the remaining bases and members are one gap; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder
{
public:
    uint8_t unknown050[0xc0];
};

// src: PDB 1.10.155 (class template BSPointerHandleManager, its nested class Entry: size 0x10, iHandleEntryBits and spPointer at their offsets)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;  // 00
        unsigned int unknown004;
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one instance of a class-template
// static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the handle manager's interface: GetSmartPointer with its parameters, the
// non-const-reference overload this unit calls)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        const unsigned int uiHandleBits = aHandle.iBits;
        if (uiHandleBits)
        {
            const unsigned int uiIndex = uiHandleBits & 0x1FFFFF;
            const unsigned int uiGeneration = uiHandleBits & 0x3E00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = rEntry.spPointer.getPtr() ? static_cast<TESObjectREFR*>(rEntry.spPointer.getPtr()) : (TESObjectREFR*)0;
            if ((rEntry.iHandleEntryBits & 0x4000000) && (rEntry.iHandleEntryBits & 0x3E00000) == uiGeneration &&
                spSmartPointerOut.getPtr()->QHandleEntryIndex() == uiIndex)
            {
            }
            else
            {
                aHandle.iBits = 0;
                spSmartPointerOut = (TESObjectREFR*)0;
            }
        }
        else
        {
            spSmartPointerOut = (TESObjectREFR*)0;
        }
        return spSmartPointerOut.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle with its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, members, the virtual BackgroundTaskFinishedLoading; the size, 0x48)
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
private:
    virtual void BackgroundTaskFinishedLoading();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 1c
    TESObjectANIO* pTESAnimObject;                                        // 20
    NiPointer<NiAVObject> spLoaded3D;                                     // 28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;                     // 30
    unsigned __int64 BackupCheckOnRelease;                                // 38
    bool bAttachVisible;                                                  // 40
    bool bLoadOnFinishLoadSave;                                           // 41
};

// src: PC_PDB_2019 0x140f8cb00
void AnimationObject::BackgroundTaskFinishedLoading()
{
    if (spLoaded3D)
    {
        SetAnimationGraphTargets(*spLoaded3D, true);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spobjectAnimGraph;
        if (spref)
        {
            if (GetAnimationGraphManagerImpl(spobjectAnimGraph))
            {
                BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spactorAnimGraph;
                if (spref->GetAnimationGraphManagerImpl(spactorAnimGraph))
                {
                    spactorAnimGraph->AddDependentManager(spobjectAnimGraph, true);
                }
            }
        }
    }
}
