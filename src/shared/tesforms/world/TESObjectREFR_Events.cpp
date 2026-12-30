// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/RefCount.h"
#include "shared/RefCounted.h"
#include "shared/Scratch.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"

// @f4 0x140433f90  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectREFR_Events_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140433fb0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectREFR_Events_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectREFR_Events_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140433ff0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectREFR_Events_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140434000  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140434050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Events_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Events_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_4b841932_operator_call

// @f4 0x1404340a0  shared/tesforms/world/TESObjectREFR_Events.cpp:27
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallback).
struct REFREventCallbacks_IEventCallback {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallback (src: RTTI .?AVIEventCallback@REFREventCallbacks@@)
extern const void* const REFREventCallbacks_IEventCallback_vftable[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallback with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallback(REFREventCallbacks_IEventCallback* object)
{
    object->vtable = REFREventCallbacks_IEventCallback_vftable;
}

// @f4 0x1404340c0  shared/tesforms/world/TESObjectREFR_Events.cpp:34
namespace ns_REFREventCallbacks_IEventCallback_Save {
// addr: 0x1404340c0
// src: PC_PDB_2019 0x1404340c0
// src: public symbol name, PC_PDB_2019 0x1404340c0

// Saves the callback's event string: a 4-byte length prefix followed by its bytes.

// BSStorageDefs::StreamBuffer
struct StreamBuffer
{
    char* Capacity;
    size_t Buffer;
    char* pHead;
};

// BSStorage
struct BSStorage
{
    virtual int FUN_slot0() = 0;
    virtual int FUN_slot1() = 0;
    virtual int FUN_slot2() = 0;
    virtual int FUN_slot3() = 0;
    virtual int FUN_slot4() = 0;
    virtual int Write(uint64_t uiSize, const uint8_t* pData) = 0;

    uint64_t unk08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    // PrepareStreamBuffer
    int BSStorage_PrepareStreamBuffer(uint64_t uiSize) throw();
    // Write<uint32_t>
    int BSStorage_Write_unsigned_int(uint32_t uiValue) throw();
};

// BSFixedString
struct LocalBSFixedString
{
    // QString
    const char* BSFixedString_QString() const throw();
};

// REFREventCallbacks::IEventCallback
struct IEventCallback
{
    virtual ~IEventCallback();
    virtual void func1() = 0;
    virtual bool Save(BSStorage& arkStorage) const;
    virtual LocalBSFixedString& GetString() const;

    bool REFREventCallbacks_IEventCallback_Save(BSStorage& arkStorage) const throw();
};

bool IEventCallback::REFREventCallbacks_IEventCallback_Save(BSStorage& arkStorage) const throw()
{
    const char* text = GetString().BSFixedString_QString();

    unsigned int length = text ? (unsigned int)strlen(text) : 0;

    int eResult;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer)
    {
        eResult = arkStorage.BSStorage_PrepareStreamBuffer((size_t)length + 4);
        if (eResult == 0)
        {
            StreamBuffer* pBuffer = arkStorage.upStreamBuffer;

            unsigned int slen = text ? (unsigned int)strlen(text) : 0;

            *reinterpret_cast<uint32_t*>(pBuffer->pHead) = slen;
            pBuffer->pHead += 4;

            if (slen)
            {
                size_t n = slen;
                memcpy_s(pBuffer->pHead,
                         pBuffer->Capacity + pBuffer->Buffer - pBuffer->pHead,
                         text, slen);
                pBuffer->pHead += n;
            }
        }
    }
    else
    {
        eResult = arkStorage.BSStorage_Write_unsigned_int(length);
        if (eResult == 0 && length)
            eResult = arkStorage.Write(length, reinterpret_cast<const uint8_t*>(text));
    }

    return eResult == 0;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_Save

// @f4 0x140434350  shared/tesforms/world/TESObjectREFR_Events.cpp:71
// Always true (a trivial override).
bool REFREventCallbacks_IEventCallback_Load()
{
    return true;
}

// @f4 0x140434360  shared/tesforms/world/TESObjectREFR_Events.cpp:78
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallbackFactory).
struct REFREventCallbacks_IEventCallbackFactory {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallbackFactory (src: RTTI .?AVIEventCallbackFactory@REFREventCallbacks@@)
extern const void* const REFREventCallbacks_IEventCallbackFactory_vftable[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallbackFactory with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallbackFactory(REFREventCallbacks_IEventCallbackFactory* object)
{
    object->vtable = REFREventCallbacks_IEventCallbackFactory_vftable;
}

// @f4 0x140434380  shared/tesforms/world/TESObjectREFR_Events.cpp:85
namespace ns_REFREventCallbacks_IEventCallbackFactory_GetFactory {
// src: PC_PDB_2019 0x140434380 (symbol map: REFREventCallbacks::IEventCallbackFactory::GetFactory(char const*);
//      the factories form a list headed by pHead, compared with _strnicmp over 0x50 characters)

namespace REFREventCallbacks
{
    // src: RTTI
    class IEventCallbackFactory
    {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Slot08();
        virtual const char* GetName() const;
        virtual IEventCallbackFactory* GetNext() const;

        static IEventCallbackFactory* GetFactory(const char* name);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead;

namespace REFREventCallbacks
{
    IEventCallbackFactory* IEventCallbackFactory::GetFactory(const char* apType)
    {
        IEventCallbackFactory* result = 0;
        IEventCallbackFactory* factory = pHead;
        while (factory) {
            if (_strnicmp(factory->GetName(), apType, 0x50) == 0) {
                result = factory;
                break;
            }
            factory = factory->GetNext();
        }
        return result;
    }
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_GetFactory

// @f4 0x140434400  shared/tesforms/world/TESObjectREFR_Events.cpp:106
namespace ns_REFREventCallbacks_IEventCallbackFactory_RegisterFactory {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t count);

namespace REFREventCallbacks
{
    class IEventCallbackFactory
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual const char* GetName() = 0;                              // 0x10
        virtual IEventCallbackFactory* GetNext() = 0;                   // 0x18
        virtual void SetNext(IEventCallbackFactory* apNext) = 0;        // 0x20

    protected:
        static void RegisterFactory(IEventCallbackFactory* apFactory);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead;   // pHead

// src: PC_PDB_2019 0x140434400
void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(IEventCallbackFactory* apFactory)
{
    for (IEventCallbackFactory* it = pHead; it; it = it->GetNext())
    {
        const char* newName = apFactory->GetName();
        if (_strnicmp(it->GetName(), newName, 80) == 0)
            return;
    }
    apFactory->SetNext(pHead);
    pHead = apFactory;
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_RegisterFactory

// @f4 0x140434490  shared/tesforms/world/TESObjectREFR_Events.cpp:130
namespace ns_REFREventCallbacks_IEventCallbackFactory_UnregisterFactory {
// An intrusive-list node: the first three virtuals occupy the vtable slots the engine reserves;
// GetNext (slot 3) walks the list and SetNext (slot 4) relinks it.  The call offsets in the
// original routine fix the slots, so the stand-in keeps them explicit.
struct IEventCallbackFactory {
    virtual void reserved0() = 0;
    virtual void Create() = 0;
    virtual void GetCallbackType() = 0;
    virtual IEventCallbackFactory* GetNext() = 0;
    virtual void SetNext(IEventCallbackFactory* next) = 0;
};

extern IEventCallbackFactory* pHead;

// REFREventCallbacks_IEventCallbackFactory_UnregisterFactory: unlink target from the intrusive list rooted at pHead.
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(IEventCallbackFactory* apFactory) {
    IEventCallbackFactory* prev = pHead;
    IEventCallbackFactory* cur = prev;
    if (prev == nullptr) return;

    while (cur != nullptr) {
        if (cur == apFactory) {
            if (cur == pHead) {
                pHead = cur->GetNext();
            } else {
                prev->SetNext(cur->GetNext());
            }
            return;
        }
        prev = cur;
        cur = cur->GetNext();
    }
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_UnregisterFactory

// @f4 0x140434510  shared/tesforms/world/TESObjectREFR_Events.cpp:2091
namespace ns_TESHitEvent_GetTarget {
struct LocalId
{
    uint32_t v;
    LocalId() {}
    LocalId(const LocalId& o) : v(o.v) {}
};

class TESObjectREFR;
struct TESHitEvent
{
    char pad00[0x44];
    LocalId HitData_hTarget;        // 0x44
    char pad48[0xe0 - 0x48];
    void* spTarget;           // 0xe0
    char pade8[0x100 - 0xe8];
    bool bUsesHitData;           // 0x100

    void* TESHitEvent_GetTarget();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(LocalId id, void** out);

void* TESHitEvent::TESHitEvent_GetTarget()
{
    if (bUsesHitData)
    {
        void** slot = &spTarget;
        if (!*slot)
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(HitData_hTarget, slot);
    }
    return spTarget;
}
}   // namespace ns_TESHitEvent_GetTarget

// @f4 0x140434560  shared/tesforms/world/TESObjectREFR_Events.cpp:2101
namespace ns_TESHitEvent_GetCause {

// Opaque handle used by the pointer-handle manager. // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int Bits;
};

// TESHitEvent layout up to the hit-data flag. // src: PDB 1.10.155
struct TESHitEvent
{
    char HitDataPrefix[0x40];
    BSPointerHandle HitAggressor; // HitData.hAggressor.iBits
    char HitDataRest[0x9c];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    char Material[8];
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    bool bUsesHitData;
    TESObjectREFR* GetCause();
};

// Resolves a pointer handle into a smart pointer. // src: PDB 1.10.155
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* handle, TESObjectREFR** result);

// TESHitEvent::GetCause // src: PDB 1.10.155
TESObjectREFR* TESHitEvent::GetCause()
{
    if (bUsesHitData)
    {
        if (spCause == nullptr)
        {
            BSPointerHandle handle;
            handle.Bits = HitAggressor.Bits;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spCause);
        }
    }
    return spCause;
}
}   // namespace ns_TESHitEvent_GetCause

// @f4 0x1404345b0  shared/tesforms/world/TESObjectREFR_Events.cpp:2111
namespace ns_TESHitEvent_GetMaterial {
struct TESHitEvent;
struct BGSMaterialType;

struct TESHitEvent
{
    uint8_t pad0[0xcc];
    int HitData_uiMaterial; // +0xcc
    uint8_t padd0[0x20];
    void* Material; // +0xf0
    uint8_t padf8[0x8];
    unsigned char bUsesHitData; // +0x100
    void* GetMaterial();
};

struct BGSMaterialType
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
BGSMaterialType* BGSMaterialType_GetMaterialFromID(int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* TESHitEvent::GetMaterial()
{
    if (bUsesHitData != 0)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        if (Material == BSFixedString_QEmptyString_empty)
        {
            BGSMaterialType* result3 = BGSMaterialType_GetMaterialFromID(HitData_uiMaterial);
            if (result3 != 0)
            {
                BSFixedString_operator_assign(&Material, &result3->m60);
            }
        }
    }
    return &Material;
}
}   // namespace ns_TESHitEvent_GetMaterial

// @f4 0x140434740  shared/tesforms/world/TESObjectREFR_Events.cpp:2155
// What the lookup returns: the cached value sits at +0x14.  src: reasoned name
struct LookupResult
{
    uint8_t m_uiUnk00[0x14];
    uint32_t m_uiValue;  // 0x14
};

extern "C" LookupResult* TESObjectWEAP_GetProjectile(void* pSource, void* pKey, void* pContext);

// The object whose cached value this reads.  src: reasoned name
struct CachedValue
{
    uint8_t m_uiUnk000[0x58];
    void* m_pSource;   // 0x58
    void* m_pContext;  // 0x60
    uint8_t m_uiUnk068[0x80 - 0x68];
    void* m_pKey;      // 0x80
    uint8_t m_uiUnk088[0xfc - 0x88];
    uint32_t m_uiCached;  // 0xfc
    bool m_bValid;        // 0x100

    uint32_t GetValue();
};

// Returns the cached value, resolving it once when the object is valid and the
// cache is still empty.  src: reasoned name
uint32_t CachedValue::GetValue()
{
    if (!m_bValid || m_uiCached != 0)
        return m_uiCached;
    if (m_pSource != NULL && m_pKey != NULL)
    {
        LookupResult* pResult = TESObjectWEAP_GetProjectile(m_pSource, m_pKey, m_pContext);
        if (pResult != NULL)
            m_uiCached = pResult->m_uiValue;
    }
    return m_uiCached;
}

// @f4 0x1404347b0  shared/tesforms/world/TESObjectREFR_Events.cpp:173
struct Object;
struct Owner;
Owner* QSource_BGSEventProcessedEvent(Object* object);
void BSTEventSource_BGSEventProcessedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEventProcessed(Object* object)
{
    BSTEventSource_BGSEventProcessedEvent_RegisterSink(QSource_BGSEventProcessedEvent(object), object);
}

// @f4 0x1404347e0  shared/tesforms/world/TESObjectREFR_Events.cpp:180
namespace ns_TESObjectREFR_Events_UnregisterForEventProcessed {
struct Object;
struct Owner;
Owner* QSource_BGSEventProcessedEvent(Object* object);
void BSTEventSource_BGSEventProcessedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEventProcessed(Object* apSink)
{
    BSTEventSource_BGSEventProcessedEvent_UnregisterSink(QSource_BGSEventProcessedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEventProcessed

// @f4 0x140434810  shared/tesforms/world/TESObjectREFR_Events.cpp:188
namespace ns_TESObjectREFR_Events_SendEventProcessed {
struct BGSEventProcessedEvent {
    uint32_t uiEventID;     // 00
    bool bStartedQuest;        // 04
};
// Get the manager.
void* QSource_BGSEventProcessedEvent();
void BSTEventSource_BGSEventProcessedEvent_Notify(void* manager, const BGSEventProcessedEvent* key);

void TESObjectREFR_Events_SendEventProcessed(uint32_t auiEventID, bool abStartedQuest)
{
    BGSEventProcessedEvent key;
    key.uiEventID = auiEventID;
    key.bStartedQuest = abStartedQuest;
    BSTEventSource_BGSEventProcessedEvent_Notify(QSource_BGSEventProcessedEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendEventProcessed

// @f4 0x140434840  shared/tesforms/world/TESObjectREFR_Events.cpp:195
struct Object;
struct Owner;
Owner* QSource_TerminalMenuItemRunEvent(Object* object);
void BSTEventSource_TerminalMenuItemRunEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(Object* object)
{
    BSTEventSource_TerminalMenuItemRunEvent_RegisterSink(QSource_TerminalMenuItemRunEvent(object), object);
}

// @f4 0x140434870  shared/tesforms/world/TESObjectREFR_Events.cpp:202
namespace ns_TESObjectREFR_Events_UnregisterForTerminalMenuItemRun {
struct Object;
struct Owner;
Owner* QSource_TerminalMenuItemRunEvent(Object* object);
void BSTEventSource_TerminalMenuItemRunEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(Object* apSink)
{
    BSTEventSource_TerminalMenuItemRunEvent_UnregisterSink(QSource_TerminalMenuItemRunEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTerminalMenuItemRun

// @f4 0x1404348a0  shared/tesforms/world/TESObjectREFR_Events.cpp:213
namespace ns_TESObjectREFR_Events_SendTerminalMenuItemRun {
extern "C" void* QSource_TerminalMenuItemRunEvent();
extern "C" void BSTEventSource_TerminalMenuItemRunEvent_Notify(void* self, void* arg);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Arg {
    RefCounted* ptr;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

extern "C" void TESObjectREFR_Events_SendTerminalMenuItemRun(uint32_t auiTerminalFormID, uint16_t ausMenuItemID, void* arTargetRef, Arg* arspCallback)
{
    RefCounted* obj = arspCallback->ptr;
    Arg local;
    local.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
    }
    local.unk08 = arTargetRef;
    local.unk10 = auiTerminalFormID;
    local.unk14 = ausMenuItemID;
    void* result = QSource_TerminalMenuItemRunEvent();
    BSTEventSource_TerminalMenuItemRunEvent_Notify(result, &local);
    RefCounted* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTerminalMenuItemRun

// @f4 0x140434900  shared/tesforms/world/TESObjectREFR_Events.cpp:220
struct Object;
struct Owner;
Owner* QSource_TESActivateEvent(Object* object);
void BSTEventSource_TESActivateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActivate(Object* object)
{
    BSTEventSource_TESActivateEvent_RegisterSink(QSource_TESActivateEvent(object), object);
}

// @f4 0x140434930  shared/tesforms/world/TESObjectREFR_Events.cpp:227
namespace ns_TESObjectREFR_Events_UnregisterForActivate {
struct Object;
struct Owner;
Owner* QSource_TESActivateEvent(Object* object);
void BSTEventSource_TESActivateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActivate(Object* apSink)
{
    BSTEventSource_TESActivateEvent_UnregisterSink(QSource_TESActivateEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActivate

// @f4 0x140434960  shared/tesforms/world/TESObjectREFR_Events.cpp:235
namespace ns_TESObjectREFR_Events_SendActivate {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESActivateEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESActivateEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendActivate(SmartPointer& ahObjectActivated, SmartPointer& ahActionRef)
{
    SmartPointer pair[2] = { ahObjectActivated, ahActionRef };
    BSTEventSource_TESActivateEvent_Notify(QSource_TESActivateEvent(ahObjectActivated, ahActionRef), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendActivate

// @f4 0x140434a00  shared/tesforms/world/TESObjectREFR_Events.cpp:242
struct Object;
struct Owner;
Owner* QSource_TESExitFurnitureEvent(Object* object);
void BSTEventSource_TESExitFurnitureEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForExitFurniture(Object* object)
{
    BSTEventSource_TESExitFurnitureEvent_RegisterSink(QSource_TESExitFurnitureEvent(object), object);
}

// @f4 0x140434a30  shared/tesforms/world/TESObjectREFR_Events.cpp:249
namespace ns_TESObjectREFR_Events_UnregisterForExitFurniture {
struct Object;
struct Owner;
Owner* QSource_TESExitFurnitureEvent(Object* object);
void BSTEventSource_TESExitFurnitureEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForExitFurniture(Object* apSink)
{
    BSTEventSource_TESExitFurnitureEvent_UnregisterSink(QSource_TESExitFurnitureEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForExitFurniture

// @f4 0x140434a60  shared/tesforms/world/TESObjectREFR_Events.cpp:257
namespace ns_TESObjectREFR_Events_SendExitFurniture {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESExitFurnitureEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESExitFurnitureEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendExitFurniture(SmartPointer& aspFurnitureExited, SmartPointer& aspActionRef)
{
    SmartPointer pair[2] = { aspFurnitureExited, aspActionRef };
    BSTEventSource_TESExitFurnitureEvent_Notify(QSource_TESExitFurnitureEvent(aspFurnitureExited, aspActionRef), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendExitFurniture

// @f4 0x140434b00  shared/tesforms/world/TESObjectREFR_Events.cpp:264
struct Object;
struct Owner;
Owner* QSource_TESActiveEffectApplyRemoveEvent(Object* object);
void BSTEventSource_TESActiveEffectApplyRemoveEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(Object* object)
{
    BSTEventSource_TESActiveEffectApplyRemoveEvent_RegisterSink(QSource_TESActiveEffectApplyRemoveEvent(object), object);
}

// @f4 0x140434b30  shared/tesforms/world/TESObjectREFR_Events.cpp:271
namespace ns_TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent {
struct Object;
struct Owner;
Owner* QSource_TESActiveEffectApplyRemoveEvent(Object* object);
void BSTEventSource_TESActiveEffectApplyRemoveEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(Object* apSink)
{
    BSTEventSource_TESActiveEffectApplyRemoveEvent_UnregisterSink(QSource_TESActiveEffectApplyRemoveEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent

// @f4 0x140434b60  shared/tesforms/world/TESObjectREFR_Events.cpp:281
namespace ns_TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent {
struct Object;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    TESObjectREFR* m0;
};


struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object8
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct StackObj20
{
    Object7* m0;
    Object5* m8;
    unsigned short m10;
    unsigned char m12;
};


void* QSource_TESActiveEffectApplyRemoveEvent(Object*, Object3*, unsigned short, unsigned char);
void* BSTEventSource_TESActiveEffectApplyRemoveEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(Object* ahCaster, Object3* ahTarget, unsigned short auiUniqueID, bool abIsApplied)
{
    StackObj20 tmp;
    tmp.m0 = (Object7*)ahCaster->m0;
    void* value2 = ahCaster->m0;
    if (ahCaster->m0 != 0)
    {
        void* value = ahCaster->m0;
        _InterlockedIncrement((long*)&ahCaster->m0->m_uiRefCount);
        value2 = value;
    }
    tmp.m0 = (Object7*)value2;
    tmp.m8 = (Object5*)ahTarget->m0;
    void* value4 = ahTarget->m0;
    if (ahTarget->m0 != 0)
    {
        void* value3 = ahTarget->m0;
        _InterlockedIncrement((long*)&ahTarget->m0->m28);
        value4 = value3;
    }
    tmp.m8 = (Object5*)value4;
    tmp.m10 = auiUniqueID;
    tmp.m12 = abIsApplied;
    void* result = QSource_TESActiveEffectApplyRemoveEvent(ahCaster, ahTarget, auiUniqueID, abIsApplied);
    BSTEventSource_TESActiveEffectApplyRemoveEvent_Notify(result, &tmp);
    if (tmp.m8 != 0)
    {
        Object6* sub = (Object6*)&tmp.m8->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    int value13 = -1;
    if (tmp.m0 != 0)
    {
        Object8* sub2 = (Object8*)&tmp.m0->m20;
        value13 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, value13) - 1;
        if ((value13 & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent

// @f4 0x140434c10  shared/tesforms/world/TESObjectREFR_Events.cpp:288
struct Entry;
struct EntryRegistry;

EntryRegistry* QSource_TESActorLocationChangeEvent();
void BSTEventSource_TESActorLocationChangeEvent_RegisterSink(EntryRegistry* registry, Entry* entry);

void TESObjectREFR_Events_RegisterForActorLocationChange(Entry* entry)
{
    BSTEventSource_TESActorLocationChangeEvent_RegisterSink(QSource_TESActorLocationChangeEvent(), entry);
}

// @f4 0x140434c40  shared/tesforms/world/TESObjectREFR_Events.cpp:295
namespace ns_TESObjectREFR_Events_UnregisterForActorLocationChange {
struct Object;
struct Owner;
Owner* QSource_TESActorLocationChangeEvent(Object* object);
void BSTEventSource_TESActorLocationChangeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActorLocationChange(Object* apSink)
{
    BSTEventSource_TESActorLocationChangeEvent_UnregisterSink(QSource_TESActorLocationChangeEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActorLocationChange

// @f4 0x140434c70  shared/tesforms/world/TESObjectREFR_Events.cpp:304
namespace ns_TESObjectREFR_Events_SendActorLocationChange {
class BGSLocation;
// addr: 0x140434c70
// src: reasoned from the disassembly of the location change dispatch

struct NiRefObject
{
	virtual void Unk00();
	virtual void DeleteThis();
	long m_uiRefCount;
};

struct Obj
{
	uint8_t         pad[0x20];
	NiRefObject handle;
};

struct Event
{
	Obj* ref;
	void*          first;
	void*          second;
};

struct TESActorLocationChangeEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESActorLocationChangeEvent>
{
	void Notify(const TESActorLocationChangeEvent& a_event);
};

BSTEventSource<TESActorLocationChangeEvent>* QSource_TESActorLocationChangeEvent();

void TESObjectREFR_Events_SendActorLocationChange(Obj** ahRef, BGSLocation* apOldLoc, BGSLocation* apNewLoc)
{
	Event ev;
	Obj* p = *ahRef;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.m_uiRefCount);
	ev.ref = p;
	ev.first = apOldLoc;
	ev.second = apNewLoc;
	QSource_TESActorLocationChangeEvent()->Notify(reinterpret_cast<const TESActorLocationChangeEvent&>(ev));
	Obj* q = ev.ref;
	if (q)
	{
		NiRefObject* h = &q->handle;
		if ((_InterlockedDecrement(&h->m_uiRefCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace ns_TESObjectREFR_Events_SendActorLocationChange

// @f4 0x140434ce0  shared/tesforms/world/TESObjectREFR_Events.cpp:311
struct Object;
struct Owner;
Owner* QSource_TESBookReadEvent(Object* object);
void BSTEventSource_TESBookReadEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForBookRead(Object* object)
{
    BSTEventSource_TESBookReadEvent_RegisterSink(QSource_TESBookReadEvent(object), object);
}

// @f4 0x140434d10  shared/tesforms/world/TESObjectREFR_Events.cpp:318
namespace ns_TESObjectREFR_Events_UnregisterForBookRead {
struct Object;
struct Owner;
Owner* QSource_TESBookReadEvent(Object* object);
void BSTEventSource_TESBookReadEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForBookRead(Object* apSink)
{
    BSTEventSource_TESBookReadEvent_UnregisterSink(QSource_TESBookReadEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForBookRead

// @f4 0x140434e10  shared/tesforms/world/TESObjectREFR_Events.cpp:342
struct Object;
struct Owner;
Owner* QSource_TESCellAttachDetachEvent(Object* object);
void BSTEventSource_TESCellAttachDetachEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellAttachDetach(Object* object)
{
    BSTEventSource_TESCellAttachDetachEvent_UnregisterSink(QSource_TESCellAttachDetachEvent(object), object);
}

// @f4 0x140434e40  shared/tesforms/world/TESObjectREFR_Events.cpp:350
namespace ns_TESObjectREFR_Events_SendCellAttachDetach {
// addr: 0x140434e40
// src: reasoned from the disassembly of the cell attach dispatch

struct NiRefObject
{
	virtual void Unk00();
	virtual void DeleteThis();
	long m_uiRefCount;
};

struct Obj
{
	uint8_t          pad[0x20];
	NiRefObject handle;
};

struct Event
{
	Obj* ref;
	uint8_t        attached;
};

struct TESCellAttachDetachEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESCellAttachDetachEvent>
{
	void Notify(const TESCellAttachDetachEvent& a_event);
};

BSTEventSource<TESCellAttachDetachEvent>* QSource_TESCellAttachDetachEvent();

void TESObjectREFR_Events_SendCellAttachDetach(Obj** ahObj, bool abAttached)
{
	Event ev;
	Obj* p = *ahObj;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.m_uiRefCount);
	ev.ref = p;
	ev.attached = abAttached;
	QSource_TESCellAttachDetachEvent()->Notify(reinterpret_cast<const TESCellAttachDetachEvent&>(ev));
	Obj* q = ev.ref;
	if (q)
	{
		NiRefObject* h = &q->handle;
		if ((_InterlockedDecrement(&h->m_uiRefCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace ns_TESObjectREFR_Events_SendCellAttachDetach

// @f4 0x140434f00  shared/tesforms/world/TESObjectREFR_Events.cpp:365
namespace ns_TESObjectREFR_Events_UnregisterForCellFullyLoaded {
struct Object;
struct Owner;
Owner* QSource_TESCellFullyLoadedEvent(Object* object);
void BSTEventSource_TESCellFullyLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellFullyLoaded(Object* apSink)
{
    BSTEventSource_TESCellFullyLoadedEvent_UnregisterSink(QSource_TESCellFullyLoadedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCellFullyLoaded

// @f4 0x140434f30  shared/tesforms/world/TESObjectREFR_Events.cpp:372
void* QSource_TESCellFullyLoadedEvent();
void BSTEventSource_TESCellFullyLoadedEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellFullyLoaded(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESCellFullyLoadedEvent_Notify(QSource_TESCellFullyLoadedEvent(), &pValue);
}

// @f4 0x140434fc0  shared/tesforms/world/TESObjectREFR_Events.cpp:387
namespace ns_TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals {
struct Object;
struct Owner;
Owner* QSource_TESCellReadyToApplyDecalsEvent(Object* object);
void BSTEventSource_TESCellReadyToApplyDecalsEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(Object* apSink)
{
    BSTEventSource_TESCellReadyToApplyDecalsEvent_UnregisterSink(QSource_TESCellReadyToApplyDecalsEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals

// @f4 0x140434ff0  shared/tesforms/world/TESObjectREFR_Events.cpp:394
void* QSource_TESCellReadyToApplyDecalsEvent();
void BSTEventSource_TESCellReadyToApplyDecalsEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellReadyToApplyDecals(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESCellReadyToApplyDecalsEvent_Notify(QSource_TESCellReadyToApplyDecalsEvent(), &pValue);
}

// @f4 0x140435020  shared/tesforms/world/TESObjectREFR_Events.cpp:401
namespace ns_TESObjectREFR_Events_RegisterForCombat {
struct Object;
struct Owner;
Owner* QSource_TESCombatEvent(Object* object);
void BSTEventSource_TESCombatEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCombat(Object* apSink)
{
    BSTEventSource_TESCombatEvent_RegisterSink(QSource_TESCombatEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCombat

// @f4 0x140435050  shared/tesforms/world/TESObjectREFR_Events.cpp:408
struct Object;
struct Owner;
Owner* QSource_TESCombatEvent(Object* object);
void BSTEventSource_TESCombatEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCombat(Object* object)
{
    BSTEventSource_TESCombatEvent_UnregisterSink(QSource_TESCombatEvent(object), object);
}

// @f4 0x140435080  shared/tesforms/world/TESObjectREFR_Events.cpp:417
namespace ns_TESObjectREFR_Events_SendCombat {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCombatEvent() throw();
void BSTEventSource_TESCombatEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCombat(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget, unsigned int aeNewState)
{
    RefPairEvent event(ahActor, ahTarget, aeNewState);
    BSTEventSource_TESCombatEvent_Notify(QSource_TESCombatEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCombat

// @f4 0x140435120  shared/tesforms/world/TESObjectREFR_Events.cpp:636
namespace ns_TESObjectREFR_Events_RegisterForCommandModeCompleteCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeCompleteCommandEvent(Object* object);
void BSTEventSource_TESCommandModeCompleteCommandEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(Object* apSink)
{
    BSTEventSource_TESCommandModeCompleteCommandEvent_RegisterSink(QSource_TESCommandModeCompleteCommandEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeCompleteCommand

// @f4 0x140435150  shared/tesforms/world/TESObjectREFR_Events.cpp:643
struct Object;
struct Owner;
Owner* QSource_TESCommandModeCompleteCommandEvent(Object* object);
void BSTEventSource_TESCommandModeCompleteCommandEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(Object* object)
{
    BSTEventSource_TESCommandModeCompleteCommandEvent_UnregisterSink(QSource_TESCommandModeCompleteCommandEvent(object), object);
}

// @f4 0x140435180  shared/tesforms/world/TESObjectREFR_Events.cpp:651
namespace ns_TESObjectREFR_Events_SendCommandModeCompleteCommand {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCommandModeCompleteCommandEvent() throw();
void BSTEventSource_TESCommandModeCompleteCommandEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget, int aiCommandValue)
{
    RefPairEvent event(ahActor, ahTarget, aiCommandValue);
    BSTEventSource_TESCommandModeCompleteCommandEvent_Notify(QSource_TESCommandModeCompleteCommandEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCommandModeCompleteCommand

// @f4 0x140435220  shared/tesforms/world/TESObjectREFR_Events.cpp:658
namespace ns_TESObjectREFR_Events_RegisterForCommandModeEnter {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeEnterEvent(Object* object);
void BSTEventSource_TESCommandModeEnterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeEnter(Object* apSink)
{
    BSTEventSource_TESCommandModeEnterEvent_RegisterSink(QSource_TESCommandModeEnterEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeEnter

// @f4 0x140435250  shared/tesforms/world/TESObjectREFR_Events.cpp:665
struct Object;
struct Owner;
Owner* QSource_TESCommandModeEnterEvent(Object* object);
void BSTEventSource_TESCommandModeEnterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeEnter(Object* object)
{
    BSTEventSource_TESCommandModeEnterEvent_UnregisterSink(QSource_TESCommandModeEnterEvent(object), object);
}

// @f4 0x1404352e0  shared/tesforms/world/TESObjectREFR_Events.cpp:679
namespace ns_TESObjectREFR_Events_RegisterForCommandModeExit {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeExitEvent(Object* object);
void BSTEventSource_TESCommandModeExitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeExit(Object* apSink)
{
    BSTEventSource_TESCommandModeExitEvent_RegisterSink(QSource_TESCommandModeExitEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeExit

// @f4 0x140435310  shared/tesforms/world/TESObjectREFR_Events.cpp:686
struct Object;
struct Owner;
Owner* QSource_TESCommandModeExitEvent(Object* object);
void BSTEventSource_TESCommandModeExitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeExit(Object* object)
{
    BSTEventSource_TESCommandModeExitEvent_UnregisterSink(QSource_TESCommandModeExitEvent(object), object);
}

// @f4 0x1404353a0  shared/tesforms/world/TESObjectREFR_Events.cpp:700
namespace ns_TESObjectREFR_Events_RegisterForCommandModeGiveCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeGiveCommandEvent(Object* object);
void BSTEventSource_TESCommandModeGiveCommandEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeGiveCommand(Object* apSink)
{
    BSTEventSource_TESCommandModeGiveCommandEvent_RegisterSink(QSource_TESCommandModeGiveCommandEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeGiveCommand

// @f4 0x1404353d0  shared/tesforms/world/TESObjectREFR_Events.cpp:707
struct Object;
struct Owner;
Owner* QSource_TESCommandModeGiveCommandEvent(Object* object);
void BSTEventSource_TESCommandModeGiveCommandEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(Object* object)
{
    BSTEventSource_TESCommandModeGiveCommandEvent_UnregisterSink(QSource_TESCommandModeGiveCommandEvent(object), object);
}

// @f4 0x140435400  shared/tesforms/world/TESObjectREFR_Events.cpp:715
namespace ns_TESObjectREFR_Events_SendCommandModeGiveCommand {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCommandModeGiveCommandEvent() throw();
void BSTEventSource_TESCommandModeGiveCommandEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget, int aiCommandValue)
{
    RefPairEvent event(ahActor, ahTarget, aiCommandValue);
    BSTEventSource_TESCommandModeGiveCommandEvent_Notify(QSource_TESCommandModeGiveCommandEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCommandModeGiveCommand

// @f4 0x1404354a0  shared/tesforms/world/TESObjectREFR_Events.cpp:425
namespace ns_TESObjectREFR_Events_RegisterForContainerChanged {
struct Object;
struct Owner;
Owner* QSource_TESContainerChangedEvent(Object* object);
void BSTEventSource_TESContainerChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForContainerChanged(Object* apSink)
{
    BSTEventSource_TESContainerChangedEvent_RegisterSink(QSource_TESContainerChangedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForContainerChanged

// @f4 0x1404354d0  shared/tesforms/world/TESObjectREFR_Events.cpp:432
struct Object;
struct Owner;
Owner* QSource_TESContainerChangedEvent(Object* object);
void BSTEventSource_TESContainerChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForContainerChanged(Object* object)
{
    BSTEventSource_TESContainerChangedEvent_UnregisterSink(QSource_TESContainerChangedEvent(object), object);
}

// @f4 0x140435500  shared/tesforms/world/TESObjectREFR_Events.cpp:445
namespace ns_TESObjectREFR_Events_SendContainerChanged {
extern "C" void* QSource_TESContainerChangedEvent();
extern "C" void BSTEventSource_TESContainerChangedEvent_Notify(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendContainerChanged(uint32_t auiOldContainerFormID, uint32_t auiNewContainerFormID, uint32_t auiBaseObjFormID, int aiItemCount, uint32_t auiReferenceFormID, uint16_t ausUniqueID)
{
    struct {
        uint32_t p0;
        uint32_t p1;
        uint32_t p2;
        uint32_t p3;
        uint32_t p4;
        uint16_t p5;
    } params;
    params.p0 = auiOldContainerFormID;
    params.p1 = auiNewContainerFormID;
    params.p2 = auiBaseObjFormID;
    params.p3 = aiItemCount;
    params.p4 = auiReferenceFormID;
    params.p5 = ausUniqueID;
    void* obj = QSource_TESContainerChangedEvent();
    BSTEventSource_TESContainerChangedEvent_Notify(obj, &params);
}
}   // namespace ns_TESObjectREFR_Events_SendContainerChanged

// @f4 0x140435550  shared/tesforms/world/TESObjectREFR_Events.cpp:453
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationLoaded(Object* object)
{
    BSTEventSource_BGSLocationLoadedEvent_RegisterSink(QSource_BGSLocationLoadedEvent(object), object);
}

// @f4 0x140435580  shared/tesforms/world/TESObjectREFR_Events.cpp:460
namespace ns_TESObjectREFR_Events_UnregisterForLocationLoaded {
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationLoaded(Object* apSink)
{
    BSTEventSource_BGSLocationLoadedEvent_UnregisterSink(QSource_BGSLocationLoadedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLocationLoaded

// @f4 0x1404355b0  shared/tesforms/world/TESObjectREFR_Events.cpp:467
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_Notify(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_SendLocationLoaded(Object* object)
{
    BSTEventSource_BGSLocationLoadedEvent_Notify(QSource_BGSLocationLoadedEvent(object), object);
}

// @f4 0x1404355e0  shared/tesforms/world/TESObjectREFR_Events.cpp:474
namespace ns_TESObjectREFR_Events_RegisterForDeferredKill {
struct Object;
struct Owner;
Owner* QSource_TESDeferredKillEvent(Object* object);
void BSTEventSource_TESDeferredKillEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeferredKill(Object* apSink)
{
    BSTEventSource_TESDeferredKillEvent_RegisterSink(QSource_TESDeferredKillEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDeferredKill

// @f4 0x140435610  shared/tesforms/world/TESObjectREFR_Events.cpp:481
struct Object;
struct Owner;
Owner* QSource_TESDeferredKillEvent(Object* object);
void BSTEventSource_TESDeferredKillEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeferredKill(Object* object)
{
    BSTEventSource_TESDeferredKillEvent_UnregisterSink(QSource_TESDeferredKillEvent(object), object);
}

// @f4 0x140435640  shared/tesforms/world/TESObjectREFR_Events.cpp:489
namespace ns_TESObjectREFR_Events_SendDeferredKill {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESDeferredKillEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESDeferredKillEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendDeferredKill(SmartPointer& arActorKilled, SmartPointer& arActorKiller)
{
    SmartPointer pair[2] = { arActorKilled, arActorKiller };
    BSTEventSource_TESDeferredKillEvent_Notify(QSource_TESDeferredKillEvent(arActorKilled, arActorKiller), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendDeferredKill

// @f4 0x1404356e0  shared/tesforms/world/TESObjectREFR_Events.cpp:496
namespace ns_TESObjectREFR_Events_RegisterForDeath {
struct Object;
struct Owner;
Owner* QSource_TESDeathEvent(Object* object);
void BSTEventSource_TESDeathEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeath(Object* apSink)
{
    BSTEventSource_TESDeathEvent_RegisterSink(QSource_TESDeathEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDeath

// @f4 0x140435710  shared/tesforms/world/TESObjectREFR_Events.cpp:503
struct Object;
struct Owner;
Owner* QSource_TESDeathEvent(Object* object);
void BSTEventSource_TESDeathEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeath(Object* object)
{
    BSTEventSource_TESDeathEvent_UnregisterSink(QSource_TESDeathEvent(object), object);
}

// @f4 0x140435740  shared/tesforms/world/TESObjectREFR_Events.cpp:511
namespace ns_TESObjectREFR_Events_SendDeath {
class TESObjectREFR {
public:
    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESDeathEvent {
    NiPointer<TESObjectREFR> spActorDying;
    NiPointer<TESObjectREFR> spActorKiller;
    bool bDead;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESDeathEvent>* QSource_TESDeathEvent() throw();

namespace TESObjectREFR_Events {
void SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller);
}

// src: PC_PDB_2019 0x140435740
void TESObjectREFR_Events::SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent evn = { ahActorDying, ahActorKiller, true };
    QSource_TESDeathEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendDeath

// @f4 0x1404357e0  shared/tesforms/world/TESObjectREFR_Events.cpp:519
namespace ns_TESObjectREFR_Events_SendDying {
struct TESObjectREFR;


// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;  // +0x20
};

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;  // 00
};

// TESDeathEvent  // src: PDB 1.10.155
struct TESDeathEvent
{
    NiPointer<TESObjectREFR> hActorDying;   // 00
    NiPointer<TESObjectREFR> hActorKiller;  // 08
    bool bDead;                             // 10
};

struct BSTEventSourceTESDeathEvent;

extern BSTEventSourceTESDeathEvent* QSource_TESDeathEvent();
extern void BSTEventSource_TESDeathEvent_Notify(BSTEventSourceTESDeathEvent* apSource, const TESDeathEvent* apEvent);

// src: PC_PDB_2019 0x1404357e0
namespace TESObjectREFR_Events
{
void SendDying(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent arEvent;

    TESObjectREFR* pDying = ahActorDying.m_pObject;
    arEvent.hActorDying.m_pObject = pDying;
    if (pDying != nullptr)
        pDying->handleRefObject.IncRefCount();
    arEvent.hActorDying.m_pObject = pDying;

    TESObjectREFR* pKiller = ahActorKiller.m_pObject;
    arEvent.hActorKiller.m_pObject = pKiller;
    if (pKiller != nullptr)
        pKiller->handleRefObject.IncRefCount();
    arEvent.hActorKiller.m_pObject = pKiller;

    // The reference counter increments are full memory barriers, so the event's pointers are
    // written again afterwards to leave them in memory for the notify call.
    arEvent.bDead = false;

    BSTEventSource_TESDeathEvent_Notify(QSource_TESDeathEvent(), &arEvent);

    if (arEvent.hActorKiller.m_pObject != nullptr)
        arEvent.hActorKiller.m_pObject->handleRefObject.DecRefCount();

    if (arEvent.hActorDying.m_pObject != nullptr)
        arEvent.hActorDying.m_pObject->handleRefObject.DecRefCount();
}
}  // namespace TESObjectREFR_Events
}   // namespace ns_TESObjectREFR_Events_SendDying

// @f4 0x140435880  shared/tesforms/world/TESObjectREFR_Events.cpp:526
namespace ns_TESObjectREFR_Events_RegisterForDestructionStageChanged {
struct Object;
struct Owner;
Owner* QSource_TESDestructionStageChangedEvent(Object* object);
void BSTEventSource_TESDestructionStageChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDestructionStageChanged(Object* apSink)
{
    BSTEventSource_TESDestructionStageChangedEvent_RegisterSink(QSource_TESDestructionStageChangedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDestructionStageChanged

// @f4 0x1404358b0  shared/tesforms/world/TESObjectREFR_Events.cpp:533
struct Object;
struct Owner;
Owner* QSource_TESDestructionStageChangedEvent(Object* object);
void BSTEventSource_TESDestructionStageChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(Object* object)
{
    BSTEventSource_TESDestructionStageChangedEvent_UnregisterSink(QSource_TESDestructionStageChangedEvent(object), object);
}

// @f4 0x1404358e0  shared/tesforms/world/TESObjectREFR_Events.cpp:542
namespace ns_TESObjectREFR_Events_SendDestructionStageChanged {
struct Object;
struct TESObjectREFR;
struct Object3;
struct NiRefObject;

struct Object
{
    TESObjectREFR* m0; // +0x0
};

struct TESObjectREFR
{
    uint8_t pad0[0x28];
    int m_uiRefCount; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_TESDestructionStageChangedEvent(Object*, int, int);
void* BSTEventSource_TESDestructionStageChangedEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendDestructionStageChanged(Object* ahObject, unsigned int auiStartingStage, unsigned int auiEndingStage)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)ahObject->m0;
    void* value2 = ahObject->m0;
    if (ahObject->m0 != 0)
    {
        void* value = ahObject->m0;
        _InterlockedIncrement((long*)&ahObject->m0->m_uiRefCount);
        value2 = value;
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = auiStartingStage;
    tmp.mc = auiEndingStage;
    void* result = QSource_TESDestructionStageChangedEvent(ahObject, auiStartingStage, auiEndingStage);
    BSTEventSource_TESDestructionStageChangedEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendDestructionStageChanged

// @f4 0x140435950  shared/tesforms/world/TESObjectREFR_Events.cpp:549
namespace ns_TESObjectREFR_Events_RegisterForEnterBleedout {
struct Object;
struct Owner;
Owner* QSource_TESEnterBleedoutEvent(Object* object);
void BSTEventSource_TESEnterBleedoutEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterBleedout(Object* apSink)
{
    BSTEventSource_TESEnterBleedoutEvent_RegisterSink(QSource_TESEnterBleedoutEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEnterBleedout

// @f4 0x140435980  shared/tesforms/world/TESObjectREFR_Events.cpp:556
struct Object;
struct Owner;
Owner* QSource_TESEnterBleedoutEvent(Object* object);
void BSTEventSource_TESEnterBleedoutEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterBleedout(Object* object)
{
    BSTEventSource_TESEnterBleedoutEvent_UnregisterSink(QSource_TESEnterBleedoutEvent(object), object);
}

// @f4 0x140435a10  shared/tesforms/world/TESObjectREFR_Events.cpp:571
namespace ns_TESObjectREFR_Events_RegisterForEnterSneaking {
struct Object;
struct Owner;
Owner* QSource_TESEnterSneakingEvent(Object* object);
void BSTEventSource_TESEnterSneakingEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterSneaking(Object* apSink)
{
    BSTEventSource_TESEnterSneakingEvent_RegisterSink(QSource_TESEnterSneakingEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEnterSneaking

// @f4 0x140435a40  shared/tesforms/world/TESObjectREFR_Events.cpp:578
struct Object;
struct Owner;
Owner* QSource_TESEnterSneakingEvent(Object* object);
void BSTEventSource_TESEnterSneakingEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterSneaking(Object* object)
{
    BSTEventSource_TESEnterSneakingEvent_UnregisterSink(QSource_TESEnterSneakingEvent(object), object);
}

// @f4 0x140435ad0  shared/tesforms/world/TESObjectREFR_Events.cpp:593
namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStart {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStartEvent(Object* object);
void BSTEventSource_TESEscortWaitStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStart(Object* apSink)
{
    BSTEventSource_TESEscortWaitStartEvent_RegisterSink(QSource_TESEscortWaitStartEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStart

// @f4 0x140435b00  shared/tesforms/world/TESObjectREFR_Events.cpp:600
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStartEvent(Object* object);
void BSTEventSource_TESEscortWaitStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStart(Object* object)
{
    BSTEventSource_TESEscortWaitStartEvent_UnregisterSink(QSource_TESEscortWaitStartEvent(object), object);
}

// @f4 0x140435b90  shared/tesforms/world/TESObjectREFR_Events.cpp:614
namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStop {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStopEvent(Object* object);
void BSTEventSource_TESEscortWaitStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStop(Object* apSink)
{
    BSTEventSource_TESEscortWaitStopEvent_RegisterSink(QSource_TESEscortWaitStopEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStop

// @f4 0x140435bc0  shared/tesforms/world/TESObjectREFR_Events.cpp:621
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStopEvent(Object* object);
void BSTEventSource_TESEscortWaitStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStop(Object* object)
{
    BSTEventSource_TESEscortWaitStopEvent_UnregisterSink(QSource_TESEscortWaitStopEvent(object), object);
}

// @f4 0x140435c50  shared/tesforms/world/TESObjectREFR_Events.cpp:723
namespace ns_TESObjectREFR_Events_RegisterForEquip {
struct Object;
struct Owner;
Owner* QSource_TESEquipEvent(Object* object);
void BSTEventSource_TESEquipEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEquip(Object* apSink)
{
    BSTEventSource_TESEquipEvent_RegisterSink(QSource_TESEquipEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEquip

// @f4 0x140435c80  shared/tesforms/world/TESObjectREFR_Events.cpp:730
struct Object;
struct Owner;
Owner* QSource_TESEquipEvent(Object* object);
void BSTEventSource_TESEquipEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEquip(Object* object)
{
    BSTEventSource_TESEquipEvent_UnregisterSink(QSource_TESEquipEvent(object), object);
}

// @f4 0x140435cb0  shared/tesforms/world/TESObjectREFR_Events.cpp:742
namespace ns_TESObjectREFR_Events_SendEquip {
extern "C" void* QSource_TESEquipEvent();
extern "C" void BSTEventSource_TESEquipEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct Obj {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Locals {
    void* ptr;
    uint32_t a2;
    uint32_t a4;
    uint16_t a3;
    uint8_t a5;
};

extern "C" void TESObjectREFR_Events_SendEquip(Cls* ahActor, uint32_t auiBaseObjectFormID, uint16_t ausUniqueID, uint32_t auiOriginalRefrFormID, bool abEquipped)
{
    void* rax = ahActor->unk00;
    Locals loc;
    loc.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&static_cast<Obj*>(rax)->refCount);
    }
    loc.ptr = rax;
    loc.a2 = auiBaseObjectFormID;
    loc.a4 = auiOriginalRefrFormID;
    loc.a3 = ausUniqueID;
    loc.a5 = abEquipped;
    void* r = QSource_TESEquipEvent();
    BSTEventSource_TESEquipEvent_Notify(r, &loc);
    void* rcx = loc.ptr;
    if (rcx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendEquip

// @f4 0x140435d30  shared/tesforms/world/TESObjectREFR_Events.cpp:749
namespace ns_TESObjectREFR_Events_RegisterForFormDeleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESFormDeleteEvent(Object* object);
void BSTEventSource_TESFormDeleteEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormDeleteEvent(Object* apSink)
{
    BSTEventSource_TESFormDeleteEvent_RegisterSink(QSource_TESFormDeleteEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForFormDeleteEvent

// @f4 0x140435d60  shared/tesforms/world/TESObjectREFR_Events.cpp:756
struct Object;
struct Owner;
Owner* QSource_TESFormDeleteEvent(Object* object);
void BSTEventSource_TESFormDeleteEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormDeleteEvent(Object* object)
{
    BSTEventSource_TESFormDeleteEvent_UnregisterSink(QSource_TESFormDeleteEvent(object), object);
}

// @f4 0x140435d90  shared/tesforms/world/TESObjectREFR_Events.cpp:770
namespace ns_TESObjectREFR_Events_RegisterForFormIDRemap {
struct Object;
struct Owner;
Owner* QSource_TESFormIDRemapEvent(Object* object);
void BSTEventSource_TESFormIDRemapEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormIDRemap(Object* apSink)
{
    BSTEventSource_TESFormIDRemapEvent_RegisterSink(QSource_TESFormIDRemapEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForFormIDRemap

// @f4 0x140435dc0  shared/tesforms/world/TESObjectREFR_Events.cpp:777
struct Object;
struct Owner;
Owner* QSource_TESFormIDRemapEvent(Object* object);
void BSTEventSource_TESFormIDRemapEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormIDRemap(Object* object)
{
    BSTEventSource_TESFormIDRemapEvent_UnregisterSink(QSource_TESFormIDRemapEvent(object), object);
}

// @f4 0x140435df0  shared/tesforms/world/TESObjectREFR_Events.cpp:785
namespace ns_TESObjectREFR_Events_SendFormIDRemapEvent {
struct TESFormIDRemapEvent {
    uint32_t uiOldID;     // 00
    uint32_t uiNewID;        // 04
};
// Get the manager.
void* QSource_TESFormIDRemapEvent();
void BSTEventSource_TESFormIDRemapEvent_Notify(void* manager, const TESFormIDRemapEvent* key);

void TESObjectREFR_Events_SendFormIDRemapEvent(uint32_t auiOldID, uint32_t auiNewID)
{
    TESFormIDRemapEvent key;
    key.uiOldID = auiOldID;
    key.uiNewID = auiNewID;
    BSTEventSource_TESFormIDRemapEvent_Notify(QSource_TESFormIDRemapEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendFormIDRemapEvent

// @f4 0x140435e20  shared/tesforms/world/TESObjectREFR_Events.cpp:763
namespace ns_TESObjectREFR_Events_SendFormDeleteEvent {
void* QSource_TESFormDeleteEvent();
void BSTEventSource_TESFormDeleteEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendFormDeleteEvent(unsigned int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESFormDeleteEvent_Notify(QSource_TESFormDeleteEvent(), &iValue);
}
}   // namespace ns_TESObjectREFR_Events_SendFormDeleteEvent

// @f4 0x140435e50  shared/tesforms/world/TESObjectREFR_Events.cpp:792
struct Object;
struct Owner;
Owner* QSource_TESFurnitureEvent(Object* object);
void BSTEventSource_TESFurnitureEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFurniture(Object* object)
{
    BSTEventSource_TESFurnitureEvent_RegisterSink(QSource_TESFurnitureEvent(object), object);
}

// @f4 0x140435e80  shared/tesforms/world/TESObjectREFR_Events.cpp:799
namespace ns_TESObjectREFR_Events_UnregisterForFurniture {
struct Object;
struct Owner;
Owner* QSource_TESFurnitureEvent(Object* object);
void BSTEventSource_TESFurnitureEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFurniture(Object* apSink)
{
    BSTEventSource_TESFurnitureEvent_UnregisterSink(QSource_TESFurnitureEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForFurniture

// @f4 0x140435eb0  shared/tesforms/world/TESObjectREFR_Events.cpp:807
namespace ns_TESObjectREFR_Events_SendFurniture {
struct EventSource;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Acquire()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    void* vtable;
    uintptr_t formData08;
    uintptr_t formData10;
    uintptr_t formData18;
    NiRefObject handle;
};

struct ReferencePointer
{
    TESObjectREFR* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(reference);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            object->handle.Acquire();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct TESFurnitureEvent
{
    ReferencePointer hActor;
    ReferencePointer hTargetFurniture;
    uint32_t eType;
};

EventSource* QSource_TESFurnitureEvent();
void BSTEventSource_TESFurnitureEvent_Notify(EventSource* events, const TESFurnitureEvent& event);

void TESObjectREFR_Events_SendFurniture(const ReferencePointer& ahActor, const ReferencePointer& ahTarget, uint32_t aeType)
{
    TESFurnitureEvent event = {ahActor, ahTarget, aeType};

    BSTEventSource_TESFurnitureEvent_Notify(QSource_TESFurnitureEvent(), event);

    event.hTargetFurniture.Release();
    event.hActor.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendFurniture

// @f4 0x140435f50  shared/tesforms/world/TESObjectREFR_Events.cpp:813
struct Object;
struct Owner;
Owner* QSource_TESGrabReleaseEvent(Object* object);
void BSTEventSource_TESGrabReleaseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForGrabReleaseEvent(Object* object)
{
    BSTEventSource_TESGrabReleaseEvent_RegisterSink(QSource_TESGrabReleaseEvent(object), object);
}

// @f4 0x140435f80  shared/tesforms/world/TESObjectREFR_Events.cpp:820
namespace ns_TESObjectREFR_Events_UnregisterForGrabReleaseEvent {
struct Object;
struct Owner;
Owner* QSource_TESGrabReleaseEvent(Object* object);
void BSTEventSource_TESGrabReleaseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForGrabReleaseEvent(Object* apSink)
{
    BSTEventSource_TESGrabReleaseEvent_UnregisterSink(QSource_TESGrabReleaseEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForGrabReleaseEvent

// @f4 0x140435fb0  shared/tesforms/world/TESObjectREFR_Events.cpp:828
namespace ns_TESObjectREFR_Events_SendGrabReleaseEvent {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESFileArray;
struct TESObjectREFR
{
    void* vtable;
    TESFileArray* baseForm;
    void* extraData;
    uint64_t state;
    NiRefObject references;
};

struct ReferencePointer
{
    TESObjectREFR* object;

    explicit ReferencePointer(TESObjectREFR* reference) : object(reference)
    {
        Attach(reference);
    }

    void Attach(TESObjectREFR* reference)
    {
        if (reference)
        {
            _InterlockedIncrement(&reference->references.m_uiRefCount);
        }
        object = reference;
    }

    void Release()
    {
        if (object)
        {
            NiRefObject& references = object->references;
            if ((_InterlockedDecrement(&references.m_uiRefCount) & 0x3ff) == 0)
            {
                references.DeleteThis();
            }
        }
    }
};

struct TESGrabReleaseEvent
{
    ReferencePointer reference;
    bool enabled;

    TESGrabReleaseEvent(TESObjectREFR* object, bool enabled)
        : reference(object), enabled(enabled) {}
};

struct ReferenceController;
ReferenceController* QSource_TESGrabReleaseEvent(ReferencePointer* reference);
void BSTEventSource_TESGrabReleaseEvent_Notify(ReferenceController* controller, TESGrabReleaseEvent* request);

void TESObjectREFR_Events_SendGrabReleaseEvent(ReferencePointer* apRef, bool abIsGrabbed)
{
    TESGrabReleaseEvent request(apRef->object, abIsGrabbed);
    BSTEventSource_TESGrabReleaseEvent_Notify(QSource_TESGrabReleaseEvent(apRef), &request);
    request.reference.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendGrabReleaseEvent

// @f4 0x140436010  shared/tesforms/world/TESObjectREFR_Events.cpp:835
struct Object;
struct Owner;
Owner* QSource_TESHitEvent(Object* object);
void BSTEventSource_TESHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHit(Object* object)
{
    BSTEventSource_TESHitEvent_RegisterSink(QSource_TESHitEvent(object), object);
}

// @f4 0x140436040  shared/tesforms/world/TESObjectREFR_Events.cpp:842
namespace ns_TESObjectREFR_Events_UnregisterForHit {
struct Object;
struct Owner;
Owner* QSource_TESHitEvent(Object* object);
void BSTEventSource_TESHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHit(Object* apSink)
{
    BSTEventSource_TESHitEvent_UnregisterSink(QSource_TESHitEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHit

// @f4 0x140436070  shared/tesforms/world/TESObjectREFR_Events.cpp:855
namespace ns_TESObjectREFR_Events_SendHit_NiPointer {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

__int64 QSource_TESHitEvent();
void BSTEventSource_TESHitEvent_Notify(__int64, __int64);
void HitData_ctor(__int64);
void HitData_dtor(__int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);

void TESObjectREFR_Events_SendHit(__int64 ahTarget, __int64 ahCause, unsigned int auiSourceFormID, unsigned int auiProjectileFormID, __int64 arMaterial)
{
    struct { __int64 q[33]; } lframe;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 tESHitEvent;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned int interlockedDecrement;
    __int64 v1088;
    __int64 v1102;
    __int64 v1103;
    unsigned int interlockedDecrement2;
    __int64 v1106;
    __int64 v1120;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v_l8;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    __int64 t16;
    unsigned int t18;
    __int64 t22;
    unsigned int t24;
    __int64 v_w_rsp;
    v1005 = (__int64)((__int64)(ahTarget));
    v1006 = (__int64)((__int64)&lframe);
    v1007 = (unsigned int)((unsigned int)(auiProjectileFormID));
    v1008 = (unsigned int)((unsigned int)(auiSourceFormID));
    v1009 = (__int64)((__int64)(ahCause));
    HitData_ctor((__int64)(v1006));
    v1023 = (__int64)(*(__int64*)((char*)(v1005)));
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    if (v1023 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1023) + 40));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    v1024 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    if (v1024 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1024) + 40));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1025 = (__int64)((__int64)(arMaterial));
    v1026 = (__int64)((__int64)&lframe + (__int64)240);
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    BSFixedString_ctor_2((__int64)(v1026), (__int64)(v1025));
    *(int*)((char*)((__int64)&lframe) + 248) = (int)(v1008);
    *(int*)((char*)((__int64)&lframe) + 252) = (int)(v1007);
    *(unsigned char*)((char*)((__int64)&lframe) + 256) = (unsigned char)((unsigned char)0);
    tESHitEvent = (__int64)QSource_TESHitEvent();
    v1053 = (__int64)((__int64)&lframe);
    v1054 = (__int64)(tESHitEvent);
    BSTEventSource_TESHitEvent_Notify((__int64)(v1054), (__int64)(v1053));
    v1068 = (__int64)((__int64)&lframe + (__int64)240);
    BSFixedString_dtor((__int64)(v1068));
    v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 232));
    v1083 = (unsigned int)((int)(-1));
    if (v1082 != (__int64)0) {
        v1084 = (__int64)(v1082 + (__int64)32);
        v1085 = (unsigned int)(v1083);
        t16 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        interlockedDecrement = (int)_InterlockedDecrement((long*)(t16));
        t18 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
        if (t18 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((NiRefObject*)(v1084))->s1();
        }
    }
    v1102 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 224));
    if (v1102 != (__int64)0) {
        v1103 = (__int64)(v1102 + (__int64)32);
        t22 = (__int64)((__int64)&*(int*)((char*)(v1103) + 8));
        interlockedDecrement2 = (int)_InterlockedDecrement((long*)(t22));
        t24 = (unsigned int)(interlockedDecrement2 & (unsigned int)1023);
        if (t24 == (unsigned int)0) {
            v1106 = (__int64)(*(__int64*)((char*)(v1103)));
            ((vc1*)(v1103))->s1();
        }
    }
    v1120 = (__int64)((__int64)&lframe);
    HitData_dtor((__int64)(v1120));
    v1134 = (__int64)((__int64)&v_l8);
    v1135 = (__int64)(*(__int64*)((char*)(v1134) + 16));
    v1136 = (__int64)(*(__int64*)((char*)(v1134) + 24));
    v1137 = (__int64)(*(__int64*)((char*)(v1134) + 32));
    v_w_rsp = (__int64)(v1134);
    return;
}
}   // namespace ns_TESObjectREFR_Events_SendHit_NiPointer

// @f4 0x140436270  shared/tesforms/world/TESObjectREFR_Events.cpp:870
struct Object;
struct Owner;
Owner* QSource_HolotapeChatterEvent(Object* object);
void BSTEventSource_HolotapeChatterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapeChatter(Object* object)
{
    BSTEventSource_HolotapeChatterEvent_RegisterSink(QSource_HolotapeChatterEvent(object), object);
}

// @f4 0x1404362a0  shared/tesforms/world/TESObjectREFR_Events.cpp:877
namespace ns_TESObjectREFR_Events_UnregisterForHolotapeChatter {
struct Object;
struct Owner;
Owner* QSource_HolotapeChatterEvent(Object* object);
void BSTEventSource_HolotapeChatterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapeChatter(Object* apSink)
{
    BSTEventSource_HolotapeChatterEvent_UnregisterSink(QSource_HolotapeChatterEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHolotapeChatter

// @f4 0x1404362d0  shared/tesforms/world/TESObjectREFR_Events.cpp:889
namespace ns_TESObjectREFR_Events_SendHolotapeChatter {
class TESObjectREFR {
public:
    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* data;
};

struct HolotapeChatterEvent {
    NiPointer<TESObjectREFR> spRef;      // 0x00
    BSFixedString sChatter;              // 0x08
    float fNumericData;                  // 0x10
    NiPointer<TESObjectREFR> spTapeRef;  // 0x18
    uint32_t uiTapeBaseID;               // 0x20
    uint16_t usTapeUniqueID;             // 0x24
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

struct HolotapeChatterEventSource;
BSTEventSource<HolotapeChatterEvent>* QSource_HolotapeChatterEvent() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404362d0
void SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData);
}

void TESObjectREFR_Events::SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData)
{
    HolotapeChatterEvent evn = { aspRef, BSFixedString(apChatter), afNumericData, aspTapeRef, auiTapeBaseID, ausTapeUniqueID };
    QSource_HolotapeChatterEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendHolotapeChatter

// @f4 0x1404363c0  shared/tesforms/world/TESObjectREFR_Events.cpp:896
struct Object;
struct Owner;
Owner* QSource_HolotapePlayEvent(Object* object);
void BSTEventSource_HolotapePlayEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapePlay(Object* object)
{
    BSTEventSource_HolotapePlayEvent_RegisterSink(QSource_HolotapePlayEvent(object), object);
}

// @f4 0x1404363f0  shared/tesforms/world/TESObjectREFR_Events.cpp:903
namespace ns_TESObjectREFR_Events_UnregisterForHolotapePlay {
struct Object;
struct Owner;
Owner* QSource_HolotapePlayEvent(Object* object);
void BSTEventSource_HolotapePlayEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapePlay(Object* apSink)
{
    BSTEventSource_HolotapePlayEvent_UnregisterSink(QSource_HolotapePlayEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHolotapePlay

// @f4 0x140436420  shared/tesforms/world/TESObjectREFR_Events.cpp:913
namespace ns_TESObjectREFR_Events_SendHolotapePlay {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Acquire()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFileArray;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handle;
};

struct ReferencePtr
{
    TESObjectREFR* reference;

    void Acquire(TESObjectREFR* object)
    {
        reference = object;
        if (reference)
            reference->handle.Acquire();
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct HolotapePlayEvent
{
    ReferencePtr spHolotapeOriginalRef;
    ReferencePtr spTerminal;
    uint32_t uiHolotapeBaseID;
    uint16_t usHolotapeRefID;
};

struct EventDispatcher;
EventDispatcher* QSource_HolotapePlayEvent();
void BSTEventSource_HolotapePlayEvent_Notify(EventDispatcher* dispatcher, const HolotapePlayEvent* request);

void TESObjectREFR_Events_SendHolotapePlay(TESObjectREFR* apHolotapeOriginalRef, TESObjectREFR* apTerminal,
                   uint32_t auiHolotapeBaseID, uint16_t ausHolotapeRefID)
{
    HolotapePlayEvent request;
    request.spHolotapeOriginalRef.Acquire(apHolotapeOriginalRef);
    request.spTerminal.Acquire(apTerminal);
    request.uiHolotapeBaseID = auiHolotapeBaseID;
    request.usHolotapeRefID = ausHolotapeRefID;
    BSTEventSource_HolotapePlayEvent_Notify(QSource_HolotapePlayEvent(), &request);
    request.spTerminal.Release();
    request.spHolotapeOriginalRef.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendHolotapePlay

// @f4 0x1404364c0  shared/tesforms/world/TESObjectREFR_Events.cpp:920
struct Object;
struct Owner;
Owner* QSource_WorkshopNPCTransferEvent(Object* object);
void BSTEventSource_WorkshopNPCTransferEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWNPCTransfer(Object* object)
{
    BSTEventSource_WorkshopNPCTransferEvent_RegisterSink(QSource_WorkshopNPCTransferEvent(object), object);
}

// @f4 0x1404364f0  shared/tesforms/world/TESObjectREFR_Events.cpp:927
namespace ns_TESObjectREFR_Events_UnregisterForWNPCTransfer {
struct Object;
struct Owner;
Owner* QSource_WorkshopNPCTransferEvent(Object* object);
void BSTEventSource_WorkshopNPCTransferEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWNPCTransfer(Object* apSink)
{
    BSTEventSource_WorkshopNPCTransferEvent_UnregisterSink(QSource_WorkshopNPCTransferEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWNPCTransfer

// @f4 0x140436520  shared/tesforms/world/TESObjectREFR_Events.cpp:936
namespace ns_TESObjectREFR_Events_SendWNPCTransferEvent {
class BGSKeyword;
class BGSLocation;
// Returns the shared task queue.  src: reasoned name
void* QSource_WorkshopNPCTransferEvent();

// Submits the job through the queue with its packed argument block.  src: reasoned name
void BSTEventSource_WorkshopNPCTransferEvent_Notify(void* queue, void* arguments);

// Reference counter shared by the payload objects.  src: reasoned name
struct ControlBlock {
    void** vtable;          // +0
    volatile long count;    // +8
};

// Reference-counted payload handed to the queue.  src: reasoned name
struct Payload {
    char pad000[0x20];
    ControlBlock control;   // +0x20
};

// Job argument block.  src: reasoned name
struct JobArguments {
    Payload* object;        // +0
    void* first;            // +8
    void* second;           // +0x10
};

// Submits the job and releases the payload reference.  src: reasoned name
void TESObjectREFR_Events_SendWNPCTransferEvent(JobArguments* aspWNPCRef, void* apLocation, void* apActionKW)
{
    Payload* object = (Payload*)*(void**)aspWNPCRef;

    JobArguments arguments;
    arguments.object = object;
    if (object)
        _InterlockedIncrement(&object->control.count);
    arguments.object = object;
    arguments.first = apLocation;
    arguments.second = apActionKW;

    BSTEventSource_WorkshopNPCTransferEvent_Notify(QSource_WorkshopNPCTransferEvent(), &arguments);

    Payload* submitted = arguments.object;
    if (submitted) {
        ControlBlock* control = &submitted->control;
        long count = _InterlockedExchangeAdd(&control->count, -1) - 1;
        if ((count & 0x3ff) == 0)
            ((void (*)(ControlBlock*))control->vtable[1])(control);
    }
}
}   // namespace ns_TESObjectREFR_Events_SendWNPCTransferEvent

// @f4 0x140436590  shared/tesforms/world/TESObjectREFR_Events.cpp:943
struct Object;
struct Owner;
Owner* QSource_TESInitScriptEvent(Object* object);
void BSTEventSource_TESInitScriptEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForInitScript(Object* object)
{
    BSTEventSource_TESInitScriptEvent_RegisterSink(QSource_TESInitScriptEvent(object), object);
}

// @f4 0x1404365c0  shared/tesforms/world/TESObjectREFR_Events.cpp:950
namespace ns_TESObjectREFR_Events_UnregisterForInitScript {
struct Object;
struct Owner;
Owner* QSource_TESInitScriptEvent(Object* object);
void BSTEventSource_TESInitScriptEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForInitScript(Object* apSink)
{
    BSTEventSource_TESInitScriptEvent_UnregisterSink(QSource_TESInitScriptEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForInitScript

// @f4 0x140436650  shared/tesforms/world/TESObjectREFR_Events.cpp:964
struct Object;
struct Owner;
Owner* QSource_TESLocationClearedEvent(Object* object);
void BSTEventSource_TESLocationClearedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationCleared(Object* object)
{
    BSTEventSource_TESLocationClearedEvent_RegisterSink(QSource_TESLocationClearedEvent(object), object);
}

// @f4 0x140436680  shared/tesforms/world/TESObjectREFR_Events.cpp:971
namespace ns_TESObjectREFR_Events_UnregisterForLocationCleared {
struct Object;
struct Owner;
Owner* QSource_TESLocationClearedEvent(Object* object);
void BSTEventSource_TESLocationClearedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationCleared(Object* apSink)
{
    BSTEventSource_TESLocationClearedEvent_UnregisterSink(QSource_TESLocationClearedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLocationCleared

// @f4 0x1404366b0  shared/tesforms/world/TESObjectREFR_Events.cpp:978
void* QSource_TESLocationClearedEvent();
void BSTEventSource_TESLocationClearedEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendLocationClearedChange(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESLocationClearedEvent_Notify(QSource_TESLocationClearedEvent(), &pValue);
}

// @f4 0x1404366e0  shared/tesforms/world/TESObjectREFR_Events.cpp:985
namespace ns_TESObjectREFR_Events_RegisterForLockChanged {
struct Object;
struct Owner;
Owner* QSource_TESLockChangedEvent(Object* object);
void BSTEventSource_TESLockChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLockChanged(Object* apSink)
{
    BSTEventSource_TESLockChangedEvent_RegisterSink(QSource_TESLockChangedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLockChanged

// @f4 0x140436710  shared/tesforms/world/TESObjectREFR_Events.cpp:992
struct Object;
struct Owner;
Owner* QSource_TESLockChangedEvent(Object* object);
void BSTEventSource_TESLockChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLockChanged(Object* object)
{
    BSTEventSource_TESLockChangedEvent_UnregisterSink(QSource_TESLockChangedEvent(object), object);
}

// @f4 0x140436740  shared/tesforms/world/TESObjectREFR_Events.cpp:999
namespace ns_TESObjectREFR_Events_SendLockChanged {
// TESObjectREFR_Events_SendLockChanged: builds an event holding one reference, sends it through the event source,
// then drops the reference it took.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class TESObjectREFR : public RefObjectBase, public NiRefObject
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(TESObjectREFR* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&a_object->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            NiRefObject* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    TESObjectREFR* object;
};

struct RefEvent
{
    explicit RefEvent(const EventRefPtr& a_ref) throw() : ref(a_ref) {}

    EventRefPtr ref;
};

struct RefEventSource;

RefEventSource* QSource_TESLockChangedEvent() throw();
void BSTEventSource_TESLockChangedEvent_Notify(RefEventSource* a_source, RefEvent* a_event) throw();

void TESObjectREFR_Events_SendLockChanged(const EventRefPtr& a_ref)
{
    RefEvent event(a_ref);
    BSTEventSource_TESLockChangedEvent_Notify(QSource_TESLockChangedEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendLockChanged

// @f4 0x1404367a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1006
namespace ns_TESObjectREFR_Events_RegisterForLoadGame {
struct Object;
struct Owner;
Owner* QSource_TESLoadGameEvent(Object* object);
void BSTEventSource_TESLoadGameEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLoadGame(Object* apSink)
{
    BSTEventSource_TESLoadGameEvent_RegisterSink(QSource_TESLoadGameEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLoadGame

// @f4 0x1404367d0  shared/tesforms/world/TESObjectREFR_Events.cpp:1013
struct Object;
struct Owner;
Owner* QSource_TESLoadGameEvent(Object* object);
void BSTEventSource_TESLoadGameEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLoadGame(Object* object)
{
    BSTEventSource_TESLoadGameEvent_UnregisterSink(QSource_TESLoadGameEvent(object), object);
}

// @f4 0x140436800  shared/tesforms/world/TESObjectREFR_Events.cpp:1019
namespace ns_TESObjectREFR_Events_SendLoadGame {
struct Manager;

Manager* QSource_TESLoadGameEvent();
void BSTEventSource_TESLoadGameEvent_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendLoadGame()
{
    Scratch scratch;
    BSTEventSource_TESLoadGameEvent_Notify(QSource_TESLoadGameEvent(), &scratch);
}
}   // namespace ns_TESObjectREFR_Events_SendLoadGame

// @f4 0x140436830  shared/tesforms/world/TESObjectREFR_Events.cpp:1026
struct Object;
struct Owner;
Owner* QSource_TESMagicEffectApplyEvent(Object* object);
void BSTEventSource_TESMagicEffectApplyEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicEffectApply(Object* object)
{
    BSTEventSource_TESMagicEffectApplyEvent_RegisterSink(QSource_TESMagicEffectApplyEvent(object), object);
}

// @f4 0x140436860  shared/tesforms/world/TESObjectREFR_Events.cpp:1033
namespace ns_TESObjectREFR_Events_UnregisterForMagicEffectApply {
struct Object;
struct Owner;
Owner* QSource_TESMagicEffectApplyEvent(Object* object);
void BSTEventSource_TESMagicEffectApplyEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicEffectApply(Object* apSink)
{
    BSTEventSource_TESMagicEffectApplyEvent_UnregisterSink(QSource_TESMagicEffectApplyEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForMagicEffectApply

// @f4 0x140436890  shared/tesforms/world/TESObjectREFR_Events.cpp:1042
namespace ns_TESObjectREFR_Events_SendMagicEffectApply {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESMagicEffectApplyEvent() throw();
void BSTEventSource_TESMagicEffectApplyEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendMagicEffectApply(const NiPointer<TESObjectREFR>& ahTarget, const NiPointer<TESObjectREFR>& ahCaster, unsigned int auiMagicEffectFormID)
{
    RefPairEvent event(ahTarget, ahCaster, auiMagicEffectFormID);
    BSTEventSource_TESMagicEffectApplyEvent_Notify(QSource_TESMagicEffectApplyEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendMagicEffectApply

// @f4 0x140436930  shared/tesforms/world/TESObjectREFR_Events.cpp:1049
struct Object;
struct Owner;
Owner* QSource_TESMagicWardHitEvent(Object* object);
void BSTEventSource_TESMagicWardHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicWardHit(Object* object)
{
    BSTEventSource_TESMagicWardHitEvent_RegisterSink(QSource_TESMagicWardHitEvent(object), object);
}

// @f4 0x140436960  shared/tesforms/world/TESObjectREFR_Events.cpp:1056
namespace ns_TESObjectREFR_Events_UnregisterForMagicWardHit {
struct Object;
struct Owner;
Owner* QSource_TESMagicWardHitEvent(Object* object);
void BSTEventSource_TESMagicWardHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicWardHit(Object* apSink)
{
    BSTEventSource_TESMagicWardHitEvent_UnregisterSink(QSource_TESMagicWardHitEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForMagicWardHit

// @f4 0x140436990  shared/tesforms/world/TESObjectREFR_Events.cpp:1065
namespace ns_TESObjectREFR_Events_SendMagicWardHit {
class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject counted;  // 0x20
};

struct Ref
{
    TESObjectREFR* ptr;
};

struct TESMagicWardHitEvent
{
    TESObjectREFR* spTarget;    // 0x00
    TESObjectREFR* spCaster;   // 0x08
    int uiSpellFormID;                      // 0x10
    int uiStatus;                      // 0x14
};

void* QSource_TESMagicWardHitEvent();
void BSTEventSource_TESMagicWardHitEvent_Notify(void* object, TESMagicWardHitEvent* request);

static void Release(TESObjectREFR* object)
{
    if (object)
    {
        NiRefObject* c = &object->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
}

void TESObjectREFR_Events_SendMagicWardHit(Ref* aspTarget, Ref* aspCaster, unsigned int auiSpellFormID, unsigned int auiStatus)
{
    TESMagicWardHitEvent request;
    request.spTarget = aspTarget->ptr;
    TESObjectREFR* p = aspTarget->ptr;
    if (p)
        _InterlockedIncrement(&p->counted.refCount);
    request.spTarget = p;
    request.spCaster = aspCaster->ptr;
    TESObjectREFR* q = aspCaster->ptr;
    if (q)
        _InterlockedIncrement(&q->counted.refCount);
    request.spCaster = q;
    request.uiSpellFormID = auiSpellFormID;
    request.uiStatus = auiStatus;
    BSTEventSource_TESMagicWardHitEvent_Notify(QSource_TESMagicWardHitEvent(), &request);
    Release(request.spCaster);
    Release(request.spTarget);
}
}   // namespace ns_TESObjectREFR_Events_SendMagicWardHit

// @f4 0x140436a40  shared/tesforms/world/TESObjectREFR_Events.cpp:1072
struct Object;
struct Owner;
Owner* QSource_TESObjectLoadedEvent(Object* object);
void BSTEventSource_TESObjectLoadedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForObjectLoaded(Object* object)
{
    BSTEventSource_TESObjectLoadedEvent_RegisterSink(QSource_TESObjectLoadedEvent(object), object);
}

// @f4 0x140436a70  shared/tesforms/world/TESObjectREFR_Events.cpp:1079
namespace ns_TESObjectREFR_Events_UnregisterForObjectLoaded {
struct Object;
struct Owner;
Owner* QSource_TESObjectLoadedEvent(Object* object);
void BSTEventSource_TESObjectLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForObjectLoaded(Object* apSink)
{
    BSTEventSource_TESObjectLoadedEvent_UnregisterSink(QSource_TESObjectLoadedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForObjectLoaded

// @f4 0x140436aa0  shared/tesforms/world/TESObjectREFR_Events.cpp:1087
namespace ns_TESObjectREFR_Events_SendObjectLoaded {
struct TESObjectLoadedEvent {
    uint32_t uiFormID;     // 00
    bool bLoaded;        // 04
};
// Get the manager.
void* QSource_TESObjectLoadedEvent();
void BSTEventSource_TESObjectLoadedEvent_Notify(void* manager, const TESObjectLoadedEvent* key);

void TESObjectREFR_Events_SendObjectLoaded(uint32_t auiFormID, bool abLoaded)
{
    TESObjectLoadedEvent key;
    key.uiFormID = auiFormID;
    key.bLoaded = abLoaded;
    BSTEventSource_TESObjectLoadedEvent_Notify(QSource_TESObjectLoadedEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendObjectLoaded

// @f4 0x140436ad0  shared/tesforms/world/TESObjectREFR_Events.cpp:1094
struct Object;
struct Owner;
Owner* QSource_TESOpenCloseEvent(Object* object);
void BSTEventSource_TESOpenCloseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOpenCloseEvent(Object* object)
{
    BSTEventSource_TESOpenCloseEvent_RegisterSink(QSource_TESOpenCloseEvent(object), object);
}

// @f4 0x140436b00  shared/tesforms/world/TESObjectREFR_Events.cpp:1101
namespace ns_TESObjectREFR_Events_UnregisterForOpenCloseEvent {
struct Object;
struct Owner;
Owner* QSource_TESOpenCloseEvent(Object* object);
void BSTEventSource_TESOpenCloseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(Object* apSink)
{
    BSTEventSource_TESOpenCloseEvent_UnregisterSink(QSource_TESOpenCloseEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOpenCloseEvent

// @f4 0x140436b30  shared/tesforms/world/TESObjectREFR_Events.cpp:1110
namespace ns_TESObjectREFR_Events_SendOpenCloseEvent {
// Reference-counted interface embedded at +0x20 of a managed object.
// src: modding community
struct NiRefObject {
    virtual void unkVirtual();
    virtual void Destroy();
    volatile long refCount;  // +0x08
};

struct TESObjectREFR {
    uint64_t unk00, unk08, unk10, unk18;
    NiRefObject refCounted;  // +0x20
};

struct TESOpenCloseEvent {
    TESObjectREFR* pRef;
    TESObjectREFR* pActiveRef;
    bool bOpened;
};

// Takes the address of the slot: increment the reference count of the object it holds.
static inline void addRef(TESObjectREFR** pp) {
    TESObjectREFR* p = *pp;
    if (p)
        _InterlockedIncrement(&p->refCounted.refCount);
    *pp = p;
}

extern "C" {
void* QSource_TESOpenCloseEvent(TESObjectREFR** a, TESObjectREFR** b, bool c);
void BSTEventSource_TESOpenCloseEvent_Notify(void* result, TESOpenCloseEvent* h);
}

void TESObjectREFR_Events_SendOpenCloseEvent(TESObjectREFR** apRef, TESObjectREFR** apActiveRef, bool abIsOpened) {
    TESOpenCloseEvent h;
    h.pRef = *apRef;
    addRef(&h.pRef);
    h.pActiveRef = *apActiveRef;
    addRef(&h.pActiveRef);
    h.bOpened = abIsOpened;
    void* result = QSource_TESOpenCloseEvent(apRef, apActiveRef, abIsOpened);
    BSTEventSource_TESOpenCloseEvent_Notify(result, &h);

    if (h.pActiveRef) {
        NiRefObject* rc = &h.pActiveRef->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
    if (h.pRef) {
        NiRefObject* rc = &h.pRef->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
}
}   // namespace ns_TESObjectREFR_Events_SendOpenCloseEvent

// @f4 0x140436bd0  shared/tesforms/world/TESObjectREFR_Events.cpp:1117
struct Object;
struct Owner;
Owner* QSource_TESPackageEvent(Object* object);
void BSTEventSource_TESPackageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPackage(Object* object)
{
    BSTEventSource_TESPackageEvent_RegisterSink(QSource_TESPackageEvent(object), object);
}

// @f4 0x140436c00  shared/tesforms/world/TESObjectREFR_Events.cpp:1124
namespace ns_TESObjectREFR_Events_UnregisterForPackage {
struct Object;
struct Owner;
Owner* QSource_TESPackageEvent(Object* object);
void BSTEventSource_TESPackageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPackage(Object* apSink)
{
    BSTEventSource_TESPackageEvent_UnregisterSink(QSource_TESPackageEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPackage

// @f4 0x140436c30  shared/tesforms/world/TESObjectREFR_Events.cpp:1133
namespace ns_TESObjectREFR_Events_SendPackage {
struct Object;
struct TESObjectREFR;
struct Object3;
struct NiRefObject;

struct Object
{
    TESObjectREFR* m0; // +0x0
};

struct TESObjectREFR
{
    uint8_t pad0[0x28];
    int m_uiRefCount; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_TESPackageEvent(int, Object*, int);
void* BSTEventSource_TESPackageEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendPackage(unsigned int auiPackageFormID, Object* ahActor, int aeType)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)ahActor->m0;
    void* value2 = ahActor->m0;
    if (ahActor->m0 != 0)
    {
        void* value = ahActor->m0;
        _InterlockedIncrement((long*)&ahActor->m0->m_uiRefCount);
        value2 = value;
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = auiPackageFormID;
    tmp.mc = aeType;
    void* result = QSource_TESPackageEvent(auiPackageFormID, ahActor, aeType);
    BSTEventSource_TESPackageEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendPackage

// @f4 0x140436ca0  shared/tesforms/world/TESObjectREFR_Events.cpp:1140
struct Object;
struct Owner;
Owner* QSource_TESPerkEntryRunEvent(Object* object);
void BSTEventSource_TESPerkEntryRunEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPerkEntryRun(Object* object)
{
    BSTEventSource_TESPerkEntryRunEvent_RegisterSink(QSource_TESPerkEntryRunEvent(object), object);
}

// @f4 0x140436cd0  shared/tesforms/world/TESObjectREFR_Events.cpp:1147
namespace ns_TESObjectREFR_Events_UnregisterForPerkEntryRun {
struct Object;
struct Owner;
Owner* QSource_TESPerkEntryRunEvent(Object* object);
void BSTEventSource_TESPerkEntryRunEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPerkEntryRun(Object* apSink)
{
    BSTEventSource_TESPerkEntryRunEvent_UnregisterSink(QSource_TESPerkEntryRunEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPerkEntryRun

// @f4 0x140436d00  shared/tesforms/world/TESObjectREFR_Events.cpp:1156
namespace ns_TESObjectREFR_Events_SendPerkEntryRun {
struct FirstBase {
    virtual void unk00();
    uint8_t unk08[0x18];
};

struct NiRefObject {
    virtual void unk00();
    virtual void release();
    long m_uiRefCount;

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->m_uiRefCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct TESObjectREFR : FirstBase, NiRefObject {
};

struct TESPerkEntryRunEvent {
    TESObjectREFR* pTargetRef;
    TESObjectREFR* pPerkOwner;
    uint32_t uiPerkFormID;
    uint16_t usPerkEntryID;
};

static inline TESObjectREFR* retain(TESObjectREFR* ptr)
{
    if (ptr)
        _InterlockedIncrement(&ptr->m_uiRefCount);
    return ptr;
}

void* QSource_TESPerkEntryRunEvent(uint32_t value, uint16_t index, TESObjectREFR** a, TESObjectREFR** b);
void BSTEventSource_TESPerkEntryRunEvent_Notify(void* result, TESPerkEntryRunEvent* data);

void TESObjectREFR_Events_SendPerkEntryRun(uint32_t auiPerkFormID, uint16_t ausPerkEntryID, TESObjectREFR** apTargetRef, TESObjectREFR** apPerkOwner)
{
    TESPerkEntryRunEvent data;
    TESObjectREFR* first = *apTargetRef;
    data.pTargetRef = first;
    data.pTargetRef = retain(first);
    TESObjectREFR* second = *apPerkOwner;
    data.pPerkOwner = second;
    data.pPerkOwner = retain(second);
    data.uiPerkFormID = auiPerkFormID;
    data.usPerkEntryID = ausPerkEntryID;

    void* result = QSource_TESPerkEntryRunEvent(auiPerkFormID, ausPerkEntryID, apTargetRef, apPerkOwner);
    BSTEventSource_TESPerkEntryRunEvent_Notify(result, &data);

    if (data.pPerkOwner)
        data.pPerkOwner->ReleaseReference();
    if (data.pTargetRef)
        data.pTargetRef->ReleaseReference();
}
}   // namespace ns_TESObjectREFR_Events_SendPerkEntryRun

// @f4 0x140436db0  shared/tesforms/world/TESObjectREFR_Events.cpp:1163
struct Object;
struct Owner;
Owner* QSource_TESPickpocketFailedEvent(Object* object);
void BSTEventSource_TESPickpocketFailedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickpocketFailed(Object* object)
{
    BSTEventSource_TESPickpocketFailedEvent_RegisterSink(QSource_TESPickpocketFailedEvent(object), object);
}

// @f4 0x140436de0  shared/tesforms/world/TESObjectREFR_Events.cpp:1170
namespace ns_TESObjectREFR_Events_UnregisterForPickpocketFailed {
struct Object;
struct Owner;
Owner* QSource_TESPickpocketFailedEvent(Object* object);
void BSTEventSource_TESPickpocketFailedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickpocketFailed(Object* apSink)
{
    BSTEventSource_TESPickpocketFailedEvent_UnregisterSink(QSource_TESPickpocketFailedEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPickpocketFailed

// @f4 0x140436e70  shared/tesforms/world/TESObjectREFR_Events.cpp:1184
struct Object;
struct Owner;
Owner* QSource_TESQuestInitEvent(Object* object);
void BSTEventSource_TESQuestInitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestInit(Object* object)
{
    BSTEventSource_TESQuestInitEvent_RegisterSink(QSource_TESQuestInitEvent(object), object);
}

// @f4 0x140436ea0  shared/tesforms/world/TESObjectREFR_Events.cpp:1191
namespace ns_TESObjectREFR_Events_UnregisterForQuestInit {
struct Object;
struct Owner;
Owner* QSource_TESQuestInitEvent(Object* object);
void BSTEventSource_TESQuestInitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestInit(Object* apSink)
{
    BSTEventSource_TESQuestInitEvent_UnregisterSink(QSource_TESQuestInitEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForQuestInit

// @f4 0x140436ed0  shared/tesforms/world/TESObjectREFR_Events.cpp:1198
void* QSource_TESQuestInitEvent();
void BSTEventSource_TESQuestInitEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendQuestInit(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESQuestInitEvent_Notify(QSource_TESQuestInitEvent(), &iValue);
}

// @f4 0x140436f00  shared/tesforms/world/TESObjectREFR_Events.cpp:1205
namespace ns_TESObjectREFR_Events_RegisterForQuestStage {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageEvent(Object* object);
void BSTEventSource_TESQuestStageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStage(Object* apSink)
{
    BSTEventSource_TESQuestStageEvent_RegisterSink(QSource_TESQuestStageEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStage

// @f4 0x140436f30  shared/tesforms/world/TESObjectREFR_Events.cpp:1212
struct Object;
struct Owner;
Owner* QSource_TESQuestStageEvent(Object* object);
void BSTEventSource_TESQuestStageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStage(Object* object)
{
    BSTEventSource_TESQuestStageEvent_UnregisterSink(QSource_TESQuestStageEvent(object), object);
}

// @f4 0x140436f60  shared/tesforms/world/TESObjectREFR_Events.cpp:1223
namespace ns_TESObjectREFR_Events_SendQuestStage {
uint64_t QSource_TESQuestStageEvent();
uint64_t BSTEventSource_TESQuestStageEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class IEventCallback {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendQuestStage(uint64_t auiQuestFormID, uint64_t ausStageID, uint64_t aucItemID, uint64_t apCallback)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint16_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(apCallback);
    localState1.value1 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    localState1.value2 = static_cast<uint32_t>(auiQuestFormID);
    localState1.value3 = static_cast<uint16_t>(ausStageID);
    localState1.value4 = static_cast<uint8_t>(aucItemID);
    const uint64_t callResult351 = QSource_TESQuestStageEvent();
    const uint64_t callResult481 = BSTEventSource_TESQuestStageEvent_Notify(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value12 = localState1.value1;
    if (value12 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value12)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value12);
            const uint64_t callResult771 = reinterpret_cast<IEventCallback*>(value12)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStage

// @f4 0x140436fc0  shared/tesforms/world/TESObjectREFR_Events.cpp:1230
namespace ns_TESObjectREFR_Events_RegisterForQuestStageItemDone {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageItemDoneEvent(Object* object);
void BSTEventSource_TESQuestStageItemDoneEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStageItemDone(Object* apSink)
{
    BSTEventSource_TESQuestStageItemDoneEvent_RegisterSink(QSource_TESQuestStageItemDoneEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStageItemDone

// @f4 0x140436ff0  shared/tesforms/world/TESObjectREFR_Events.cpp:1237
struct Object;
struct Owner;
Owner* QSource_TESQuestStageItemDoneEvent(Object* object);
void BSTEventSource_TESQuestStageItemDoneEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStageItemDone(Object* object)
{
    BSTEventSource_TESQuestStageItemDoneEvent_UnregisterSink(QSource_TESQuestStageItemDoneEvent(object), object);
}

// @f4 0x140437020  shared/tesforms/world/TESObjectREFR_Events.cpp:1246
namespace ns_TESObjectREFR_Events_SendQuestStageItemDone {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned short u4;
	unsigned char u6;
	char pad07[0x1];
};

unsigned __int64 QSource_TESQuestStageItemDoneEvent();
void BSTEventSource_TESQuestStageItemDoneEvent_Notify(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStageItemDone(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiQuestFormID;
	kLocal20.u4 = (unsigned short)ausStageID;
	kLocal20.u6 = (unsigned char)aucItemID;
	unsigned __int64 tESQuestStageItemDoneEvent = QSource_TESQuestStageItemDoneEvent();
	BSTEventSource_TESQuestStageItemDoneEvent_Notify(tESQuestStageItemDoneEvent, &kLocal20);
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStageItemDone

// @f4 0x140437050  shared/tesforms/world/TESObjectREFR_Events.cpp:1253
namespace ns_TESObjectREFR_Events_RegisterForQuestStartStop {
struct Object;
struct Owner;
Owner* QSource_TESQuestStartStopEvent(Object* object);
void BSTEventSource_TESQuestStartStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStartStop(Object* apSink)
{
    BSTEventSource_TESQuestStartStopEvent_RegisterSink(QSource_TESQuestStartStopEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStartStop

// @f4 0x140437080  shared/tesforms/world/TESObjectREFR_Events.cpp:1260
struct Object;
struct Owner;
Owner* QSource_TESQuestStartStopEvent(Object* object);
void BSTEventSource_TESQuestStartStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStartStop(Object* object)
{
    BSTEventSource_TESQuestStartStopEvent_UnregisterSink(QSource_TESQuestStartStopEvent(object), object);
}

// @f4 0x1404370b0  shared/tesforms/world/TESObjectREFR_Events.cpp:1269
namespace ns_TESObjectREFR_Events_SendQuestStartStop {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	char pad06[0x2];
};

unsigned __int64 QSource_TESQuestStartStopEvent();
void BSTEventSource_TESQuestStartStopEvent_Notify(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStartStop(unsigned int auiQuestFormID, bool abQuestStarted, bool abQuestFailed)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiQuestFormID;
	kLocal20.u4 = (unsigned char)abQuestStarted;
	kLocal20.u5 = (unsigned char)abQuestFailed;
	unsigned __int64 tESQuestStartStopEvent = QSource_TESQuestStartStopEvent();
	BSTEventSource_TESQuestStartStopEvent_Notify(tESQuestStartStopEvent, &kLocal20);
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStartStop

// @f4 0x1404370e0  shared/tesforms/world/TESObjectREFR_Events.cpp:1276
namespace ns_TESObjectREFR_Events_RegisterForReset {
struct Object;
struct Owner;
Owner* QSource_TESResetEvent(Object* object);
void BSTEventSource_TESResetEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForReset(Object* apSink)
{
    BSTEventSource_TESResetEvent_RegisterSink(QSource_TESResetEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForReset

// @f4 0x140437110  shared/tesforms/world/TESObjectREFR_Events.cpp:1283
struct Object;
struct Owner;
Owner* QSource_TESResetEvent(Object* object);
void BSTEventSource_TESResetEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForReset(Object* object)
{
    BSTEventSource_TESResetEvent_UnregisterSink(QSource_TESResetEvent(object), object);
}

// @f4 0x1404371a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1297
namespace ns_TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent {
struct Object;
struct Owner;
Owner* QSource_TESResolveNPCTemplatesEvent(Object* object);
void BSTEventSource_TESResolveNPCTemplatesEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(Object* apSink)
{
    BSTEventSource_TESResolveNPCTemplatesEvent_RegisterSink(QSource_TESResolveNPCTemplatesEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent

// @f4 0x1404371d0  shared/tesforms/world/TESObjectREFR_Events.cpp:1304
struct Object;
struct Owner;
Owner* QSource_TESResolveNPCTemplatesEvent(Object* object);
void BSTEventSource_TESResolveNPCTemplatesEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(Object* object)
{
    BSTEventSource_TESResolveNPCTemplatesEvent_UnregisterSink(QSource_TESResolveNPCTemplatesEvent(object), object);
}

// @f4 0x140437200  shared/tesforms/world/TESObjectREFR_Events.cpp:1311
namespace ns_TESObjectREFR_Events_SendResolveNPCTemplatesEvent {
void* QSource_TESResolveNPCTemplatesEvent();
void BSTEventSource_TESResolveNPCTemplatesEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendResolveNPCTemplatesEvent(unsigned int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESResolveNPCTemplatesEvent_Notify(QSource_TESResolveNPCTemplatesEvent(), &iValue);
}
}   // namespace ns_TESObjectREFR_Events_SendResolveNPCTemplatesEvent

// @f4 0x140437230  shared/tesforms/world/TESObjectREFR_Events.cpp:1318
struct Object;
struct Owner;
Owner* QSource_TESSceneEvent(Object* object);
void BSTEventSource_TESSceneEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScene(Object* object)
{
    BSTEventSource_TESSceneEvent_RegisterSink(QSource_TESSceneEvent(object), object);
}

// @f4 0x140437260  shared/tesforms/world/TESObjectREFR_Events.cpp:1325
namespace ns_TESObjectREFR_Events_UnregisterForScene {
struct Object;
struct Owner;
Owner* QSource_TESSceneEvent(Object* object);
void BSTEventSource_TESSceneEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScene(Object* apSink)
{
    BSTEventSource_TESSceneEvent_UnregisterSink(QSource_TESSceneEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForScene

// @f4 0x140437290  shared/tesforms/world/TESObjectREFR_Events.cpp:1336
namespace ns_TESObjectREFR_Events_SendScene {
uint64_t QSource_TESSceneEvent();
uint64_t BSTEventSource_TESSceneEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class IEventCallback {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendScene(uint64_t auiSceneFormID, uint64_t aeType, uint64_t ausQuestStageID, uint64_t apCallback)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint16_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(apCallback);
    localState1.value1 = static_cast<uint32_t>(auiSceneFormID);
    localState1.value2 = static_cast<uint32_t>(aeType);
    localState1.value3 = static_cast<uint16_t>(ausQuestStageID);
    localState1.value4 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    const uint64_t callResult351 = QSource_TESSceneEvent();
    const uint64_t callResult481 = BSTEventSource_TESSceneEvent_Notify(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value42 = localState1.value4;
    if (value42 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value42)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value42);
            const uint64_t callResult771 = reinterpret_cast<IEventCallback*>(value42)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendScene

// @f4 0x1404372f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1343
struct Object;
struct Owner;
Owner* QSource_TESSceneActionEvent(Object* object);
void BSTEventSource_TESSceneActionEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSceneAction(Object* object)
{
    BSTEventSource_TESSceneActionEvent_RegisterSink(QSource_TESSceneActionEvent(object), object);
}

// @f4 0x140437320  shared/tesforms/world/TESObjectREFR_Events.cpp:1350
namespace ns_TESObjectREFR_Events_UnregisterForSceneAction {
struct Object;
struct Owner;
Owner* QSource_TESSceneActionEvent(Object* object);
void BSTEventSource_TESSceneActionEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSceneAction(Object* apSink)
{
    BSTEventSource_TESSceneActionEvent_UnregisterSink(QSource_TESSceneActionEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSceneAction

// @f4 0x140437350  shared/tesforms/world/TESObjectREFR_Events.cpp:1363
namespace ns_TESObjectREFR_Events_SendSceneAction {
uint64_t QSource_TESSceneActionEvent(uint64_t);
uint64_t BSTEventSource_TESSceneActionEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class IEventCallback {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendSceneAction(uint64_t auiSceneFormID, uint64_t auiActionID, uint64_t auiQuestFormID, uint64_t auiAliasID, uint64_t ausQuestStageID, uint64_t apCallback)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
        uint16_t value5;
        uint64_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint32_t>(auiSceneFormID);
    localState1.value2 = static_cast<uint32_t>(auiActionID);
    localState1.value5 = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausQuestStageID)));
    localState1.value3 = static_cast<uint32_t>(auiQuestFormID);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(apCallback);
    localState1.value4 = static_cast<uint32_t>(auiAliasID);
    localState1.value6 = value321;
    if (!(value321 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
    }
    const uint64_t callResult541 = QSource_TESSceneActionEvent(value321);
    const uint64_t callResult671 = BSTEventSource_TESSceneActionEvent_Notify(callResult541, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value62 = localState1.value6;
    if (value62 == 0) {
        return callResult671;
    } else {
        const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value62)->value));
        if (atomicValue821 != 0) {
            return callResult671;
        } else {
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value62);
            const uint64_t callResult961 = reinterpret_cast<IEventCallback*>(value62)->Invoke(1);
            return callResult961;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSceneAction

// @f4 0x1404373c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1370
struct Object;
struct Owner;
Owner* QSource_TESScenePhaseEvent(Object* object);
void BSTEventSource_TESScenePhaseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScenePhase(Object* object)
{
    BSTEventSource_TESScenePhaseEvent_RegisterSink(QSource_TESScenePhaseEvent(object), object);
}

// @f4 0x1404373f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1377
namespace ns_TESObjectREFR_Events_UnregisterForScenePhase {
struct Object;
struct Owner;
Owner* QSource_TESScenePhaseEvent(Object* object);
void BSTEventSource_TESScenePhaseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScenePhase(Object* apSink)
{
    BSTEventSource_TESScenePhaseEvent_UnregisterSink(QSource_TESScenePhaseEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForScenePhase

// @f4 0x140437420  shared/tesforms/world/TESObjectREFR_Events.cpp:1389
namespace ns_TESObjectREFR_Events_SendScenePhase {
// src: modding community (NiRefObject: reference count at 0x08)
struct IEventCallback
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct LocalNiPointer
{
    LocalNiPointer(const LocalNiPointer& other) : object(other.object)
    {
        if (object)
        {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~LocalNiPointer()
    {
        IEventCallback* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    IEventCallback* object;
};

// The event sent to the handlers.
struct Event
{
    Event(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const LocalNiPointer& e) : a(a), b(b), c(c), d(d), e(e) {}

    uint32_t            a; // 0x00
    uint32_t            b; // 0x04
    uint32_t            c; // 0x08
    uint16_t            d; // 0x0C
    LocalNiPointer e; // 0x10
};

struct Dispatcher
{
    void BSTEventSource_TESScenePhaseEvent_Notify(const Event* event) throw(); // sends the event
};

Dispatcher* QSource_TESScenePhaseEvent() throw(); // the dispatcher

// Sends the event built from the arguments.
void TESObjectREFR_Events_SendScenePhase(uint32_t auiSceneFormID, uint32_t auiPhaseIndex, uint32_t aeType, uint16_t ausQuestStageID, const LocalNiPointer& apCallback)
{
    Event event(auiSceneFormID, auiPhaseIndex, aeType, ausQuestStageID, apCallback);
    QSource_TESScenePhaseEvent()->BSTEventSource_TESScenePhaseEvent_Notify(&event);
}
}   // namespace ns_TESObjectREFR_Events_SendScenePhase

// @f4 0x140437490  shared/tesforms/world/TESObjectREFR_Events.cpp:1396
struct Object;
struct Owner;
Owner* QSource_TESSellEvent(Object* object);
void BSTEventSource_TESSellEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSellEvent(Object* object)
{
    BSTEventSource_TESSellEvent_RegisterSink(QSource_TESSellEvent(object), object);
}

// @f4 0x1404374c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1403
namespace ns_TESObjectREFR_Events_UnregisterForSellEvent {
struct Object;
struct Owner;
Owner* QSource_TESSellEvent(Object* object);
void BSTEventSource_TESSellEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSellEvent(Object* apSink)
{
    BSTEventSource_TESSellEvent_UnregisterSink(QSource_TESSellEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSellEvent

// @f4 0x1404374f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1412
namespace ns_TESObjectREFR_Events_SendSellEvent {
extern "C" void* QSource_TESSellEvent();
extern "C" void BSTEventSource_TESSellEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct DecRef {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
    uint16_t unk0c;
};

extern "C" void TESObjectREFR_Events_SendSellEvent(Cls* apSellerActor, uint32_t auiBuyerContainerID, uint16_t ausUniqueID)
{
    void* rax = apSellerActor->unk00;
    Arg arg;
    arg.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = auiBuyerContainerID;
    arg.unk0c = ausUniqueID;
    void* r = QSource_TESSellEvent();
    BSTEventSource_TESSellEvent_Notify(r, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        DecRef* rc = reinterpret_cast<DecRef*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSellEvent

// @f4 0x140437560  shared/tesforms/world/TESObjectREFR_Events.cpp:1419
struct Object;
struct Owner;
Owner* QSource_TESSleepStartEvent(Object* object);
void BSTEventSource_TESSleepStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStartEvent(Object* object)
{
    BSTEventSource_TESSleepStartEvent_RegisterSink(QSource_TESSleepStartEvent(object), object);
}

// @f4 0x140437590  shared/tesforms/world/TESObjectREFR_Events.cpp:1426
namespace ns_TESObjectREFR_Events_UnregisterForSleepStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStartEvent(Object* object);
void BSTEventSource_TESSleepStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStartEvent(Object* apSink)
{
    BSTEventSource_TESSleepStartEvent_UnregisterSink(QSource_TESSleepStartEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSleepStartEvent

// @f4 0x1404375c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1434
namespace ns_TESObjectREFR_Events_SendSleepStartEvent {


struct TESSleepStartEvent {
    TESSleepStartEvent(float start, float end, NiPointer<TESObjectREFR> bed) throw()
        : fStartTime(start), fDesiredEndTime(end), spBed(bed) {}
    float fStartTime;
    float fDesiredEndTime;
    NiPointer<TESObjectREFR> spBed;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESSleepStartEvent>* QSource_TESSleepStartEvent() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404375c0
void SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed);
}

void TESObjectREFR_Events::SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed)
{
    TESSleepStartEvent evn(afStartTime, afDesiredEndTime, aBed);
    QSource_TESSleepStartEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendSleepStartEvent

// @f4 0x140437660  shared/tesforms/world/TESObjectREFR_Events.cpp:1441
struct Object;
struct Owner;
Owner* QSource_TESSleepStopEvent(Object* object);
void BSTEventSource_TESSleepStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStopEvent(Object* object)
{
    BSTEventSource_TESSleepStopEvent_RegisterSink(QSource_TESSleepStopEvent(object), object);
}

// @f4 0x140437690  shared/tesforms/world/TESObjectREFR_Events.cpp:1448
namespace ns_TESObjectREFR_Events_UnregisterForSleepStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStopEvent(Object* object);
void BSTEventSource_TESSleepStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStopEvent(Object* apSink)
{
    BSTEventSource_TESSleepStopEvent_UnregisterSink(QSource_TESSleepStopEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSleepStopEvent

// @f4 0x1404376c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1456
namespace ns_TESObjectREFR_Events_SendSleepStopEvent {
struct Object;
struct TESObjectREFR;
struct NiRefObject;
struct Object4;
struct Object5;

struct Object
{
    TESObjectREFR* m0;
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis(Object*);
    int m_uiRefCount;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct StackObj20
{
    unsigned char m0;
    uint8_t pad1[0x7];
    Object4* m8;
};


void* QSource_TESSleepStopEvent();
void* BSTEventSource_TESSleepStopEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendSleepStopEvent(bool abInterrupted, Object* aBed)
{
    StackObj20 tmp;
    TESObjectREFR* value2 = aBed->m0;
    if (aBed->m0 != 0)
    {
        void* value = aBed->m0;
        _InterlockedIncrement((long*)&aBed->m0->m_uiRefCount);
        value2 = (TESObjectREFR*)value;
    }
    tmp.m0 = abInterrupted;
    tmp.m8 = (Object4*)value2;
    if (value2 != 0)
    {
        _InterlockedIncrement((long*)&value2->m_uiRefCount);
    }
    tmp.m8 = (Object4*)value2;
    if (value2 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(aBed);
        }
    }
    void* result3 = QSource_TESSleepStopEvent();
    BSTEventSource_TESSleepStopEvent_Notify(result3, &tmp);
    int value11 = -1;
    if (tmp.m8 != 0)
    {
        Object5* sub2 = (Object5*)&tmp.m8->m20;
        value11 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, value11) - 1;
        if ((value11 & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSleepStopEvent

// @f4 0x140437750  shared/tesforms/world/TESObjectREFR_Events.cpp:1463
struct Object;
struct Owner;
Owner* QSource_TESSpellCastEvent(Object* object);
void BSTEventSource_TESSpellCastEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSpellCast(Object* object)
{
    BSTEventSource_TESSpellCastEvent_RegisterSink(QSource_TESSpellCastEvent(object), object);
}

// @f4 0x140437780  shared/tesforms/world/TESObjectREFR_Events.cpp:1470
namespace ns_TESObjectREFR_Events_UnregisterForSpellCast {
struct Object;
struct Owner;
Owner* QSource_TESSpellCastEvent(Object* object);
void BSTEventSource_TESSpellCastEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSpellCast(Object* apSink)
{
    BSTEventSource_TESSpellCastEvent_UnregisterSink(QSource_TESSpellCastEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSpellCast

// @f4 0x1404377b0  shared/tesforms/world/TESObjectREFR_Events.cpp:1478
namespace ns_TESObjectREFR_Events_SendSpellCast {
extern "C" void* QSource_TESSpellCastEvent();
extern "C" void BSTEventSource_TESSpellCastEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCountedInc {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendSpellCast(Cls* ahCaster, uint32_t auiSpellFormID)
{
    Arg arg;
    void* rax = ahCaster->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc* rc0 = reinterpret_cast<RefCountedInc*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = auiSpellFormID;
    void* result = QSource_TESSpellCastEvent();
    BSTEventSource_TESSpellCastEvent_Notify(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec* rc = reinterpret_cast<RefCountedDec*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSpellCast

// @f4 0x140437810  shared/tesforms/world/TESObjectREFR_Events.cpp:1485
struct Object;
struct Owner;
Owner* QSource_TESTopicInfoEvent(Object* object);
void BSTEventSource_TESTopicInfoEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTopicInfo(Object* object)
{
    BSTEventSource_TESTopicInfoEvent_RegisterSink(QSource_TESTopicInfoEvent(object), object);
}

// @f4 0x140437840  shared/tesforms/world/TESObjectREFR_Events.cpp:1492
namespace ns_TESObjectREFR_Events_UnregisterForTopicInfo {
struct Object;
struct Owner;
Owner* QSource_TESTopicInfoEvent(Object* object);
void BSTEventSource_TESTopicInfoEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTopicInfo(Object* apSink)
{
    BSTEventSource_TESTopicInfoEvent_UnregisterSink(QSource_TESTopicInfoEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTopicInfo

// @f4 0x140437870  shared/tesforms/world/TESObjectREFR_Events.cpp:1504
namespace ns_TESObjectREFR_Events_SendTopicInfo {
// A reference header reached through a sub-object at +0x20 of the owning
// object; the count is eight bytes in and slot 1 of its vtable destroys it.
struct NiRefObject
{
    virtual void Slot0();
    virtual void Release();          // slot 1
    volatile long m_iCount;          // +0x08
};

struct TESObjectREFR
{
    uint8_t m_auGap00[0x20];
    NiRefObject m_ref;                  // +0x20
};

struct IEventCallback
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_lRefCount;       // +0x08
};

// The payload handed to the task dispatcher.
struct TESTopicInfoEvent
{
    TESObjectREFR*     hSpeakerRef;             // +0x00
    IEventCallback* pCallback;               // +0x08
    int32_t    uiTopicInfoFormID;             // +0x10
    int32_t    eType;            // +0x14
    uint16_t   usStage;            // +0x18
};

extern "C" void* QSource_TESTopicInfoEvent();
extern "C" void BSTEventSource_TESTopicInfoEvent_Notify(void* pTable, TESTopicInfoEvent* pParams);

// src: reasoned name — builds the task payload from the caller's arguments and
// hands it to the task table.
void TESObjectREFR_Events_SendTopicInfo(unsigned int auiTopicInfoFormID, TESObjectREFR** ahSpeaker, int32_t aeType, uint16_t ausStage,
                   IEventCallback** apCallback)
{
    TESTopicInfoEvent params;

    TESObjectREFR* pAsset = *ahSpeaker;
    params.hSpeakerRef = pAsset;
    if (pAsset)
        _InterlockedIncrement(&pAsset->m_ref.m_iCount);
    params.hSpeakerRef = pAsset;

    params.pCallback = *apCallback;
    if (params.pCallback)
        _InterlockedIncrement(&params.pCallback->m_lRefCount);

    params.uiTopicInfoFormID = auiTopicInfoFormID;
    params.eType = aeType;
    params.usStage = ausStage;

    BSTEventSource_TESTopicInfoEvent_Notify(QSource_TESTopicInfoEvent(), &params);

    if (params.pCallback)
    {
        IEventCallback* pRef = params.pCallback;
        if (_InterlockedDecrement(&pRef->m_lRefCount) == 0)
            pRef->DeleteThis(1);
    }

    if (params.hSpeakerRef)
    {
        NiRefObject* pRef = &params.hSpeakerRef->m_ref;
        if ((_InterlockedDecrement(&pRef->m_iCount) & 0x3ff) == 0)
            pRef->Release();
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTopicInfo

// @f4 0x140437910  shared/tesforms/world/TESObjectREFR_Events.cpp:1511
struct Object;
struct Owner;
Owner* QSource_TESTrackedStatsEvent(Object* object);
void BSTEventSource_TESTrackedStatsEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrackedStatsEvent(Object* object)
{
    BSTEventSource_TESTrackedStatsEvent_RegisterSink(QSource_TESTrackedStatsEvent(object), object);
}

// @f4 0x140437940  shared/tesforms/world/TESObjectREFR_Events.cpp:1518
namespace ns_TESObjectREFR_Events_UnregisterForTrackedStatsEvent {
struct Object;
struct Owner;
Owner* QSource_TESTrackedStatsEvent(Object* object);
void BSTEventSource_TESTrackedStatsEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrackedStatsEvent(Object* apSink)
{
    BSTEventSource_TESTrackedStatsEvent_UnregisterSink(QSource_TESTrackedStatsEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTrackedStatsEvent

// @f4 0x140437970  shared/tesforms/world/TESObjectREFR_Events.cpp:1526
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void* QSource_TESTrackedStatsEvent();
extern "C" void BSTEventSource_TESTrackedStatsEvent_Notify(void* self, void* item);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void TESObjectREFR_Events_SendTrackedStatsEvent(void* src, uint32_t value)
{
    uint8_t local[0x10];
    BSFixedString_ctor_2(local, src);
    *reinterpret_cast<uint32_t*>(local + 8) = value;
    void* obj = QSource_TESTrackedStatsEvent();
    BSTEventSource_TESTrackedStatsEvent_Notify(obj, local);
    BSFixedString_dtor(local);
}

// @f4 0x1404379c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1533
namespace ns_TESObjectREFR_Events_RegisterForTranslationEvent {
struct Object;
struct Owner;
Owner* QSource_TESObjectREFRTranslationEvent(Object* object);
void BSTEventSource_TESObjectREFRTranslationEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTranslationEvent(Object* apSink)
{
    BSTEventSource_TESObjectREFRTranslationEvent_RegisterSink(QSource_TESObjectREFRTranslationEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTranslationEvent

// @f4 0x1404379f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1540
struct Object;
struct Owner;
Owner* QSource_TESObjectREFRTranslationEvent(Object* object);
void BSTEventSource_TESObjectREFRTranslationEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTranslationEvent(Object* object)
{
    BSTEventSource_TESObjectREFRTranslationEvent_UnregisterSink(QSource_TESObjectREFRTranslationEvent(object), object);
}

// @f4 0x140437a20  shared/tesforms/world/TESObjectREFR_Events.cpp:1548
namespace ns_TESObjectREFR_Events_SendTranslationEvent {
extern "C" void* QSource_TESObjectREFRTranslationEvent();
extern "C" void BSTEventSource_TESObjectREFRTranslationEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCountedInc {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendTranslationEvent(Cls* aspRef, uint32_t aeType)
{
    Arg arg;
    void* rax = aspRef->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc* rc0 = reinterpret_cast<RefCountedInc*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = aeType;
    void* result = QSource_TESObjectREFRTranslationEvent();
    BSTEventSource_TESObjectREFRTranslationEvent_Notify(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec* rc = reinterpret_cast<RefCountedDec*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTranslationEvent

// @f4 0x140437a80  shared/tesforms/world/TESObjectREFR_Events.cpp:1555
namespace ns_TESObjectREFR_Events_RegisterForTrapHit {
struct Object;
struct Owner;
Owner* QSource_TESTrapHitEvent(Object* object);
void BSTEventSource_TESTrapHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrapHit(Object* apSink)
{
    BSTEventSource_TESTrapHitEvent_RegisterSink(QSource_TESTrapHitEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTrapHit

// @f4 0x140437ab0  shared/tesforms/world/TESObjectREFR_Events.cpp:1562
struct Object;
struct Owner;
Owner* QSource_TESTrapHitEvent(Object* object);
void BSTEventSource_TESTrapHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrapHit(Object* object)
{
    BSTEventSource_TESTrapHitEvent_UnregisterSink(QSource_TESTrapHitEvent(object), object);
}

// @f4 0x140437ae0  shared/tesforms/world/TESObjectREFR_Events.cpp:1583
namespace ns_TESObjectREFR_Events_SendTrapHit {
// TESObjectREFR_Events_SendTrapHit: builds an event from the two references, the two positions and the extra
// values, sends it through the event source, then drops the references it took.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class TESObjectREFR : public RefObjectBase, public NiRefObject
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(TESObjectREFR* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&a_object->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            NiRefObject* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    TESObjectREFR* object;
};

struct hkVector4f
{
    hkVector4f(const hkVector4f& a_rhs) throw() : value(a_rhs.value) {}

    __m128 value;
};

struct RefPairEvent
{
    RefPairEvent(const EventRefPtr& a_first, const EventRefPtr& a_second, unsigned int a_type,
                 const hkVector4f& a_from, const hkVector4f& a_to, unsigned int a_value1,
                 bool a_flag, unsigned int a_value2) throw() :
        first(a_first),
        second(a_second),
        type(a_type),
        from(a_from),
        to(a_to),
        value1(a_value1),
        value2(a_value2),
        flag(a_flag)
    {
    }

    EventRefPtr first;
    EventRefPtr second;
    unsigned int type;
    hkVector4f from;
    hkVector4f to;
    unsigned int value1;
    unsigned int value2;
    bool flag;
};

struct RefPairEventSource;

RefPairEventSource* QSource_TESTrapHitEvent() throw();
void BSTEventSource_TESTrapHitEvent_Notify(RefPairEventSource* a_source, RefPairEvent* a_event) throw();

void TESObjectREFR_Events_SendTrapHit(unsigned int aeEventType, const EventRefPtr& ahTrap, const EventRefPtr& ahActionRef,
                   const hkVector4f& arTrapVelocity, const hkVector4f& arTrapLocation, unsigned int aeMaterial,
                   bool abInitialHit, unsigned int aeMotionType)
{
    RefPairEvent event(ahTrap, ahActionRef, aeEventType, arTrapVelocity, arTrapLocation, aeMaterial, abInitialHit, aeMotionType);
    BSTEventSource_TESTrapHitEvent_Notify(QSource_TESTrapHitEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendTrapHit

// @f4 0x140437bc0  shared/tesforms/world/TESObjectREFR_Events.cpp:1590
namespace ns_TESObjectREFR_Events_RegisterForTrigger {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEvent(Object* object);
void BSTEventSource_TESTriggerEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrigger(Object* apSink)
{
    BSTEventSource_TESTriggerEvent_RegisterSink(QSource_TESTriggerEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTrigger

// @f4 0x140437bf0  shared/tesforms/world/TESObjectREFR_Events.cpp:1597
struct Object;
struct Owner;
Owner* QSource_TESTriggerEvent(Object* object);
void BSTEventSource_TESTriggerEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrigger(Object* object)
{
    BSTEventSource_TESTriggerEvent_UnregisterSink(QSource_TESTriggerEvent(object), object);
}

// @f4 0x140437c20  shared/tesforms/world/TESObjectREFR_Events.cpp:1605
namespace ns_TESObjectREFR_Events_SendTrigger {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESTriggerEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTrigger(SmartPointer& ahTrigger, SmartPointer& ahActionRef)
{
    SmartPointer pair[2] = { ahTrigger, ahActionRef };
    BSTEventSource_TESTriggerEvent_Notify(QSource_TESTriggerEvent(ahTrigger, ahActionRef), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTrigger

// @f4 0x140437cc0  shared/tesforms/world/TESObjectREFR_Events.cpp:1612
namespace ns_TESObjectREFR_Events_RegisterForTriggerEnter {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEnterEvent(Object* object);
void BSTEventSource_TESTriggerEnterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerEnter(Object* apSink)
{
    BSTEventSource_TESTriggerEnterEvent_RegisterSink(QSource_TESTriggerEnterEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTriggerEnter

// @f4 0x140437cf0  shared/tesforms/world/TESObjectREFR_Events.cpp:1619
struct Object;
struct Owner;
Owner* QSource_TESTriggerEnterEvent(Object* object);
void BSTEventSource_TESTriggerEnterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerEnter(Object* object)
{
    BSTEventSource_TESTriggerEnterEvent_UnregisterSink(QSource_TESTriggerEnterEvent(object), object);
}

// @f4 0x140437d20  shared/tesforms/world/TESObjectREFR_Events.cpp:1627
namespace ns_TESObjectREFR_Events_SendTriggerEnter {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESTriggerEnterEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerEnterEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerEnter(SmartPointer& ahTrigger, SmartPointer& ahActionRef)
{
    SmartPointer pair[2] = { ahTrigger, ahActionRef };
    BSTEventSource_TESTriggerEnterEvent_Notify(QSource_TESTriggerEnterEvent(ahTrigger, ahActionRef), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTriggerEnter

// @f4 0x140437dc0  shared/tesforms/world/TESObjectREFR_Events.cpp:1634
namespace ns_TESObjectREFR_Events_RegisterForTriggerLeave {
struct Object;
struct Owner;
Owner* QSource_TESTriggerLeaveEvent(Object* object);
void BSTEventSource_TESTriggerLeaveEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerLeave(Object* apSink)
{
    BSTEventSource_TESTriggerLeaveEvent_RegisterSink(QSource_TESTriggerLeaveEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTriggerLeave

// @f4 0x140437df0  shared/tesforms/world/TESObjectREFR_Events.cpp:1641
struct Object;
struct Owner;
Owner* QSource_TESTriggerLeaveEvent(Object* object);
void BSTEventSource_TESTriggerLeaveEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerLeave(Object* object)
{
    BSTEventSource_TESTriggerLeaveEvent_UnregisterSink(QSource_TESTriggerLeaveEvent(object), object);
}

// @f4 0x140437e20  shared/tesforms/world/TESObjectREFR_Events.cpp:1649
namespace ns_TESObjectREFR_Events_SendTriggerLeave {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

void NiRefObject::Destroy()
{
}

void NiRefObject::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct TESObjectREFR
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    NiRefObject ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(TESObjectREFR* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        TESObjectREFR* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    TESObjectREFR* ptr;
};

void* QSource_TESTriggerLeaveEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerLeaveEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerLeave(SmartPointer& ahTrigger, SmartPointer& ahActionRef)
{
    SmartPointer pair[2] = { ahTrigger, ahActionRef };
    BSTEventSource_TESTriggerLeaveEvent_Notify(QSource_TESTriggerLeaveEvent(ahTrigger, ahActionRef), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTriggerLeave

// @f4 0x140437ec0  shared/tesforms/world/TESObjectREFR_Events.cpp:1656
namespace ns_TESObjectREFR_Events_RegisterForUniqueIDChange {
struct Object;
struct Owner;
Owner* QSource_TESUniqueIDChangeEvent(Object* object);
void BSTEventSource_TESUniqueIDChangeEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForUniqueIDChange(Object* apSink)
{
    BSTEventSource_TESUniqueIDChangeEvent_RegisterSink(QSource_TESUniqueIDChangeEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForUniqueIDChange

// @f4 0x140437ef0  shared/tesforms/world/TESObjectREFR_Events.cpp:1663
struct Object;
struct Owner;
Owner* QSource_TESUniqueIDChangeEvent(Object* object);
void BSTEventSource_TESUniqueIDChangeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForUniqueIDChange(Object* object)
{
    BSTEventSource_TESUniqueIDChangeEvent_UnregisterSink(QSource_TESUniqueIDChangeEvent(object), object);
}

// @f4 0x140437f20  shared/tesforms/world/TESObjectREFR_Events.cpp:1674
namespace ns_TESObjectREFR_Events_SendUniqueIDChange {
extern "C" void* QSource_TESUniqueIDChangeEvent();
extern "C" void BSTEventSource_TESUniqueIDChangeEvent_Notify(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendUniqueIDChange(uint16_t ausOldUniqueID, uint32_t auiOldBaseID, uint16_t ausNewUniqueID, uint32_t auiNewBaseID, uint32_t auiObjectID)
{
    struct Params {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint16_t unk0c;
        uint16_t unk0e;
    };
    Params params;
    params.unk00 = auiOldBaseID;
    params.unk04 = auiNewBaseID;
    params.unk0c = ausOldUniqueID;
    params.unk0e = ausNewUniqueID;
    params.unk08 = auiObjectID;
    void* obj = QSource_TESUniqueIDChangeEvent();
    BSTEventSource_TESUniqueIDChangeEvent_Notify(obj, &params);
}
}   // namespace ns_TESObjectREFR_Events_SendUniqueIDChange

// @f4 0x140437f60  shared/tesforms/world/TESObjectREFR_Events.cpp:1681
struct Object;
struct Owner;
Owner* QSource_TESWaitStartEvent(Object* object);
void BSTEventSource_TESWaitStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStartEvent(Object* object)
{
    BSTEventSource_TESWaitStartEvent_RegisterSink(QSource_TESWaitStartEvent(object), object);
}

// @f4 0x140437f90  shared/tesforms/world/TESObjectREFR_Events.cpp:1688
namespace ns_TESObjectREFR_Events_UnregisterForWaitStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStartEvent(Object* object);
void BSTEventSource_TESWaitStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStartEvent(Object* apSink)
{
    BSTEventSource_TESWaitStartEvent_UnregisterSink(QSource_TESWaitStartEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWaitStartEvent

// @f4 0x140437fc0  shared/tesforms/world/TESObjectREFR_Events.cpp:1696
namespace ns_TESObjectREFR_Events_SendWaitStartEvent {
struct TESWaitStartEvent {
  float fStartTime;
  float fDesiredEndTime;
};

void *QSource_TESWaitStartEvent();
void BSTEventSource_TESWaitStartEvent_Notify(void *object, const TESWaitStartEvent *pair);

void TESObjectREFR_Events_SendWaitStartEvent(float afStartTime, float afDesiredEndTime) {
  TESWaitStartEvent pair = {afStartTime, afDesiredEndTime};
  void *result = QSource_TESWaitStartEvent();
  BSTEventSource_TESWaitStartEvent_Notify(result, &pair);
}
}   // namespace ns_TESObjectREFR_Events_SendWaitStartEvent

// @f4 0x140437ff0  shared/tesforms/world/TESObjectREFR_Events.cpp:1703
struct Object;
struct Owner;
Owner* QSource_TESWaitStopEvent(Object* object);
void BSTEventSource_TESWaitStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStopEvent(Object* object)
{
    BSTEventSource_TESWaitStopEvent_RegisterSink(QSource_TESWaitStopEvent(object), object);
}

// @f4 0x140438020  shared/tesforms/world/TESObjectREFR_Events.cpp:1710
namespace ns_TESObjectREFR_Events_UnregisterForWaitStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStopEvent(Object* object);
void BSTEventSource_TESWaitStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStopEvent(Object* apSink)
{
    BSTEventSource_TESWaitStopEvent_UnregisterSink(QSource_TESWaitStopEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWaitStopEvent

// @f4 0x140438050  shared/tesforms/world/TESObjectREFR_Events.cpp:1718
uint64_t QSource_TESWaitStopEvent();
uint64_t BSTEventSource_TESWaitStopEvent_Notify(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendWaitStopEvent(uint64_t abInterrupted)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(abInterrupted);
    const uint64_t callResult1 = QSource_TESWaitStopEvent();
    const uint64_t callResult2 = BSTEventSource_TESWaitStopEvent_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}

// @f4 0x140438080  shared/tesforms/world/TESObjectREFR_Events.cpp:1725
namespace ns_TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESSwitchRaceCompleteEvent(Object* object);
void BSTEventSource_TESSwitchRaceCompleteEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(Object* apSink)
{
    BSTEventSource_TESSwitchRaceCompleteEvent_RegisterSink(QSource_TESSwitchRaceCompleteEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent

// @f4 0x1404380b0  shared/tesforms/world/TESObjectREFR_Events.cpp:1732
struct Object;
struct Owner;
Owner* QSource_TESSwitchRaceCompleteEvent(Object* object);
void BSTEventSource_TESSwitchRaceCompleteEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(Object* object)
{
    BSTEventSource_TESSwitchRaceCompleteEvent_UnregisterSink(QSource_TESSwitchRaceCompleteEvent(object), object);
}

// @f4 0x140438140  shared/tesforms/world/TESObjectREFR_Events.cpp:1746
namespace ns_TESObjectREFR_Events_RegisterForConsciousnessEvent {
struct Object;
struct Owner;
Owner* QSource_TESConsciousnessEvent(Object* object);
void BSTEventSource_TESConsciousnessEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForConsciousnessEvent(Object* apSink)
{
    BSTEventSource_TESConsciousnessEvent_RegisterSink(QSource_TESConsciousnessEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForConsciousnessEvent

// @f4 0x140438170  shared/tesforms/world/TESObjectREFR_Events.cpp:1753
struct Object;
struct Owner;
Owner* QSource_TESConsciousnessEvent(Object* object);
void BSTEventSource_TESConsciousnessEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForConsciousnessEvent(Object* object)
{
    BSTEventSource_TESConsciousnessEvent_UnregisterSink(QSource_TESConsciousnessEvent(object), object);
}

// @f4 0x1404381a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1761
namespace ns_TESObjectREFR_Events_SendConsciousnessEvent {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    unsigned char m8; // +0x8
};


void* QSource_TESConsciousnessEvent(unsigned char, Object*);
void* BSTEventSource_TESConsciousnessEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendConsciousnessEvent(bool abUnconscious, Object* aspActor)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)aspActor->m0;
    void* value2 = aspActor->m0;
    if (aspActor->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspActor->m0->m28);
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = abUnconscious;
    void* result = QSource_TESConsciousnessEvent(abUnconscious, aspActor);
    BSTEventSource_TESConsciousnessEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    if (aspActor->m0 != 0)
    {
        Object5* sub2 = (Object5*)&aspActor->m0->m20;
        if (((_InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendConsciousnessEvent

// @f4 0x140438240  shared/tesforms/world/TESObjectREFR_Events.cpp:1768
namespace ns_TESObjectREFR_Events_RegisterForLimbCrippleEvent {
struct Object;
struct Owner;
Owner* QSource_TESLimbCrippleEvent(Object* object);
void BSTEventSource_TESLimbCrippleEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLimbCrippleEvent(Object* apSink)
{
    BSTEventSource_TESLimbCrippleEvent_RegisterSink(QSource_TESLimbCrippleEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLimbCrippleEvent

// @f4 0x140438270  shared/tesforms/world/TESObjectREFR_Events.cpp:1775
struct Object;
struct Owner;
Owner* QSource_TESLimbCrippleEvent(Object* object);
void BSTEventSource_TESLimbCrippleEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLimbCrippleEvent(Object* object)
{
    BSTEventSource_TESLimbCrippleEvent_UnregisterSink(QSource_TESLimbCrippleEvent(object), object);
}

// @f4 0x1404382a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1784
namespace ns_TESObjectREFR_Events_SendLimbCrippleEvent {
void* QSource_TESLimbCrippleEvent(void* a, bool b, void** c, bool d);
void BSTEventSource_TESLimbCrippleEvent_Notify(void* obj, void* args);

void TESObjectREFR_Events_SendLimbCrippleEvent(void* a, bool b, void** ahCrippledActor, bool d) {
    struct {
        void* ref;
        void* a;
        bool b;
        bool d;
    } args;

    void* first = *ahCrippledActor;
    args.ref = first;
    if (first) {
        _InterlockedIncrement((long*)((char*)first + 0x28));
    }
    args.ref = first;
    args.a = a;
    args.b = b;
    args.d = d;

    void* obj = QSource_TESLimbCrippleEvent(a, b, ahCrippledActor, d);
    BSTEventSource_TESLimbCrippleEvent_Notify(obj, &args);

    void* ref = args.ref;
    if (ref) {
        void* sub = (char*)ref + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }

    void* held = *ahCrippledActor;
    if (held) {
        void* sub = (char*)held + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendLimbCrippleEvent

// @f4 0x140438340  shared/tesforms/world/TESObjectREFR_Events.cpp:1791
struct Object;
struct Owner;
Owner* QSource_TESPickNewIdleEvent(Object* object);
void BSTEventSource_TESPickNewIdleEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickNewIdleEvent(Object* object)
{
    BSTEventSource_TESPickNewIdleEvent_RegisterSink(QSource_TESPickNewIdleEvent(object), object);
}

// @f4 0x140438370  shared/tesforms/world/TESObjectREFR_Events.cpp:1798
namespace ns_TESObjectREFR_Events_UnregisterForPickNewIdleEvent {
struct Object;
struct Owner;
Owner* QSource_TESPickNewIdleEvent(Object* object);
void BSTEventSource_TESPickNewIdleEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(Object* apSink)
{
    BSTEventSource_TESPickNewIdleEvent_UnregisterSink(QSource_TESPickNewIdleEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPickNewIdleEvent

// @f4 0x1404383a0  shared/tesforms/world/TESObjectREFR_Events.cpp:1805
namespace ns_TESObjectREFR_Events_SendPickNewIdleEvent {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    TESObjectREFR* m0;
};


struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct TESPickNewIdleEvent
{
    Object3* spSubject;
};

extern "C" void* QSource_TESPickNewIdleEvent(Object* object);
extern "C" void BSTEventSource_TESPickNewIdleEvent_Notify(void* source, const TESPickNewIdleEvent* event);

void TESObjectREFR_Events_SendPickNewIdleEvent(Object* aspActor)
{
    TESObjectREFR* actor = aspActor->m0;
    TESPickNewIdleEvent event;
    event.spSubject = (Object3*)actor;
    if (actor != 0)
    {
        _InterlockedIncrement((long*)&actor->m_uiRefCount);
    }
    event.spSubject = (Object3*)actor;
    void* source = QSource_TESPickNewIdleEvent(aspActor);
    BSTEventSource_TESPickNewIdleEvent_Notify(source, &event);
    Object3* value = event.spSubject;
    if (value != 0)
    {
        Object4* sub = (Object4*)((uint8_t*)value + 0x20);
        long oldValue = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((oldValue - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendPickNewIdleEvent

// @f4 0x140438400  shared/tesforms/world/TESObjectREFR_Events.cpp:1812
struct Object;
struct Owner;
Owner* QSource_TESOnPCDialogueTargetEvent(Object* object);
void BSTEventSource_TESOnPCDialogueTargetEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPCDialogueTarget(Object* object)
{
    BSTEventSource_TESOnPCDialogueTargetEvent_RegisterSink(QSource_TESOnPCDialogueTargetEvent(object), object);
}

// @f4 0x140438430  shared/tesforms/world/TESObjectREFR_Events.cpp:1819
namespace ns_TESObjectREFR_Events_UnregisterForOnPCDialogueTarget {
struct Object;
struct Owner;
Owner* QSource_TESOnPCDialogueTargetEvent(Object* object);
void BSTEventSource_TESOnPCDialogueTargetEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(Object* apSink)
{
    BSTEventSource_TESOnPCDialogueTargetEvent_UnregisterSink(QSource_TESOnPCDialogueTargetEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPCDialogueTarget

// @f4 0x1404384c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1834
struct Object;
struct Owner;
Owner* QSource_BGSRadiationDamageEvent(Object* object);
void BSTEventSource_BGSRadiationDamageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForRadiationDamage(Object* object)
{
    BSTEventSource_BGSRadiationDamageEvent_RegisterSink(QSource_BGSRadiationDamageEvent(object), object);
}

// @f4 0x1404384f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1841
namespace ns_TESObjectREFR_Events_UnregisterForRadiationDamage {
struct Object;
struct Owner;
Owner* QSource_BGSRadiationDamageEvent(Object* object);
void BSTEventSource_BGSRadiationDamageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForRadiationDamage(Object* apSink)
{
    BSTEventSource_BGSRadiationDamageEvent_UnregisterSink(QSource_BGSRadiationDamageEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForRadiationDamage

// @f4 0x140438520  shared/tesforms/world/TESObjectREFR_Events.cpp:1849
namespace ns_TESObjectREFR_Events_SendRadiationDamage {
struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct TESObjectREFR {
    unsigned char formState[0x20];
    NiRefObject reference;
};

struct ObjectPtr {
    TESObjectREFR* object;

    static TESObjectREFR* Retain(TESObjectREFR* object)
    {
        if (object)
            _InterlockedIncrement(&object->reference.references);
        return object;
    }

    explicit ObjectPtr(const ObjectPtr& source) : object(source.object)
    {
        object = Retain(object);
    }

    void Release()
    {
        TESObjectREFR* retained = object;
        if (retained) {
            NiRefObject* state = &retained->reference;
            long remaining = _InterlockedExchangeAdd(&state->references, -1) - 1;
            if (!(remaining & 0x3ff))
                state->DeleteThis();
        }
    }
};

struct UpdateRequest {
    ObjectPtr reference;
    bool enabled;

    UpdateRequest(const ObjectPtr& source, bool value) : reference(source), enabled(value) {}
};

struct UpdateQueue;

extern "C" {
    UpdateQueue* QSource_BGSRadiationDamageEvent(const ObjectPtr*);
    void BSTEventSource_BGSRadiationDamageEvent_Notify(UpdateQueue*, UpdateRequest*);
}

void TESObjectREFR_Events_SendRadiationDamage(const ObjectPtr* aspActor, bool abIngested)
{
    UpdateRequest request(*aspActor, abIngested);
    UpdateQueue* queue = QSource_BGSRadiationDamageEvent(aspActor);
    BSTEventSource_BGSRadiationDamageEvent_Notify(queue, &request);
    request.reference.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendRadiationDamage

// @f4 0x140438580  shared/tesforms/world/TESObjectREFR_Events.cpp:1856
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerHealTeammateEvent(Object* object);
void BSTEventSource_BGSOnPlayerHealTeammateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(Object* object)
{
    BSTEventSource_BGSOnPlayerHealTeammateEvent_RegisterSink(QSource_BGSOnPlayerHealTeammateEvent(object), object);
}

// @f4 0x1404385b0  shared/tesforms/world/TESObjectREFR_Events.cpp:1863
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerHealTeammateEvent(Object* object);
void BSTEventSource_BGSOnPlayerHealTeammateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(Object* apSink)
{
    BSTEventSource_BGSOnPlayerHealTeammateEvent_UnregisterSink(QSource_BGSOnPlayerHealTeammateEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate

// @f4 0x140438640  shared/tesforms/world/TESObjectREFR_Events.cpp:1877
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCompanionDismiss(Object* object);
void BSTEventSource_BGSOnPlayerCompanionDismiss_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(Object* object)
{
    BSTEventSource_BGSOnPlayerCompanionDismiss_RegisterSink(QSource_BGSOnPlayerCompanionDismiss(object), object);
}

// @f4 0x140438670  shared/tesforms/world/TESObjectREFR_Events.cpp:1884
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCompanionDismiss(Object* object);
void BSTEventSource_BGSOnPlayerCompanionDismiss_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(Object* apSink)
{
    BSTEventSource_BGSOnPlayerCompanionDismiss_UnregisterSink(QSource_BGSOnPlayerCompanionDismiss(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss

// @f4 0x140438700  shared/tesforms/world/TESObjectREFR_Events.cpp:1898
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFallLongDistances(Object* object);
void BSTEventSource_BGSOnPlayerFallLongDistances_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(Object* object)
{
    BSTEventSource_BGSOnPlayerFallLongDistances_RegisterSink(QSource_BGSOnPlayerFallLongDistances(object), object);
}

// @f4 0x140438730  shared/tesforms/world/TESObjectREFR_Events.cpp:1905
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFallLongDistances(Object* object);
void BSTEventSource_BGSOnPlayerFallLongDistances_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(Object* apSink)
{
    BSTEventSource_BGSOnPlayerFallLongDistances_UnregisterSink(QSource_BGSOnPlayerFallLongDistances(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance

// @f4 0x140438760  shared/tesforms/world/TESObjectREFR_Events.cpp:1911
uint64_t QSource_BGSOnPlayerFallLongDistances();
uint64_t BSTEventSource_BGSOnPlayerFallLongDistances_Notify(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendOnPlayerFallLongDistance(float afDamage)
{
    float outputValue1;
    outputValue1 = afDamage;
    const uint64_t callResult1 = QSource_BGSOnPlayerFallLongDistances();
    const uint64_t callResult2 = BSTEventSource_BGSOnPlayerFallLongDistances_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}

// @f4 0x140438790  shared/tesforms/world/TESObjectREFR_Events.cpp:1918
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModArmorWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(Object* apSink)
{
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_RegisterSink(QSource_BGSOnPlayerModArmorWeaponEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon

// @f4 0x1404387c0  shared/tesforms/world/TESObjectREFR_Events.cpp:1925
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModArmorWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_UnregisterSink(QSource_BGSOnPlayerModArmorWeaponEvent(object), object);
}

// @f4 0x1404387f0  shared/tesforms/world/TESObjectREFR_Events.cpp:1933
namespace ns_TESObjectREFR_Events_SendOnPlayerModArmorWeapon {
uint64_t QSource_BGSOnPlayerModArmorWeaponEvent();
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_Notify(uint64_t object, uint64_t* values);

void TESObjectREFR_Events_SendOnPlayerModArmorWeapon(uint64_t apObject, uint64_t apModObject)
{
    uint64_t values[2] = { apObject, apModObject };
    uint64_t object = QSource_BGSOnPlayerModArmorWeaponEvent();
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_Notify(object, values);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerModArmorWeapon

// @f4 0x140438820  shared/tesforms/world/TESObjectREFR_Events.cpp:1940
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCreateRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerCreateRobotEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerCreateRobotEvent_RegisterSink(QSource_BGSOnPlayerCreateRobotEvent(object), object);
}

// @f4 0x140438850  shared/tesforms/world/TESObjectREFR_Events.cpp:1947
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCreateRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerCreateRobotEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(Object* apSink)
{
    BSTEventSource_BGSOnPlayerCreateRobotEvent_UnregisterSink(QSource_BGSOnPlayerCreateRobotEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot

// @f4 0x1404388e0  shared/tesforms/world/TESObjectREFR_Events.cpp:1961
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerModRobotEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerModRobotEvent_RegisterSink(QSource_BGSOnPlayerModRobotEvent(object), object);
}

// @f4 0x140438910  shared/tesforms/world/TESObjectREFR_Events.cpp:1968
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerModRobotEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModRobot(Object* apSink)
{
    BSTEventSource_BGSOnPlayerModRobotEvent_UnregisterSink(QSource_BGSOnPlayerModRobotEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModRobot

// @f4 0x140438940  shared/tesforms/world/TESObjectREFR_Events.cpp:1976
namespace ns_TESObjectREFR_Events_SendOnPlayerModRobot {
// Queues a {reference, value} message with the manager from QSource_BGSOnPlayerModRobotEvent (BSTEventSource_BGSOnPlayerModRobotEvent_Notify), keeping a handle
// reference on the object for the message's lifetime. Real name unknown.




struct RefMessage
{
    RefMessage(const NiPointer<TESObjectREFR>& ref, uint64_t value) : ref(ref), value(value) {}

    NiPointer<TESObjectREFR> ref;   // 00
    uint64_t value;                 // 08
};

struct MessageManager;
MessageManager* QSource_BGSOnPlayerModRobotEvent() throw();
void BSTEventSource_BGSOnPlayerModRobotEvent_Notify(MessageManager* manager, const RefMessage& message) throw();

void TESObjectREFR_Events_SendOnPlayerModRobot(const NiPointer<TESObjectREFR>& aspRobot, uint64_t apModObject)
{
    RefMessage message(aspRobot, apModObject);
    BSTEventSource_BGSOnPlayerModRobotEvent_Notify(QSource_BGSOnPlayerModRobotEvent(), message);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerModRobot

// @f4 0x1404389b0  shared/tesforms/world/TESObjectREFR_Events.cpp:1983
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFireWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerFireWeaponEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerFireWeaponEvent_RegisterSink(QSource_BGSOnPlayerFireWeaponEvent(object), object);
}

// @f4 0x1404389e0  shared/tesforms/world/TESObjectREFR_Events.cpp:1990
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFireWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerFireWeaponEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(Object* apSink)
{
    BSTEventSource_BGSOnPlayerFireWeaponEvent_UnregisterSink(QSource_BGSOnPlayerFireWeaponEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon

// @f4 0x140438a10  shared/tesforms/world/TESObjectREFR_Events.cpp:1998
void* QSource_BGSOnPlayerFireWeaponEvent();
void BSTEventSource_BGSOnPlayerFireWeaponEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendOnPlayerFireWeapon(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_BGSOnPlayerFireWeaponEvent_Notify(QSource_BGSOnPlayerFireWeaponEvent(), &pValue);
}

// @f4 0x140438a40  shared/tesforms/world/TESObjectREFR_Events.cpp:2006
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerSwimming {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerSwimmingEvent(Object* object);
void BSTEventSource_BGSOnPlayerSwimmingEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerSwimming(Object* apSink)
{
    BSTEventSource_BGSOnPlayerSwimmingEvent_RegisterSink(QSource_BGSOnPlayerSwimmingEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerSwimming

// @f4 0x140438a70  shared/tesforms/world/TESObjectREFR_Events.cpp:2013
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerSwimmingEvent(Object* object);
void BSTEventSource_BGSOnPlayerSwimmingEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerSwimming(Object* object)
{
    BSTEventSource_BGSOnPlayerSwimmingEvent_UnregisterSink(QSource_BGSOnPlayerSwimmingEvent(object), object);
}

// @f4 0x140438aa0  shared/tesforms/world/TESObjectREFR_Events.cpp:2019
namespace ns_TESObjectREFR_Events_SendOnPlayerSwimming {
struct Manager;

Manager* QSource_BGSOnPlayerSwimmingEvent();
void BSTEventSource_BGSOnPlayerSwimmingEvent_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendOnPlayerSwimming()
{
    Scratch scratch;
    BSTEventSource_BGSOnPlayerSwimmingEvent_Notify(QSource_BGSOnPlayerSwimmingEvent(), &scratch);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerSwimming

// @f4 0x140438ad0  shared/tesforms/world/TESObjectREFR_Events.cpp:2026
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerEnterVertibirdEvent(Object* object);
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(Object* object)
{
    BSTEventSource_BGSOnPlayerEnterVertibirdEvent_RegisterSink(QSource_BGSOnPlayerEnterVertibirdEvent(object), object);
}

// @f4 0x140438b00  shared/tesforms/world/TESObjectREFR_Events.cpp:2033
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerEnterVertibirdEvent(Object* object);
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(Object* apSink)
{
    BSTEventSource_BGSOnPlayerEnterVertibirdEvent_UnregisterSink(QSource_BGSOnPlayerEnterVertibirdEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird

// @f4 0x140438b90  shared/tesforms/world/TESObjectREFR_Events.cpp:2047
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerUseWorkBenchEvent(Object* object);
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(Object* object)
{
    BSTEventSource_BGSOnPlayerUseWorkBenchEvent_RegisterSink(QSource_BGSOnPlayerUseWorkBenchEvent(object), object);
}

// @f4 0x140438bc0  shared/tesforms/world/TESObjectREFR_Events.cpp:2054
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerUseWorkBenchEvent(Object* object);
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(Object* apSink)
{
    BSTEventSource_BGSOnPlayerUseWorkBenchEvent_UnregisterSink(QSource_BGSOnPlayerUseWorkBenchEvent(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench

// @f4 0x140438c50  shared/tesforms/world/TESObjectREFR_Events.cpp:2068
struct Object;
struct Owner;
Owner* QSource_BGSOnSpeechChallengeAvailable(Object* object);
void BSTEventSource_BGSOnSpeechChallengeAvailable_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(Object* object)
{
    BSTEventSource_BGSOnSpeechChallengeAvailable_RegisterSink(QSource_BGSOnSpeechChallengeAvailable(object), object);
}

// @f4 0x140438c80  shared/tesforms/world/TESObjectREFR_Events.cpp:2075
namespace ns_TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable {
struct Object;
struct Owner;
Owner* QSource_BGSOnSpeechChallengeAvailable(Object* object);
void BSTEventSource_BGSOnSpeechChallengeAvailable_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(Object* apSink)
{
    BSTEventSource_BGSOnSpeechChallengeAvailable_UnregisterSink(QSource_BGSOnSpeechChallengeAvailable(apSink), apSink);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable

// @f4 0x140438d20  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_d2827e7c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140438da0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_Events_lambda_3a83eca2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_3a83eca2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3a83eca2_operator_call

// @f4 0x140438e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Events_lambda_af581309_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Events_lambda_af581309_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_af581309_operator_call

// @f4 0x140438e80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_Events_lambda_af581309_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140438f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Events_lambda_07fd786c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectREFR_Events_lambda_07fd786c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_07fd786c_operator_call

// @f4 0x140438f20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectREFR_Events_lambda_07fd786c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140439f10  bscore/bstarrayalg.h:197
namespace ns_Find_BGSEventProcessedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSEventProcessedEvent>*, BSTEventSink<BGSEventProcessedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSEventProcessedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSEventProcessedEvent* a, const BSTEventSinkBGSEventProcessedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSEventProcessedEvent_ArrayEqualFunctor(BSTEventSinkBGSEventProcessedEventPtrArray& arArray, BSTEventSinkBGSEventProcessedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSEventProcessedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSEventProcessedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSEventProcessedEvent_ArrayEqualFunctor

// @f4 0x140439f60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSEventProcessedEvent {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSEventProcessedEvent(BSTEventSinkBGSEventProcessedEventPtrArray& arArray, BSTEventSinkBGSEventProcessedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSEventProcessedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSEventProcessedEvent

// @f4 0x140439fb0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSLocationLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSLocationLoadedEvent>*, BSTEventSink<BGSLocationLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSLocationLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSLocationLoadedEvent* a, const BSTEventSinkBGSLocationLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSLocationLoadedEvent_ArrayEqualFunctor(BSTEventSinkBGSLocationLoadedEventPtrArray& arArray, BSTEventSinkBGSLocationLoadedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSLocationLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSLocationLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationLoadedEvent_ArrayEqualFunctor

// @f4 0x14043a000  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSLocationLoadedEvent {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSLocationLoadedEvent(BSTEventSinkBGSLocationLoadedEventPtrArray& arArray, BSTEventSinkBGSLocationLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSLocationLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSLocationLoadedEvent

// @f4 0x14043a050  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTEventSink<BGSOnPlayerCompanionDismiss>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCompanionDismiss* a, const BSTEventSinkBGSOnPlayerCompanionDismiss* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& arArray, BSTEventSinkBGSOnPlayerCompanionDismiss*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor

// @f4 0x14043a0a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerCompanionDismiss(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& arArray, BSTEventSinkBGSOnPlayerCompanionDismiss*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerCompanionDismiss

// @f4 0x14043a0f0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTEventSink<BGSOnPlayerCreateRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCreateRobotEvent* a, const BSTEventSinkBGSOnPlayerCreateRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerCreateRobotEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor

// @f4 0x14043a140  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerCreateRobotEvent(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerCreateRobotEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerCreateRobotEvent

// @f4 0x14043a190  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* a, const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& arArray, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor

// @f4 0x14043a1e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& arArray, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent

// @f4 0x14043a230  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTEventSink<BGSOnPlayerFallLongDistances>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFallLongDistances* a, const BSTEventSinkBGSOnPlayerFallLongDistances* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& arArray, BSTEventSinkBGSOnPlayerFallLongDistances*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor

// @f4 0x14043a280  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerFallLongDistances(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& arArray, BSTEventSinkBGSOnPlayerFallLongDistances*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerFallLongDistances

// @f4 0x14043a2d0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTEventSink<BGSOnPlayerFireWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFireWeaponEvent* a, const BSTEventSinkBGSOnPlayerFireWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerFireWeaponEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor

// @f4 0x14043a320  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerFireWeaponEvent(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerFireWeaponEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerFireWeaponEvent

// @f4 0x14043a370  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTEventSink<BGSOnPlayerHealTeammateEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerHealTeammateEvent* a, const BSTEventSinkBGSOnPlayerHealTeammateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& arArray, BSTEventSinkBGSOnPlayerHealTeammateEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor

// @f4 0x14043a3c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerHealTeammateEvent(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& arArray, BSTEventSinkBGSOnPlayerHealTeammateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerHealTeammateEvent

// @f4 0x14043a410  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* a, const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor

// @f4 0x14043a460  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent

// @f4 0x14043a4b0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTEventSink<BGSOnPlayerModRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModRobotEvent* a, const BSTEventSinkBGSOnPlayerModRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModRobotEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor

// @f4 0x14043a500  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerModRobotEvent {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerModRobotEvent(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModRobotEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerModRobotEvent

// @f4 0x14043a550  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTEventSink<BGSOnPlayerSwimmingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerSwimmingEvent* a, const BSTEventSinkBGSOnPlayerSwimmingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& arArray, BSTEventSinkBGSOnPlayerSwimmingEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor

// @f4 0x14043a5a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerSwimmingEvent {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerSwimmingEvent(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& arArray, BSTEventSinkBGSOnPlayerSwimmingEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerSwimmingEvent

// @f4 0x14043a5f0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* a, const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& arArray, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor

// @f4 0x14043a640  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& arArray, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent

// @f4 0x14043a690  bscore/bstarrayalg.h:197
namespace ns_Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTEventSink<BGSOnSpeechChallengeAvailable>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnSpeechChallengeAvailable* a, const BSTEventSinkBGSOnSpeechChallengeAvailable* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& arArray, BSTEventSinkBGSOnSpeechChallengeAvailable*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor

// @f4 0x14043a6e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnSpeechChallengeAvailable(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& arArray, BSTEventSinkBGSOnSpeechChallengeAvailable*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnSpeechChallengeAvailable

// @f4 0x14043a730  bscore/bstarrayalg.h:197
namespace ns_Find_BGSRadiationDamageEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSRadiationDamageEvent>*, BSTEventSink<BGSRadiationDamageEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSRadiationDamageEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSRadiationDamageEvent* a, const BSTEventSinkBGSRadiationDamageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSRadiationDamageEvent_ArrayEqualFunctor(BSTEventSinkBGSRadiationDamageEventPtrArray& arArray, BSTEventSinkBGSRadiationDamageEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSRadiationDamageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSRadiationDamageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRadiationDamageEvent_ArrayEqualFunctor

// @f4 0x14043a780  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSRadiationDamageEvent {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSRadiationDamageEvent(BSTEventSinkBGSRadiationDamageEventPtrArray& arArray, BSTEventSinkBGSRadiationDamageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSRadiationDamageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSRadiationDamageEvent

// @f4 0x14043a7d0  bscore/bstarrayalg.h:197
namespace ns_Find_HolotapeChatterEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeChatterEvent>*, BSTEventSink<HolotapeChatterEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeChatterEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeChatterEvent* a, const BSTEventSinkHolotapeChatterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_HolotapeChatterEvent_ArrayEqualFunctor(BSTEventSinkHolotapeChatterEventPtrArray& arArray, BSTEventSinkHolotapeChatterEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkHolotapeChatterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHolotapeChatterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HolotapeChatterEvent_ArrayEqualFunctor

// @f4 0x14043a820  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HolotapeChatterEvent {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_HolotapeChatterEvent(BSTEventSinkHolotapeChatterEventPtrArray& arArray, BSTEventSinkHolotapeChatterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeChatterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HolotapeChatterEvent

// @f4 0x14043a870  bscore/bstarrayalg.h:197
namespace ns_Find_HolotapePlayEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapePlayEvent>*, BSTEventSink<HolotapePlayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapePlayEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapePlayEvent* a, const BSTEventSinkHolotapePlayEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_HolotapePlayEvent_ArrayEqualFunctor(BSTEventSinkHolotapePlayEventPtrArray& arArray, BSTEventSinkHolotapePlayEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkHolotapePlayEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHolotapePlayEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HolotapePlayEvent_ArrayEqualFunctor

// @f4 0x14043a8c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HolotapePlayEvent {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_HolotapePlayEvent(BSTEventSinkHolotapePlayEventPtrArray& arArray, BSTEventSinkHolotapePlayEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapePlayEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HolotapePlayEvent

// @f4 0x14043a910  bscore/bstarrayalg.h:197
namespace ns_Find_TESActivateEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActivateEvent>*, BSTEventSink<TESActivateEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActivateEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActivateEvent* a, const BSTEventSinkTESActivateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActivateEvent_ArrayEqualFunctor(BSTEventSinkTESActivateEventPtrArray& arArray, BSTEventSinkTESActivateEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESActivateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActivateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActivateEvent_ArrayEqualFunctor

// @f4 0x14043a960  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESActivateEvent {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActivateEvent(BSTEventSinkTESActivateEventPtrArray& arArray, BSTEventSinkTESActivateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActivateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActivateEvent

// @f4 0x14043a9b0  bscore/bstarrayalg.h:197
namespace ns_Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTEventSink<TESActiveEffectApplyRemoveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActiveEffectApplyRemoveEvent* a, const BSTEventSinkTESActiveEffectApplyRemoveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& arArray, BSTEventSinkTESActiveEffectApplyRemoveEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor

// @f4 0x14043aa00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActiveEffectApplyRemoveEvent(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& arArray, BSTEventSinkTESActiveEffectApplyRemoveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActiveEffectApplyRemoveEvent

// @f4 0x14043aa50  bscore/bstarrayalg.h:197
namespace ns_Find_TESActorLocationChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActorLocationChangeEvent>*, BSTEventSink<TESActorLocationChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActorLocationChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActorLocationChangeEvent* a, const BSTEventSinkTESActorLocationChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActorLocationChangeEvent_ArrayEqualFunctor(BSTEventSinkTESActorLocationChangeEventPtrArray& arArray, BSTEventSinkTESActorLocationChangeEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESActorLocationChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActorLocationChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActorLocationChangeEvent_ArrayEqualFunctor

// @f4 0x14043aaa0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActorLocationChangeEvent(BSTEventSinkTESActorLocationChangeEventPtrArray& arArray, BSTEventSinkTESActorLocationChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActorLocationChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActorLocationChangeEvent

// @f4 0x14043aaf0  bscore/bstarrayalg.h:197
namespace ns_Find_TESBookReadEvent_ArrayEqualFunctor {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESBookReadEvent>*, BSTEventSink<TESBookReadEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESBookReadEventEqualFunctor {
    bool operator()(const BSTEventSinkTESBookReadEvent* a, const BSTEventSinkTESBookReadEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESBookReadEvent_ArrayEqualFunctor(BSTEventSinkTESBookReadEventPtrArray& arArray, BSTEventSinkTESBookReadEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESBookReadEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESBookReadEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESBookReadEvent_ArrayEqualFunctor

// @f4 0x14043ab40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESBookReadEvent {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESBookReadEvent(BSTEventSinkTESBookReadEventPtrArray& arArray, BSTEventSinkTESBookReadEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESBookReadEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESBookReadEvent

// @f4 0x14043ab90  bscore/bstarrayalg.h:197
namespace ns_Find_TESCellAttachDetachEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellAttachDetachEvent>*, BSTEventSink<TESCellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellAttachDetachEvent* a, const BSTEventSinkTESCellAttachDetachEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellAttachDetachEvent_ArrayEqualFunctor(BSTEventSinkTESCellAttachDetachEventPtrArray& arArray, BSTEventSinkTESCellAttachDetachEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCellAttachDetachEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellAttachDetachEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellAttachDetachEvent_ArrayEqualFunctor

// @f4 0x14043abe0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCellAttachDetachEvent {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellAttachDetachEvent(BSTEventSinkTESCellAttachDetachEventPtrArray& arArray, BSTEventSinkTESCellAttachDetachEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellAttachDetachEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellAttachDetachEvent

// @f4 0x14043ac30  bscore/bstarrayalg.h:197
namespace ns_Find_TESCellFullyLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellFullyLoadedEvent>*, BSTEventSink<TESCellFullyLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellFullyLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellFullyLoadedEvent* a, const BSTEventSinkTESCellFullyLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellFullyLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESCellFullyLoadedEventPtrArray& arArray, BSTEventSinkTESCellFullyLoadedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCellFullyLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellFullyLoadedEvent_ArrayEqualFunctor

// @f4 0x14043ac80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCellFullyLoadedEvent {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellFullyLoadedEvent(BSTEventSinkTESCellFullyLoadedEventPtrArray& arArray, BSTEventSinkTESCellFullyLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellFullyLoadedEvent

// @f4 0x14043acd0  bscore/bstarrayalg.h:197
namespace ns_Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTEventSink<TESCellReadyToApplyDecalsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellReadyToApplyDecalsEvent* a, const BSTEventSinkTESCellReadyToApplyDecalsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& arArray, BSTEventSinkTESCellReadyToApplyDecalsEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor

// @f4 0x14043ad20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellReadyToApplyDecalsEvent(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& arArray, BSTEventSinkTESCellReadyToApplyDecalsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellReadyToApplyDecalsEvent

// @f4 0x14043ad70  bscore/bstarrayalg.h:197
namespace ns_Find_TESCombatEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCombatEvent>*, BSTEventSink<TESCombatEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCombatEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCombatEvent* a, const BSTEventSinkTESCombatEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCombatEvent_ArrayEqualFunctor(BSTEventSinkTESCombatEventPtrArray& arArray, BSTEventSinkTESCombatEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCombatEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCombatEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCombatEvent_ArrayEqualFunctor

// @f4 0x14043adc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCombatEvent {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCombatEvent(BSTEventSinkTESCombatEventPtrArray& arArray, BSTEventSinkTESCombatEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCombatEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCombatEvent

// @f4 0x14043ae10  bscore/bstarrayalg.h:197
namespace ns_Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTEventSink<TESCommandModeCompleteCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeCompleteCommandEvent* a, const BSTEventSinkTESCommandModeCompleteCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeCompleteCommandEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor

// @f4 0x14043ae60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeCompleteCommandEvent(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeCompleteCommandEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeCompleteCommandEvent

// @f4 0x14043aeb0  bscore/bstarrayalg.h:197
namespace ns_Find_TESCommandModeEnterEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeEnterEvent>*, BSTEventSink<TESCommandModeEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeEnterEvent* a, const BSTEventSinkTESCommandModeEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeEnterEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeEnterEventPtrArray& arArray, BSTEventSinkTESCommandModeEnterEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCommandModeEnterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeEnterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeEnterEvent_ArrayEqualFunctor

// @f4 0x14043af00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCommandModeEnterEvent {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeEnterEvent(BSTEventSinkTESCommandModeEnterEventPtrArray& arArray, BSTEventSinkTESCommandModeEnterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeEnterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeEnterEvent

// @f4 0x14043af50  bscore/bstarrayalg.h:197
namespace ns_Find_TESCommandModeExitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeExitEvent>*, BSTEventSink<TESCommandModeExitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeExitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeExitEvent* a, const BSTEventSinkTESCommandModeExitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeExitEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeExitEventPtrArray& arArray, BSTEventSinkTESCommandModeExitEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCommandModeExitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeExitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeExitEvent_ArrayEqualFunctor

// @f4 0x14043afa0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCommandModeExitEvent {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeExitEvent(BSTEventSinkTESCommandModeExitEventPtrArray& arArray, BSTEventSinkTESCommandModeExitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeExitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeExitEvent

// @f4 0x14043aff0  bscore/bstarrayalg.h:197
namespace ns_Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTEventSink<TESCommandModeGiveCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeGiveCommandEvent* a, const BSTEventSinkTESCommandModeGiveCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeGiveCommandEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor

// @f4 0x14043b040  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeGiveCommandEvent(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeGiveCommandEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeGiveCommandEvent

// @f4 0x14043b090  bscore/bstarrayalg.h:197
namespace ns_Find_TESConsciousnessEvent_ArrayEqualFunctor {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESConsciousnessEvent>*, BSTEventSink<TESConsciousnessEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESConsciousnessEventEqualFunctor {
    bool operator()(const BSTEventSinkTESConsciousnessEvent* a, const BSTEventSinkTESConsciousnessEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESConsciousnessEvent_ArrayEqualFunctor(BSTEventSinkTESConsciousnessEventPtrArray& arArray, BSTEventSinkTESConsciousnessEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESConsciousnessEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESConsciousnessEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESConsciousnessEvent_ArrayEqualFunctor

// @f4 0x14043b0e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESConsciousnessEvent {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESConsciousnessEvent(BSTEventSinkTESConsciousnessEventPtrArray& arArray, BSTEventSinkTESConsciousnessEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESConsciousnessEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESConsciousnessEvent

// @f4 0x14043b130  bscore/bstarrayalg.h:197
namespace ns_Find_TESContainerChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESContainerChangedEvent>*, BSTEventSink<TESContainerChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESContainerChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESContainerChangedEvent* a, const BSTEventSinkTESContainerChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESContainerChangedEvent_ArrayEqualFunctor(BSTEventSinkTESContainerChangedEventPtrArray& arArray, BSTEventSinkTESContainerChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESContainerChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESContainerChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESContainerChangedEvent_ArrayEqualFunctor

// @f4 0x14043b180  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESContainerChangedEvent {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESContainerChangedEvent(BSTEventSinkTESContainerChangedEventPtrArray& arArray, BSTEventSinkTESContainerChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESContainerChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESContainerChangedEvent

// @f4 0x14043b1d0  bscore/bstarrayalg.h:197
namespace ns_Find_TESDeathEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeathEvent>*, BSTEventSink<TESDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeathEvent* a, const BSTEventSinkTESDeathEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDeathEvent_ArrayEqualFunctor(BSTEventSinkTESDeathEventPtrArray& arArray, BSTEventSinkTESDeathEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESDeathEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDeathEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDeathEvent_ArrayEqualFunctor

// @f4 0x14043b220  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESDeathEvent {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDeathEvent(BSTEventSinkTESDeathEventPtrArray& arArray, BSTEventSinkTESDeathEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeathEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDeathEvent

// @f4 0x14043b270  bscore/bstarrayalg.h:197
namespace ns_Find_TESDeferredKillEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeferredKillEvent>*, BSTEventSink<TESDeferredKillEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeferredKillEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeferredKillEvent* a, const BSTEventSinkTESDeferredKillEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDeferredKillEvent_ArrayEqualFunctor(BSTEventSinkTESDeferredKillEventPtrArray& arArray, BSTEventSinkTESDeferredKillEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESDeferredKillEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDeferredKillEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDeferredKillEvent_ArrayEqualFunctor

// @f4 0x14043b2c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESDeferredKillEvent {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDeferredKillEvent(BSTEventSinkTESDeferredKillEventPtrArray& arArray, BSTEventSinkTESDeferredKillEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeferredKillEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDeferredKillEvent

// @f4 0x14043b310  bscore/bstarrayalg.h:197
namespace ns_Find_TESDestructionStageChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDestructionStageChangedEvent>*, BSTEventSink<TESDestructionStageChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDestructionStageChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDestructionStageChangedEvent* a, const BSTEventSinkTESDestructionStageChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDestructionStageChangedEvent_ArrayEqualFunctor(BSTEventSinkTESDestructionStageChangedEventPtrArray& arArray, BSTEventSinkTESDestructionStageChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESDestructionStageChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDestructionStageChangedEvent_ArrayEqualFunctor

// @f4 0x14043b360  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDestructionStageChangedEvent(BSTEventSinkTESDestructionStageChangedEventPtrArray& arArray, BSTEventSinkTESDestructionStageChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDestructionStageChangedEvent

// @f4 0x14043b3b0  bscore/bstarrayalg.h:197
namespace ns_Find_TESEnterBleedoutEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterBleedoutEvent>*, BSTEventSink<TESEnterBleedoutEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterBleedoutEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterBleedoutEvent* a, const BSTEventSinkTESEnterBleedoutEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEnterBleedoutEvent_ArrayEqualFunctor(BSTEventSinkTESEnterBleedoutEventPtrArray& arArray, BSTEventSinkTESEnterBleedoutEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESEnterBleedoutEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEnterBleedoutEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEnterBleedoutEvent_ArrayEqualFunctor

// @f4 0x14043b400  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESEnterBleedoutEvent {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEnterBleedoutEvent(BSTEventSinkTESEnterBleedoutEventPtrArray& arArray, BSTEventSinkTESEnterBleedoutEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterBleedoutEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEnterBleedoutEvent

// @f4 0x14043b450  bscore/bstarrayalg.h:197
namespace ns_Find_TESEnterSneakingEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterSneakingEvent>*, BSTEventSink<TESEnterSneakingEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterSneakingEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterSneakingEvent* a, const BSTEventSinkTESEnterSneakingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEnterSneakingEvent_ArrayEqualFunctor(BSTEventSinkTESEnterSneakingEventPtrArray& arArray, BSTEventSinkTESEnterSneakingEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESEnterSneakingEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEnterSneakingEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEnterSneakingEvent_ArrayEqualFunctor

// @f4 0x14043b4a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESEnterSneakingEvent {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEnterSneakingEvent(BSTEventSinkTESEnterSneakingEventPtrArray& arArray, BSTEventSinkTESEnterSneakingEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterSneakingEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEnterSneakingEvent

// @f4 0x14043b4f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESEquipEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEquipEvent>*, BSTEventSink<TESEquipEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEquipEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEquipEvent* a, const BSTEventSinkTESEquipEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEquipEvent_ArrayEqualFunctor(BSTEventSinkTESEquipEventPtrArray& arArray, BSTEventSinkTESEquipEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESEquipEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEquipEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEquipEvent_ArrayEqualFunctor

// @f4 0x14043b540  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESEquipEvent {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEquipEvent(BSTEventSinkTESEquipEventPtrArray& arArray, BSTEventSinkTESEquipEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEquipEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEquipEvent

// @f4 0x14043b590  bscore/bstarrayalg.h:197
namespace ns_Find_TESEscortWaitStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStartEvent>*, BSTEventSink<TESEscortWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStartEvent* a, const BSTEventSinkTESEscortWaitStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEscortWaitStartEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStartEventPtrArray& arArray, BSTEventSinkTESEscortWaitStartEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESEscortWaitStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEscortWaitStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEscortWaitStartEvent_ArrayEqualFunctor

// @f4 0x14043b5e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESEscortWaitStartEvent {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEscortWaitStartEvent(BSTEventSinkTESEscortWaitStartEventPtrArray& arArray, BSTEventSinkTESEscortWaitStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEscortWaitStartEvent

// @f4 0x14043b630  bscore/bstarrayalg.h:197
namespace ns_Find_TESEscortWaitStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStopEvent>*, BSTEventSink<TESEscortWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStopEvent* a, const BSTEventSinkTESEscortWaitStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEscortWaitStopEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStopEventPtrArray& arArray, BSTEventSinkTESEscortWaitStopEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESEscortWaitStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEscortWaitStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEscortWaitStopEvent_ArrayEqualFunctor

// @f4 0x14043b680  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESEscortWaitStopEvent {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEscortWaitStopEvent(BSTEventSinkTESEscortWaitStopEventPtrArray& arArray, BSTEventSinkTESEscortWaitStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEscortWaitStopEvent

// @f4 0x14043b6d0  bscore/bstarrayalg.h:197
namespace ns_Find_TESExitFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESExitFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESExitFurnitureEventPtrArray& arArray, BSTEventSinkTESExitFurnitureEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESExitFurnitureEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESExitFurnitureEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESExitFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043b720  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESExitFurnitureEvent {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESExitFurnitureEvent(BSTEventSinkTESExitFurnitureEventPtrArray& arArray, BSTEventSinkTESExitFurnitureEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESExitFurnitureEvent

// @f4 0x14043b770  bscore/bstarrayalg.h:197
namespace ns_Find_TESFormDeleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFormDeleteEvent_ArrayEqualFunctor(BSTEventSinkTESFormDeleteEventPtrArray& arArray, BSTEventSinkTESFormDeleteEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESFormDeleteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFormDeleteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFormDeleteEvent_ArrayEqualFunctor

// @f4 0x14043b7c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESFormDeleteEvent {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFormDeleteEvent(BSTEventSinkTESFormDeleteEventPtrArray& arArray, BSTEventSinkTESFormDeleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFormDeleteEvent

// @f4 0x14043b810  bscore/bstarrayalg.h:197
namespace ns_Find_TESFormIDRemapEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFormIDRemapEvent_ArrayEqualFunctor(BSTEventSinkTESFormIDRemapEventPtrArray& arArray, BSTEventSinkTESFormIDRemapEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESFormIDRemapEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFormIDRemapEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFormIDRemapEvent_ArrayEqualFunctor

// @f4 0x14043b860  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESFormIDRemapEvent {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFormIDRemapEvent(BSTEventSinkTESFormIDRemapEventPtrArray& arArray, BSTEventSinkTESFormIDRemapEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFormIDRemapEvent

// @f4 0x14043b8b0  bscore/bstarrayalg.h:197
namespace ns_Find_TESFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESFurnitureEventPtrArray& arArray, BSTEventSinkTESFurnitureEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESFurnitureEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFurnitureEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043b900  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESFurnitureEvent {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFurnitureEvent(BSTEventSinkTESFurnitureEventPtrArray& arArray, BSTEventSinkTESFurnitureEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFurnitureEvent

// @f4 0x14043b950  bscore/bstarrayalg.h:197
namespace ns_Find_TESGrabReleaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESGrabReleaseEvent_ArrayEqualFunctor(BSTEventSinkTESGrabReleaseEventPtrArray& arArray, BSTEventSinkTESGrabReleaseEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESGrabReleaseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESGrabReleaseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESGrabReleaseEvent_ArrayEqualFunctor

// @f4 0x14043b9a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESGrabReleaseEvent {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESGrabReleaseEvent(BSTEventSinkTESGrabReleaseEventPtrArray& arArray, BSTEventSinkTESGrabReleaseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESGrabReleaseEvent

// @f4 0x14043b9f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESInitScriptEvent_ArrayEqualFunctor {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESInitScriptEvent_ArrayEqualFunctor(BSTEventSinkTESInitScriptEventPtrArray& arArray, BSTEventSinkTESInitScriptEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESInitScriptEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESInitScriptEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESInitScriptEvent_ArrayEqualFunctor

// @f4 0x14043ba40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESInitScriptEvent {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESInitScriptEvent(BSTEventSinkTESInitScriptEventPtrArray& arArray, BSTEventSinkTESInitScriptEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESInitScriptEvent

// @f4 0x14043ba90  bscore/bstarrayalg.h:197
namespace ns_Find_TESLimbCrippleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLimbCrippleEvent_ArrayEqualFunctor(BSTEventSinkTESLimbCrippleEventPtrArray& arArray, BSTEventSinkTESLimbCrippleEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESLimbCrippleEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLimbCrippleEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLimbCrippleEvent_ArrayEqualFunctor

// @f4 0x14043bae0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESLimbCrippleEvent {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLimbCrippleEvent(BSTEventSinkTESLimbCrippleEventPtrArray& arArray, BSTEventSinkTESLimbCrippleEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLimbCrippleEvent

// @f4 0x14043bb30  bscore/bstarrayalg.h:197
namespace ns_Find_TESLoadGameEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLoadGameEvent_ArrayEqualFunctor(BSTEventSinkTESLoadGameEventPtrArray& arArray, BSTEventSinkTESLoadGameEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESLoadGameEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLoadGameEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLoadGameEvent_ArrayEqualFunctor

// @f4 0x14043bb80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESLoadGameEvent {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLoadGameEvent(BSTEventSinkTESLoadGameEventPtrArray& arArray, BSTEventSinkTESLoadGameEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLoadGameEvent

// @f4 0x14043bbd0  bscore/bstarrayalg.h:197
namespace ns_Find_TESLocationClearedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLocationClearedEvent_ArrayEqualFunctor(BSTEventSinkTESLocationClearedEventPtrArray& arArray, BSTEventSinkTESLocationClearedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESLocationClearedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLocationClearedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLocationClearedEvent_ArrayEqualFunctor

// @f4 0x14043bc20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESLocationClearedEvent {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLocationClearedEvent(BSTEventSinkTESLocationClearedEventPtrArray& arArray, BSTEventSinkTESLocationClearedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLocationClearedEvent

// @f4 0x14043bc70  bscore/bstarrayalg.h:197
namespace ns_Find_TESLockChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLockChangedEvent_ArrayEqualFunctor(BSTEventSinkTESLockChangedEventPtrArray& arArray, BSTEventSinkTESLockChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESLockChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLockChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLockChangedEvent_ArrayEqualFunctor

// @f4 0x14043bcc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESLockChangedEvent {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLockChangedEvent(BSTEventSinkTESLockChangedEventPtrArray& arArray, BSTEventSinkTESLockChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLockChangedEvent

// @f4 0x14043bd10  bscore/bstarrayalg.h:197
namespace ns_Find_TESMagicEffectApplyEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESMagicEffectApplyEvent_ArrayEqualFunctor(BSTEventSinkTESMagicEffectApplyEventPtrArray& arArray, BSTEventSinkTESMagicEffectApplyEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESMagicEffectApplyEvent_ArrayEqualFunctor

// @f4 0x14043bd60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESMagicEffectApplyEvent {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESMagicEffectApplyEvent(BSTEventSinkTESMagicEffectApplyEventPtrArray& arArray, BSTEventSinkTESMagicEffectApplyEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESMagicEffectApplyEvent

// @f4 0x14043bdb0  bscore/bstarrayalg.h:197
namespace ns_Find_TESMagicWardHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESMagicWardHitEvent_ArrayEqualFunctor(BSTEventSinkTESMagicWardHitEventPtrArray& arArray, BSTEventSinkTESMagicWardHitEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESMagicWardHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESMagicWardHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESMagicWardHitEvent_ArrayEqualFunctor

// @f4 0x14043be00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESMagicWardHitEvent {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESMagicWardHitEvent(BSTEventSinkTESMagicWardHitEventPtrArray& arArray, BSTEventSinkTESMagicWardHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESMagicWardHitEvent

// @f4 0x14043be50  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESObjectLoadedEventPtrArray& arArray, BSTEventSinkTESObjectLoadedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESObjectLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESObjectLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectLoadedEvent_ArrayEqualFunctor

// @f4 0x14043bea0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESObjectLoadedEvent {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESObjectLoadedEvent(BSTEventSinkTESObjectLoadedEventPtrArray& arArray, BSTEventSinkTESObjectLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESObjectLoadedEvent

// @f4 0x14043bef0  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor(BSTEventSinkTESObjectREFRTranslationEventPtrArray& arArray, BSTEventSinkTESObjectREFRTranslationEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor

// @f4 0x14043bf40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESObjectREFRTranslationEvent(BSTEventSinkTESObjectREFRTranslationEventPtrArray& arArray, BSTEventSinkTESObjectREFRTranslationEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESObjectREFRTranslationEvent

// @f4 0x14043bf90  bscore/bstarrayalg.h:197
namespace ns_Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& arArray, BSTEventSinkTESOnPCDialogueTargetEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor

// @f4 0x14043bfe0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESOnPCDialogueTargetEvent(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& arArray, BSTEventSinkTESOnPCDialogueTargetEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESOnPCDialogueTargetEvent

// @f4 0x14043c030  bscore/bstarrayalg.h:197
namespace ns_Find_TESOpenCloseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESOpenCloseEvent_ArrayEqualFunctor(BSTEventSinkTESOpenCloseEventPtrArray& arArray, BSTEventSinkTESOpenCloseEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESOpenCloseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESOpenCloseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESOpenCloseEvent_ArrayEqualFunctor

// @f4 0x14043c080  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESOpenCloseEvent {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESOpenCloseEvent(BSTEventSinkTESOpenCloseEventPtrArray& arArray, BSTEventSinkTESOpenCloseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESOpenCloseEvent

// @f4 0x14043c0d0  bscore/bstarrayalg.h:197
namespace ns_Find_TESPackageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPackageEvent_ArrayEqualFunctor(BSTEventSinkTESPackageEventPtrArray& arArray, BSTEventSinkTESPackageEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESPackageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPackageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPackageEvent_ArrayEqualFunctor

// @f4 0x14043c120  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESPackageEvent {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPackageEvent(BSTEventSinkTESPackageEventPtrArray& arArray, BSTEventSinkTESPackageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPackageEvent

// @f4 0x14043c170  bscore/bstarrayalg.h:197
namespace ns_Find_TESPerkEntryRunEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPerkEntryRunEvent_ArrayEqualFunctor(BSTEventSinkTESPerkEntryRunEventPtrArray& arArray, BSTEventSinkTESPerkEntryRunEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESPerkEntryRunEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPerkEntryRunEvent_ArrayEqualFunctor

// @f4 0x14043c1c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESPerkEntryRunEvent {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPerkEntryRunEvent(BSTEventSinkTESPerkEntryRunEventPtrArray& arArray, BSTEventSinkTESPerkEntryRunEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPerkEntryRunEvent

// @f4 0x14043c210  bscore/bstarrayalg.h:197
namespace ns_Find_TESPickNewIdleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPickNewIdleEvent_ArrayEqualFunctor(BSTEventSinkTESPickNewIdleEventPtrArray& arArray, BSTEventSinkTESPickNewIdleEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESPickNewIdleEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPickNewIdleEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPickNewIdleEvent_ArrayEqualFunctor

// @f4 0x14043c260  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESPickNewIdleEvent {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPickNewIdleEvent(BSTEventSinkTESPickNewIdleEventPtrArray& arArray, BSTEventSinkTESPickNewIdleEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPickNewIdleEvent

// @f4 0x14043c2b0  bscore/bstarrayalg.h:197
namespace ns_Find_TESPickpocketFailedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPickpocketFailedEvent_ArrayEqualFunctor(BSTEventSinkTESPickpocketFailedEventPtrArray& arArray, BSTEventSinkTESPickpocketFailedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESPickpocketFailedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPickpocketFailedEvent_ArrayEqualFunctor

// @f4 0x14043c300  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESPickpocketFailedEvent {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPickpocketFailedEvent(BSTEventSinkTESPickpocketFailedEventPtrArray& arArray, BSTEventSinkTESPickpocketFailedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPickpocketFailedEvent

// @f4 0x14043c350  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestInitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestInitEvent_ArrayEqualFunctor(BSTEventSinkTESQuestInitEventPtrArray& arArray, BSTEventSinkTESQuestInitEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESQuestInitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestInitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestInitEvent_ArrayEqualFunctor

// @f4 0x14043c3a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESQuestInitEvent {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestInitEvent(BSTEventSinkTESQuestInitEventPtrArray& arArray, BSTEventSinkTESQuestInitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestInitEvent

// @f4 0x14043c3f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestStageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStageEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageEventPtrArray& arArray, BSTEventSinkTESQuestStageEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESQuestStageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStageEvent_ArrayEqualFunctor

// @f4 0x14043c440  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESQuestStageEvent {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStageEvent(BSTEventSinkTESQuestStageEventPtrArray& arArray, BSTEventSinkTESQuestStageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStageEvent

// @f4 0x14043c490  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageItemDoneEventPtrArray& arArray, BSTEventSinkTESQuestStageItemDoneEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor

// @f4 0x14043c4e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStageItemDoneEvent(BSTEventSinkTESQuestStageItemDoneEventPtrArray& arArray, BSTEventSinkTESQuestStageItemDoneEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStageItemDoneEvent

// @f4 0x14043c530  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestStartStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStartStopEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStartStopEventPtrArray& arArray, BSTEventSinkTESQuestStartStopEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESQuestStartStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStartStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStartStopEvent_ArrayEqualFunctor

// @f4 0x14043c580  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESQuestStartStopEvent {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStartStopEvent(BSTEventSinkTESQuestStartStopEventPtrArray& arArray, BSTEventSinkTESQuestStartStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStartStopEvent

// @f4 0x14043c5d0  bscore/bstarrayalg.h:197
namespace ns_Find_TESResetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESResetEvent_ArrayEqualFunctor(BSTEventSinkTESResetEventPtrArray& arArray, BSTEventSinkTESResetEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESResetEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESResetEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESResetEvent_ArrayEqualFunctor

// @f4 0x14043c620  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESResetEvent {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESResetEvent(BSTEventSinkTESResetEventPtrArray& arArray, BSTEventSinkTESResetEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESResetEvent

// @f4 0x14043c670  bscore/bstarrayalg.h:197
namespace ns_Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTEventSink<TESResolveNPCTemplatesEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResolveNPCTemplatesEvent* a, const BSTEventSinkTESResolveNPCTemplatesEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& arArray, BSTEventSinkTESResolveNPCTemplatesEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor

// @f4 0x14043c6c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESResolveNPCTemplatesEvent(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& arArray, BSTEventSinkTESResolveNPCTemplatesEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESResolveNPCTemplatesEvent

// @f4 0x14043c710  bscore/bstarrayalg.h:197
namespace ns_Find_TESSceneActionEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSceneActionEvent_ArrayEqualFunctor(BSTEventSinkTESSceneActionEventPtrArray& arArray, BSTEventSinkTESSceneActionEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSceneActionEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSceneActionEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSceneActionEvent_ArrayEqualFunctor

// @f4 0x14043c760  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSceneActionEvent {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSceneActionEvent(BSTEventSinkTESSceneActionEventPtrArray& arArray, BSTEventSinkTESSceneActionEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSceneActionEvent

// @f4 0x14043c7b0  bscore/bstarrayalg.h:197
namespace ns_Find_TESSceneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSceneEvent_ArrayEqualFunctor(BSTEventSinkTESSceneEventPtrArray& arArray, BSTEventSinkTESSceneEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSceneEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSceneEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSceneEvent_ArrayEqualFunctor

// @f4 0x14043c800  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSceneEvent {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSceneEvent(BSTEventSinkTESSceneEventPtrArray& arArray, BSTEventSinkTESSceneEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSceneEvent

// @f4 0x14043c850  bscore/bstarrayalg.h:197
namespace ns_Find_TESScenePhaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESScenePhaseEvent_ArrayEqualFunctor(BSTEventSinkTESScenePhaseEventPtrArray& arArray, BSTEventSinkTESScenePhaseEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESScenePhaseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESScenePhaseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESScenePhaseEvent_ArrayEqualFunctor

// @f4 0x14043c8a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESScenePhaseEvent {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESScenePhaseEvent(BSTEventSinkTESScenePhaseEventPtrArray& arArray, BSTEventSinkTESScenePhaseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESScenePhaseEvent

// @f4 0x14043c8f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESSellEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSellEvent_ArrayEqualFunctor(BSTEventSinkTESSellEventPtrArray& arArray, BSTEventSinkTESSellEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSellEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSellEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSellEvent_ArrayEqualFunctor

// @f4 0x14043c940  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSellEvent {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSellEvent(BSTEventSinkTESSellEventPtrArray& arArray, BSTEventSinkTESSellEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSellEvent

// @f4 0x14043c990  bscore/bstarrayalg.h:197
namespace ns_Find_TESSleepStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSleepStartEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStartEventPtrArray& arArray, BSTEventSinkTESSleepStartEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSleepStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSleepStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSleepStartEvent_ArrayEqualFunctor

// @f4 0x14043c9e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSleepStartEvent {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSleepStartEvent(BSTEventSinkTESSleepStartEventPtrArray& arArray, BSTEventSinkTESSleepStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSleepStartEvent

// @f4 0x14043ca30  bscore/bstarrayalg.h:197
namespace ns_Find_TESSleepStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSleepStopEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStopEventPtrArray& arArray, BSTEventSinkTESSleepStopEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSleepStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSleepStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSleepStopEvent_ArrayEqualFunctor

// @f4 0x14043ca80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSleepStopEvent {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSleepStopEvent(BSTEventSinkTESSleepStopEventPtrArray& arArray, BSTEventSinkTESSleepStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSleepStopEvent

// @f4 0x14043cad0  bscore/bstarrayalg.h:197
namespace ns_Find_TESSpellCastEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSpellCastEvent_ArrayEqualFunctor(BSTEventSinkTESSpellCastEventPtrArray& arArray, BSTEventSinkTESSpellCastEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSpellCastEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSpellCastEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSpellCastEvent_ArrayEqualFunctor

// @f4 0x14043cb20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSpellCastEvent {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSpellCastEvent(BSTEventSinkTESSpellCastEventPtrArray& arArray, BSTEventSinkTESSpellCastEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSpellCastEvent

// @f4 0x14043cb70  bscore/bstarrayalg.h:197
namespace ns_Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& arArray, BSTEventSinkTESSwitchRaceCompleteEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor

// @f4 0x14043cbc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSwitchRaceCompleteEvent(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& arArray, BSTEventSinkTESSwitchRaceCompleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSwitchRaceCompleteEvent

// @f4 0x14043cc10  bscore/bstarrayalg.h:197
namespace ns_Find_TESTopicInfoEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTopicInfoEvent_ArrayEqualFunctor(BSTEventSinkTESTopicInfoEventPtrArray& arArray, BSTEventSinkTESTopicInfoEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTopicInfoEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTopicInfoEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTopicInfoEvent_ArrayEqualFunctor

// @f4 0x14043cc60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTopicInfoEvent {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTopicInfoEvent(BSTEventSinkTESTopicInfoEventPtrArray& arArray, BSTEventSinkTESTopicInfoEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTopicInfoEvent
