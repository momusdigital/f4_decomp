// src/f4staging/f4blk_1406a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1406af1a0
namespace f4m_1406af1a0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p)
    {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;
};

class BGSPrimitive;
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    float GetRadius() const;
};

class Actor : public TESObjectREFR {};
class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
class AIWorldLocationContext {
public:
    TESObjectREFR& rUser;
};
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
};
class IPackageData {
public:
    virtual ~IPackageData();
};
class IAITarget : public IAIWorldLocationHandle, public IPackageData {};
struct BSStringPool { struct Entry; };
template<class T>
class BGSNamedPackageData : public T {
    BSFixedString name; // name inferred
};
class ObjectListItem : public IAITarget {
public:
    BSPointerHandle<TESObjectREFR> hRef;
};
class BGSPackageDataObjectList;
class ObjectListIterInterface {
    BGSPackageDataObjectList* pList; // name inferred
};
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;

    ObjectListIterInterface IterInterface;
    BSTArray<ObjectListItem> Array;
    float fRadius;
};

class BGSAIWorldLocationPrimitive : public IAIWorldLocation {
public:
    static BGSAIWorldLocationPrimitive* Allocate(const NiPointer<TESObjectREFR>&);
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>&, float);
};

extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

// src: PC_PDB_2019 0x1406af1a0
const IAIWorldLocation* BGSPackageDataObjectList::AllocateLocation(AIWorldLocationContext& arContext) const
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(112), false, 0, 0);
    const IAIWorldLocation* result = 0;
    if (Array.size)
    {
        NiPointer<TESObjectREFR> spUser(&arContext.rUser);
        NiPointer<TESObjectREFR> spRef;
        const ObjectListItem* items = static_cast<const ObjectListItem*>(Array.data);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(items[0].hRef, spRef);

        float radius;
        if (fRadius > 0.0f)
            radius = fRadius;
        else
        {
            radius = fAIDistanceRadiusMinLocation.uValue.f;
            if (spRef)
            {
                TESObjectREFR* ref = spRef;
                Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                if (actor)
                    radius += ref->GetRadius();
            }
        }

        if (spRef)
        {
            if (spRef->spExtraList->GetPrimitive())
                result = BGSAIWorldLocationPrimitive::Allocate(spRef);
            else
                result = BGSAIWorldLocationRefRadius::Allocate(spRef, radius);
        }
        else
            result = BGSAIWorldLocationRefRadius::Allocate(spUser, radius);
    }
    return result;
}
}   // namespace f4m_1406af1a0

// @f4 0x1406af300
namespace f4m_1406af300 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextGuard {
    int32_t iPrevious;

    MemoryContextGuard(int32_t iNewContext)
        : iPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = iNewContext;
    }

    ~MemoryContextGuard() {
        DAT_146a8c9c0 = iPrevious;
    }
};

class AIWorldLocationContext;
class TESObjectREFR;

class ObjectListItem {
public:
    virtual ~ObjectListItem();
    virtual void v1();
    virtual void v2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) const {
        return static_cast<T*>(Allocator::data)[aIndex];
    }
};

class BGSPackageDataObjectList {
public:
    virtual ~BGSPackageDataObjectList();
    virtual void v1();
    virtual void v2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;

    uint8_t pad08[0x18];
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;
    float fRadius;
};

// src: PC_PDB_2019 0x1406af300
bool BGSPackageDataObjectList::IsRefAtLocation(
    AIWorldLocationContext& arContext,
    TESObjectREFR* apThatRef) const
{
    MemoryContextGuard kGuard(0x70);
    if (Array.size != 0) {
        return Array[0].IsRefAtLocation(arContext, apThatRef);
    }
    return false;
}
}   // namespace f4m_1406af300

// @f4 0x1406af390
namespace f4m_1406af390 {
class AITargetContext;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x18];
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    T* pObject;
};

bool FUN_14000ac90(const uint32_t& handle, NiPointer<TESObjectREFR>& out);

struct ObjectListItem {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hRef;                      // 0x10
    TESBoundObject* pObject;            // 0x18
};

struct ObjectListArray : BSTArrayHeapAllocator, BSTArrayBase {
    const ObjectListItem& operator[](uint32_t index) const { return static_cast<const ObjectListItem*>(data)[index]; }
};

class BGSPackageDataObjectList {
public:
    virtual TESBoundObject* GetObjectA(AITargetContext&) const;

    uint8_t unk08[0x18];
    ObjectListArray Array;              // 0x20
    float fRadius;                      // 0x38
};

// src: PC_PDB_2019 0x1406af390
TESBoundObject* BGSPackageDataObjectList::GetObjectA(AITargetContext&) const
{
    TESBoundObject* object = 0;
    if (Array.size != 0) {
        const ObjectListItem& item = Array[0];
        object = item.pObject;
        if (!object) {
            NiPointer<TESObjectREFR> spRef;
            FUN_14000ac90(item.hRef, spRef);
            if (spRef.pObject)
                object = spRef.pObject->data.pObjectReference;
        }
    }
    return object;
}
}   // namespace f4m_1406af390
