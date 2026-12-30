// src/f4staging/f4blk_140480000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140480070
namespace f4m_140480070 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


class DoorTeleportData;

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct REFR_LOCK;

// The lock of a reference.  src: PC_PDB_2019 ExtraLock
class ExtraLock : public BSExtraData {
public:
    REFR_LOCK* pLock;
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A list of extra data.  src: PC_PDB_2019 BaseExtraList
class BaseExtraList {
public:
    // src: f4decomp_symbols.json (BaseExtraList::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// Extra data attached to a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 0x1400436a0 (ExtraDataList::GetByType)
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    // src: f4decomp_symbols.json (ExtraDataList::GetTeleport)
    DoorTeleportData* GetTeleport() const;

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140480070SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140480070SinkArray sinks;
    Unknown140480070SinkArray pendingRegisters;
    Unknown140480070SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: f4decomp_symbols.json (TESObjectREFR::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;
    const ExtraLock* GetExtraLock() const;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// Where a door teleports to.  src: PC_PDB_2019 DoorTeleportData
class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};

// The lock of the reference, or of the door it teleports to when it has none of its own.
// src: PC_PDB_2019 0x140480070
const ExtraLock* TESObjectREFR::GetExtraLock() const
{
    const ExtraLock* pLock = static_cast<const ExtraLock*>(spExtraList->GetByType(0x2a));
    if (!pLock) {
        DoorTeleportData* pTeleportData = spExtraList->GetTeleport();
        if (pTeleportData) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdoor(pTeleportData->hLinkedDoor);
            if (spdoor) {
                pLock = static_cast<const ExtraLock*>(spdoor->GetExtraData(0x2a));
            }
        }
    }
    return pLock;
}
}   // namespace f4m_140480070

// @f4 0x140480b90
namespace f4m_140480b90 {
// src: PC_PDB_2019 0x140480b90 (Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
// TESObjectREFR::SetSpawnContainer: for a reference whose base object can live in a container, remembers the
// container it spawned in (or clears it when the handle does not resolve to a reference with a container).

// The invalid handle value (BSUntypedPointerHandle's null handle).
extern unsigned int DAT_1438cce04;

// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRHS) : iHandle(aRHS.iHandle) {}

    unsigned int iHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (ENUM_FORM_ID)
enum ENUM_FORM_ID
{
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char unk08[0x1a - 0x08];
    unsigned char formType;   // 1a
    char unk1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

// src: RTTI (BSHandleRefObject: NiRefObject with the handle count in the upper bits of the refcount)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;   // 08
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer& operator=(NiPointer&& arOther)
    {
        T* p = arOther.pObject;
        arOther.pObject = 0;
        pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRefObject.DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;
class TESObjectREFR;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// Reasoned: keeps the reference behind a handle alive while it is used.
template <class T>
struct HandleLock
{
    HandleLock(BSPointerHandle<T>& arHandle) throw()
    {
        NiPointer<T> spLookup;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spLookup);
        spObject = static_cast<NiPointer<T>&&>(spLookup);
    }

    NiPointer<T> spObject;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont);
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// TESObjectREFR::HasContainer (not bound yet)
class TESObjectREFR;
TESContainer* FUN_1404011f0(TESObjectREFR* apRef);

// src: PC_PDB_2019 (OBJ_REFR, reduced)
struct OBJ_REFR
{
    char angleAndLocation[0x20];          // 00 NiPoint3A angle, location
    TESBoundObject* objectReference;      // 20
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont);

    BSHandleRefObject handleRefObject;          // 20
    char unk30[0xc0 - 0x30];
    OBJ_REFR data;                              // c0
    char unkE8[0x100 - 0xe8];
    BSTSmartPointer<ExtraDataList> spExtraList; // 100
};

void TESObjectREFR::SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont)
{
    if (TESContainer::ContainerCanHoldType(ENUM_FORM_ID(data.objectReference->formType)))
    {
        HandleLock<TESObjectREFR> cont(ahCont);
        if (cont.spObject && FUN_1404011f0(cont.spObject))
            spExtraList->SetSpawnContainer(ahCont);
        else
            spExtraList->SetSpawnContainer(BSPointerHandle<TESObjectREFR>());
    }
}
}   // namespace f4m_140480b90
