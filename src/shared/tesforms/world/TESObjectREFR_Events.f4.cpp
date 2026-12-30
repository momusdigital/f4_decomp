// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "TESForm.h"
#include <memory>
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/BGSAttackData.h"

// @f4 0x1404341e0  shared/tesforms/world/TESObjectREFR_Events.cpp:44
namespace ns_REFREventCallbacks_IEventCallback_LoadAndCreate {
namespace BSStringPool { class Entry; }

class BSFixedStringCS {
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString();

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();
        void* pBuffer;
    };
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t UnknownVirtual10() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;

    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        T result = T();
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            result = value;
        arValue = result;
        return eResult;
    }

    // Body rebuilt from the game's out-of-line copy (0x1404666e0).
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pBuffer);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool abShortLength) const
    {
        BSFixedStringCS text;
        BSStorageDefs::ErrorCode result = ReadString(text, abShortLength);
        arString = BSFixedString(text);
        return result;
    }
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject) {
            if (apObject)
                RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

namespace REFREventCallbacks {
    class IEventCallback : public BSIntrusiveRefCounted {
    public:
        virtual ~IEventCallback();
        virtual void UnknownVirtual08() = 0;
        virtual bool Save(BSStorage&) const;
        virtual void UnknownVirtual18() = 0;
        static bool LoadAndCreate(const BSStorage&, BSTSmartPointer<IEventCallback>&);
    protected:
        virtual bool Load(const BSStorage&);
    };

    class IEventCallbackFactory {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Create(BSTSmartPointer<IEventCallback>&) const = 0;
        static IEventCallbackFactory* GetFactory(const char*);
    };
}

// src: PC_PDB_2019 0x1404341e0
bool REFREventCallbacks::IEventCallback::LoadAndCreate(const BSStorage& akStorage,
    BSTSmartPointer<IEventCallback>& arpNewCallback)
{
    arpNewCallback = 0;
    BSFixedString stype;
    bool success = akStorage.ReadString(stype, false) == BSStorageDefs::kSuccess;
    if (success) {
        IEventCallbackFactory* factory = IEventCallbackFactory::GetFactory(stype.QString());
        success = factory != 0;
        if (success) {
            factory->Create(arpNewCallback);
            if (arpNewCallback.pPtr)
                success = arpNewCallback.pPtr->Load(akStorage);
        }
    }
    return success && arpNewCallback.pPtr;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_LoadAndCreate

// @f4 0x140434650  shared/tesforms/world/TESObjectREFR_Events.cpp:2127
namespace ns_TESHitEvent_GetSourceFormID {
// A reference-counted object.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 BSHandleRefObject
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;

class TESObjectWEAP : public TESForm {
};

// src: PC_PDB_2019 TBO_InstanceData
class TBO_InstanceData : public BSHandleRefObject {
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObj;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
                delete pOld;
            }
        }
    }

    T* pObj;
};

// An object paired with its instance data.  src: PC_PDB_2019 BGSObjectInstanceT<T>
template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 0x140dffd80
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 NiPointer<T>
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 BSPointerHandle<T,BSUntypedPointerHandle<21,5> >
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aHandle) { this->iBits = aHandle.iBits; }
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


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<T,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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

// src: PC_PDB_2019 (HitData layout, fields used here)
class HitData {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t ImpactData_spColObj_m_pObject;
    uint64_t unk38;
    BSPointerHandle<TESObjectREFR> hAggressor;  // +0x40
    BSPointerHandle<TESObjectREFR> hTarget;     // +0x44
    BSPointerHandle<TESObjectREFR> hSource;     // +0x48
    BGSAttackData* pAttackData;                          // +0x50
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;  // +0x58
    uint64_t pCriticalEffect;
    uint64_t pHitEffect;
    uint64_t spVATSCommand_pPtr;
    uint64_t pAmmo;
    uint64_t pDamageTypesA;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

// src: PC_PDB_2019 TESHitEvent
class TESHitEvent {
public:
    unsigned int GetSourceFormID() const;

    HitData HitData;                       // +0x0
    NiPointer<TESObjectREFR> spTarget;     // +0xe0
    NiPointer<TESObjectREFR> spCause;      // +0xe8
    void* Material;                        // +0xf0
    // Filled in lazily on first request.
    mutable unsigned int uiSourceFormID;   // +0xf8
    unsigned int uiProjectileFormID;       // +0xfc
    bool bUsesHitData;                     // +0x100
};

// src: PC_PDB_2019 0x140434650
unsigned int TESHitEvent::GetSourceFormID() const
{
    if (bUsesHitData && uiSourceFormID == 0) {
        if (HitData.SourceWeapon.pObject) {
            uiSourceFormID = HitData.SourceWeapon.pObject->iFormID;
        } else {
            NiPointer<Actor> spaggressor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(HitData.hAggressor, spaggressor);
            if (spaggressor) {
                BGSObjectInstanceT<TESObjectWEAP> UnArmedWeapInst = spaggressor->GetUnarmedWeapon();
                if (UnArmedWeapInst.pObject) {
                    uiSourceFormID = UnArmedWeapInst.pObject->iFormID;
                }
            }
        }
    }
    return uiSourceFormID;
}
}   // namespace ns_TESHitEvent_GetSourceFormID

// @f4 0x140434d40  shared/tesforms/world/TESObjectREFR_Events.cpp:327
namespace ns_TESObjectREFR_Events_SendBookRead {




struct TESBookReadEvent {
    TESBookReadEvent(const NiPointer<TESObjectREFR>& ref, uint32_t baseID, uint16_t uniqueID) : hRef(ref), uiBaseID(baseID), usUniqueID(uniqueID) {}

    NiPointer<TESObjectREFR> hRef;
    uint32_t uiBaseID;
    uint16_t usUniqueID;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<TESBookReadEvent>* QSource_TESBookReadEvent();

namespace TESObjectREFR_Events {

    void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, uint16_t ausUniqueID, uint32_t auiBaseID);

    // src: PC_PDB_2019 0x140434d40
    void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, uint16_t ausUniqueID, uint32_t auiBaseID)
    {
        TESBookReadEvent event(ahRef, auiBaseID, ausUniqueID);
        QSource_TESBookReadEvent()->Notify(event);
    }

}  // namespace TESObjectREFR_Events
}   // namespace ns_TESObjectREFR_Events_SendBookRead

// @f4 0x140434db0  shared/tesforms/world/TESObjectREFR_Events.cpp:334
namespace ns_TESObjectREFR_Events_RegisterForCellAttachDetach {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellAttachDetachEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellAttachDetachEvent> {
public:
    // BSTEventSource<TESCellAttachDetachEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<TESCellAttachDetachEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellAttachDetachEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellAttachDetachEvent>* QSource_TESCellAttachDetachEvent();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* apSink)
{
    MemoryContextScope context(103);
    QSource_TESCellAttachDetachEvent()->RegisterSink(apSink);
}

}
}   // namespace ns_TESObjectREFR_Events_RegisterForCellAttachDetach

// @f4 0x140434ea0  shared/tesforms/world/TESObjectREFR_Events.cpp:357
namespace ns_TESObjectREFR_Events_RegisterForCellFullyLoaded {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellFullyLoadedEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellFullyLoadedEvent> {
public:
    // BSTEventSource<TESCellFullyLoadedEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<TESCellFullyLoadedEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellFullyLoadedEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellFullyLoadedEvent>* QSource_TESCellFullyLoadedEvent();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* apSink)
{
    MemoryContextScope context(103);
    QSource_TESCellFullyLoadedEvent()->RegisterSink(apSink);
}

}
}   // namespace ns_TESObjectREFR_Events_RegisterForCellFullyLoaded

// @f4 0x140434f60  shared/tesforms/world/TESObjectREFR_Events.cpp:379
namespace ns_TESObjectREFR_Events_RegisterForCellReadyToApplyDecals {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class TESCellReadyToApplyDecalsEvent;

// src: RTTI
template <>
class BSTEventSource<TESCellReadyToApplyDecalsEvent> {
public:
    // BSTEventSource<TESCellReadyToApplyDecalsEvent>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<TESCellReadyToApplyDecalsEvent>* sink);
};

// `anonymous namespace'::QSource<TESCellReadyToApplyDecalsEvent>: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<TESCellReadyToApplyDecalsEvent>* QSource_TESCellReadyToApplyDecalsEvent();

namespace TESObjectREFR_Events {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent>* apSink)
{
    MemoryContextScope context(103);
    QSource_TESCellReadyToApplyDecalsEvent()->RegisterSink(apSink);
}

}
}   // namespace ns_TESObjectREFR_Events_RegisterForCellReadyToApplyDecals

// @f4 0x140435280  shared/tesforms/world/TESObjectREFR_Events.cpp:672
namespace ns_TESObjectREFR_Events_SendCommandModeEnter {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESCommandModeEnterEvent();
extern void BSTEventSource_TESCommandModeEnterEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendCommandModeEnter(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESCommandModeEnterEvent_Notify(QSource_TESCommandModeEnterEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendCommandModeEnter

// @f4 0x140435340  shared/tesforms/world/TESObjectREFR_Events.cpp:693
namespace ns_TESObjectREFR_Events_SendCommandModeExit {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESCommandModeExitEvent();
extern void BSTEventSource_TESCommandModeExitEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendCommandModeExit(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESCommandModeExitEvent_Notify(QSource_TESCommandModeExitEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendCommandModeExit

// @f4 0x1404359b0  shared/tesforms/world/TESObjectREFR_Events.cpp:563
namespace ns_TESObjectREFR_Events_SendEnterBleedout {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESEnterBleedoutEvent();
extern void BSTEventSource_TESEnterBleedoutEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEnterBleedout(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESEnterBleedoutEvent_Notify(QSource_TESEnterBleedoutEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendEnterBleedout

// @f4 0x140435a70  shared/tesforms/world/TESObjectREFR_Events.cpp:585
namespace ns_TESObjectREFR_Events_SendEnterSneaking {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESEnterSneakingEvent();
extern void BSTEventSource_TESEnterSneakingEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEnterSneaking(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESEnterSneakingEvent_Notify(QSource_TESEnterSneakingEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendEnterSneaking

// @f4 0x140435b30  shared/tesforms/world/TESObjectREFR_Events.cpp:607
namespace ns_TESObjectREFR_Events_SendEscortWaitStart {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESEscortWaitStartEvent();
extern void BSTEventSource_TESEscortWaitStartEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEscortWaitStart(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESEscortWaitStartEvent_Notify(QSource_TESEscortWaitStartEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendEscortWaitStart

// @f4 0x140435bf0  shared/tesforms/world/TESObjectREFR_Events.cpp:628
namespace ns_TESObjectREFR_Events_SendEscortWaitStop {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESEscortWaitStopEvent();
extern void BSTEventSource_TESEscortWaitStopEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendEscortWaitStop(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESEscortWaitStopEvent_Notify(QSource_TESEscortWaitStopEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendEscortWaitStop

// @f4 0x1404361a0  shared/tesforms/world/TESObjectREFR_Events.cpp:862
namespace ns_TESObjectREFR_Events_SendHit_HitData {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

class TESObjectREFR
{
public:
    char pad[0x20];
    BSHandleRefObject handleRefObject;   // 0x20
};

class TESObjectREFRPtr
{
public:
    TESObjectREFRPtr() : pObject(0) {}
    ~TESObjectREFRPtr()
    {
        if (pObject)
        {
            BSHandleRefObject* h = &pObject->handleRefObject;
            long count = _InterlockedExchangeAdd(&h->refCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                h->DeleteThis();
        }
    }
    TESObjectREFR* pObject;
};

class HitData
{
public:
    HitData(const HitData& akOther);
    ~HitData();
    char data[0xE0];
};

class TESHitEvent
{
public:
    TESHitEvent(const HitData& d) : Data(d), spTarget(), spCause(), Material(), iSourceFormID(0), iProjectileFormID(0), bUsesHitData(true) {}
    HitData Data;                   // 0x00
    TESObjectREFRPtr spTarget;      // 0xE0
    TESObjectREFRPtr spCause;       // 0xE8
    BSFixedString Material;         // 0xF0
    uint32_t iSourceFormID;         // 0xF8
    uint32_t iProjectileFormID;     // 0xFC
    bool bUsesHitData;              // 0x100
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

BSTEventSource<TESHitEvent>& QSource_TESHitEvent();

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404361a0
    void SendHit(const HitData& arHitData);
}

// src: PC_PDB_2019 0x1404361a0
void TESObjectREFR_Events::SendHit(const HitData& arHitData)
{
    TESHitEvent kEvent(arHitData);
    QSource_TESHitEvent().Notify(kEvent);
}
}   // namespace ns_TESObjectREFR_Events_SendHit_HitData

// @f4 0x1404365f0  shared/tesforms/world/TESObjectREFR_Events.cpp:957
namespace ns_TESObjectREFR_Events_SendInitScript {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESInitScriptEvent();
extern void BSTEventSource_TESInitScriptEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendInitScript(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESInitScriptEvent_Notify(QSource_TESInitScriptEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendInitScript

// @f4 0x140436e10  shared/tesforms/world/TESObjectREFR_Events.cpp:1177
namespace ns_TESObjectREFR_Events_SendPickpocketFailed {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESPickpocketFailedEvent();
extern void BSTEventSource_TESPickpocketFailedEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendPickpocketFailed(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESPickpocketFailedEvent_Notify(QSource_TESPickpocketFailedEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendPickpocketFailed

// @f4 0x140437140  shared/tesforms/world/TESObjectREFR_Events.cpp:1290
namespace ns_TESObjectREFR_Events_SendReset {

struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESResetEvent();
extern void BSTEventSource_TESResetEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendReset(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESResetEvent_Notify(QSource_TESResetEvent(), &copy);
}

}   // namespace ns_TESObjectREFR_Events_SendReset

// @f4 0x1404380e0  shared/tesforms/world/TESObjectREFR_Events.cpp:1739




void* QSource_TESSwitchRaceCompleteEvent();
void BSTEventSource_TESSwitchRaceCompleteEvent_Notify(void* manager, const NiPointer<TESObjectREFR>& ref);

void TESObjectREFR_Events_SendSwitchRaceCompleteEvent(const NiPointer<TESObjectREFR>& ref)
{
    NiPointer<TESObjectREFR> copy(ref);
    BSTEventSource_TESSwitchRaceCompleteEvent_Notify(QSource_TESSwitchRaceCompleteEvent(), copy);
}

// @f4 0x140438460  shared/tesforms/world/TESObjectREFR_Events.cpp:1826
namespace ns_TESObjectREFR_Events_SendActorForOnPCDialogueTarget {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_TESOnPCDialogueTargetEvent();
extern void BSTEventSource_TESOnPCDialogueTargetEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendActorForOnPCDialogueTarget(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_TESOnPCDialogueTargetEvent_Notify(QSource_TESOnPCDialogueTargetEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendActorForOnPCDialogueTarget

// @f4 0x1404385e0  shared/tesforms/world/TESObjectREFR_Events.cpp:1870
namespace ns_TESObjectREFR_Events_SendOnPlayerHealTeammate {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnPlayerHealTeammateEvent();
extern void BSTEventSource_BGSOnPlayerHealTeammateEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerHealTeammate(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnPlayerHealTeammateEvent_Notify(QSource_BGSOnPlayerHealTeammateEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerHealTeammate

// @f4 0x1404386a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1891
namespace ns_TESObjectREFR_Events_SendOnPlayerCompanionDismiss {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnPlayerCompanionDismiss();
extern void BSTEventSource_BGSOnPlayerCompanionDismiss_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerCompanionDismiss(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnPlayerCompanionDismiss_Notify(QSource_BGSOnPlayerCompanionDismiss(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerCompanionDismiss

// @f4 0x140438880  shared/tesforms/world/TESObjectREFR_Events.cpp:1954
namespace ns_TESObjectREFR_Events_SendOnPlayerCreateRobot {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnPlayerCreateRobotEvent();
extern void BSTEventSource_BGSOnPlayerCreateRobotEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerCreateRobot(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnPlayerCreateRobotEvent_Notify(QSource_BGSOnPlayerCreateRobotEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerCreateRobot

// @f4 0x140438b30  shared/tesforms/world/TESObjectREFR_Events.cpp:2040
namespace ns_TESObjectREFR_Events_SendOnPlayerEnterVertibird {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnPlayerEnterVertibirdEvent();
extern void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerEnterVertibird(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnPlayerEnterVertibirdEvent_Notify(QSource_BGSOnPlayerEnterVertibirdEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerEnterVertibird

// @f4 0x140438bf0  shared/tesforms/world/TESObjectREFR_Events.cpp:2061
namespace ns_TESObjectREFR_Events_SendOnPlayerUseWorkBench {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnPlayerUseWorkBenchEvent();
extern void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnPlayerUseWorkBench(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnPlayerUseWorkBenchEvent_Notify(QSource_BGSOnPlayerUseWorkBenchEvent(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerUseWorkBench

// @f4 0x140438cb0  shared/tesforms/world/TESObjectREFR_Events.cpp:2082
namespace ns_TESObjectREFR_Events_SendOnSpeechChallengeAvailable {
struct NiRefObject
{
    virtual void field_00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void AddRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject base;
};

struct ObjectRef
{
    TESObjectREFR* pointer;

    ObjectRef(const ObjectRef& other) : pointer(other.pointer)
    {
        Attach(other.pointer);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->base.AddRef();
        pointer = object;
    }

    ~ObjectRef()
    {
        if (pointer)
            pointer->base.Release();
    }
};

struct Manager;

extern Manager* QSource_BGSOnSpeechChallengeAvailable();
extern void BSTEventSource_BGSOnSpeechChallengeAvailable_Notify(Manager* manager, ObjectRef* reference);

// Passes the address of a copy of a counted reference to a call on the manager.
void TESObjectREFR_Events_SendOnSpeechChallengeAvailable(const ObjectRef* reference)
{
    ObjectRef copy(*reference);
    BSTEventSource_BGSOnSpeechChallengeAvailable_Notify(QSource_BGSOnSpeechChallengeAvailable(), &copy);
}
}   // namespace ns_TESObjectREFR_Events_SendOnSpeechChallengeAvailable

// @f4 0x1404666e0  bssystem/BSStorage.h:197
namespace ns_BSStorage_ReadString_BSFixedStringCS {

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* GetBuffer() const { return pBuffer; }

    private:
        void* pBuffer;
    };
};

namespace BSStringPool
{
    struct Entry;
}

class BSFixedStringCS
{
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator<<(const char* value);

private:
    BSStringPool::Entry* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& value) const
    {
        T stored;
        BSStorageDefs::ErrorCode result = Read(sizeof(stored), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess)
            value = stored;
        return result;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const;

private:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 0x1404666e0
BSStorageDefs::ErrorCode BSStorage::ReadString(BSFixedStringCS& arkValue, bool abUseShortStrLen) const
{
    unsigned int length = 0;
    BSStorageDefs::ErrorCode result;
    if (abUseShortStrLen) {
        unsigned short shortLength = 0;
        result = ReadValue(shortLength);
        length = shortLength;
    } else {
        result = ReadValue(length);
    }

    if (result == BSStorageDefs::kSuccess) {
        if (length) {
            MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetBuffer());
            result = Read(length, reinterpret_cast<unsigned char*>(pbuffer));
            pbuffer[length] = '\0';
            arkValue << pbuffer;
        } else {
            arkValue = BSFixedStringCS::QEmptyString();
        }
    }
    return result;
}
}   // namespace ns_BSStorage_ReadString_BSFixedStringCS
