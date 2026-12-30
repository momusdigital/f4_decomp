// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TwoPointers.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/TESDataHandler.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x140f53b30  bsmain/BSModelDB.h:365
TwoPointers* FleePackage_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140f53b50  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FleePackage_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::FleePackage_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f53b90  bsmain/BSQueuedResourceCollection.h:216
// FleePackage_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* FleePackage_lambda_3917b636_ctor(Self* self, Self* other) {
    self->value = other->value;
    return self;
}

// @f4 0x140f53ba0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FleePackage_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140f53bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FleePackage_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FleePackage_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_FleePackage_lambda_4b841932_operator_call

// @f4 0x140f545f0  game/ai/custompackages/FleePackage.cpp:105
namespace ns_FleePackage_FindTeleportDoor {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;  // 08
};

class TESObjectCELL;

class TESObjectREFR
{
public:
    const void* const* vtable;          // 00
    uint8_t formData[0x18];             // 08
    BSHandleRefObject handleRefObject;  // 20
    uint8_t unk30[0x88];                // 30
    TESObjectCELL* parentCell;          // B8
    uint8_t unkC0[0x10];                // C0
    NiPoint3 position;                  // D0
};

class TES
{
public:
    void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(TESObjectCELL* cell, const NiPoint3& origin, float radius, const NiPoint3* center, float range,
                       bool (*callback)(TESObjectREFR*, void*), void* data);
};

extern TES* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* pcombatActor_FleePackage;
extern TESObjectREFR* spstaticTeleportDoor_FleePackage;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const float real_457a0000;
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* ref);
bool FleePackage_EvaluateReferenceforTeleportDoor(TESObjectREFR* ref, void* data);

struct FleePackage
{
    uint8_t unk00[0xF0];
    uint32_t hTeleportDoor;  // F0
    uint32_t hRefFleeTo;         // F4
    bool bEvaluatePoint;           // F8

    bool FleePackage_FindTeleportDoor(TESObjectREFR* ref, TESObjectREFR* context);
};

// Searches around the reference for the best candidate and stores its handle; returns whether one was found.
bool FleePackage::FleePackage_FindTeleportDoor(TESObjectREFR* apActor, TESObjectREFR* apThreat)
{
    if (!bEvaluatePoint)
        return false;
    if (!apThreat)
        return false;
    pcombatActor_FleePackage = apThreat;
    if (TESObjectREFR_GetRefPersists(apActor))
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(apActor->parentCell, apActor->position, real_457a0000, &apActor->position, real_457a0000,
                                     FleePackage_EvaluateReferenceforTeleportDoor, apActor);
    uint32_t handle;
    TESObjectREFR* best = spstaticTeleportDoor_FleePackage;
    if (best && (best->handleRefObject.refCount & 0x3FF) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, best);
    hTeleportDoor = handle;
    TESObjectREFR* found = spstaticTeleportDoor_FleePackage;
    bool result = found != 0;
    pcombatActor_FleePackage = 0;
    if (found)
    {
        spstaticTeleportDoor_FleePackage = 0;
        found->handleRefObject.DecRefHandle();
    }
    return result;
}
}   // namespace ns_FleePackage_FindTeleportDoor

// @f4 0x140f54d30  game/ai/custompackages/FleePackage.cpp:320
namespace ns_FleePackage_AddAvoidedRef {
struct FleePackage;

struct FleePackage
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
    void AddAvoidedRef();
};

void AddUnique_BSPointerHandle_TESObjectREFR(void*);

void FleePackage::AddAvoidedRef()
{
    AddUnique_BSPointerHandle_TESObjectREFR(&mc8);
}
}   // namespace ns_FleePackage_AddAvoidedRef

// @f4 0x140f54d50  game/ai/custompackages/FleePackage.cpp:326
namespace ns_FleePackage_RemoveAvoidedRef {

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject kHandleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
};

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : m_handle(rhs.m_handle) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
    void SetInvalid() { m_handle = 0; }
};



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    uint32_t count() const { return BSTArrayBase::size; }
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& arArray, const Key& akKey);

class PackageLocation {
public:
    void SetLocReference(TESObjectREFR* apRef);
};

class FleePackage;

class PackageTarget {
    friend class FleePackage;
public:
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetTargReference(TESObjectREFR* apRef);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};

class TESPackage {
public:
    uint64_t unk00, SourceFiles_pArray, unk10, unk18, unk20, unk28, unk30;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
};

class FleePackage : public TESPackage {
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;
    float pFleePointX, pFleePointY, pFleePointZ, fFleeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;

    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};
template <class T>
struct NiPointerHolder {
    T* ptr;
    void Release() {
        if (ptr) {
            ptr->kHandleRef.DecRefCount();
        }
    }
};

// src: PC_PDB_2019 0x140f54d50
void FleePackage::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    RemoveFirstEqual(AvoidRefsA, ahRef);
    if (pPackTarg && pPackTarg->GetTargReference() == ahRef) {
        if (AvoidRefsA.count() != 0) {
            pPackTarg->SetTargReference(AvoidRefsA[0]);
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(AvoidRefsA[0], spRef);
            NiPointerHolder<TESObjectREFR> holder = { spRef.m_pObject };
            pPackLoc->SetLocReference(holder.ptr);
            holder.Release();
        } else {
            pPackTarg->SetTargReference((TESObjectREFR*)0);
            pPackLoc->SetLocReference(0);
        }
    }
    if (ahRef == hRefFleeTo) {
        hRefFleeTo.SetInvalid();
    }
}
}   // namespace ns_FleePackage_RemoveAvoidedRef

// @f4 0x140f54e30  game/ai/custompackages/FleePackage.cpp:490
namespace ns_FleePackage_FindGuardFriend {
// src: PC_PDB_2019 0x140f54e30
// Searches the references around the actor for a guard or friend to flee to and keeps a
// handle to the one the search callback picked.

class TESObjectREFR
{
public:
    uint8_t header[0x28];
    uint32_t uiRefCountAndFlags;
    uint8_t body[0xd0 - 0x2c];
    struct NiPoint3
    {
        float x, y, z;
    } location;
};

class Actor : public TESObjectREFR
{
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};


void TESDataHandler_EnumReferencesCloseToRef(TESDataHandler* apDataHandler, TESObjectREFR* apRef, float afSearchRadius,
                   const TESObjectREFR::NiPoint3* apCenter, float afRadius,
                   bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiData);

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern float real_45fa0000;
extern TESObjectREFR* pstaticActor;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

class FleePackage
{
public:
    void FindGuardFriend(Actor* apActor);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR* apRef, __int64 aiData);

    uint8_t package[0xf4];
    BSPointerHandle<TESObjectREFR> hRefFleeTo;
};

void FleePackage::FindGuardFriend(Actor* apActor)
{
    float fRadius = real_45fa0000;
    TESDataHandler_EnumReferencesCloseToRef(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apActor, fRadius, &apActor->location, fRadius,
                                            &FleePackage::EvaluateReferenceforGuardorFriend,
                                            reinterpret_cast<__int64>(apActor));
    TESObjectREFR* found = pstaticActor;
    BSPointerHandle<TESObjectREFR> handle;
    if (found && !(found->uiRefCountAndFlags & 0x3ff))
    {
        handle.uiHandle = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        BSPointerHandle<TESObjectREFR> created = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(found);
        handle.uiHandle = created.uiHandle;
    }
    pstaticActor = 0;
    hRefFleeTo.uiHandle = handle.uiHandle;
}
}   // namespace ns_FleePackage_FindGuardFriend

// @f4 0x140f54ec0  game/ai/custompackages/FleePackage.cpp:261
namespace ns_FleePackage_SetRefFleeTo {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};


extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, TESObjectREFR* target);

// An object holding a handle at +0xf4.  src: reasoned name
struct FleePackage {
    char unknown000[0xf4];
    Handle hRefFleeTo;

    void FleePackage_SetRefFleeTo(TESObjectREFR* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void FleePackage::FleePackage_SetRefFleeTo(TESObjectREFR* apRef)
{
    FleePackage* self = this;
    if (apRef && !(apRef->m_uiRefCount & 0x3ff)) {
        self->hRefFleeTo = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, apRef);
        self->hRefFleeTo = made;
    }
}
}   // namespace ns_FleePackage_SetRefFleeTo

// @f4 0x140f55150  game/ai/custompackages/FleePackage.cpp:384
namespace ns_FleePackage_EvaluateReferenceforGuardorFriend {
class Actor;
class CombatController;
class TESObjectCELL;
class TESObjectREFR;

extern bool CombatController_IsActoraCombatTarget(CombatController const *self, Actor *apActor) throw();
extern bool Actor_DoesSwim(Actor const *self) throw();
extern bool Actor_IsAllowedToSwim(Actor const *self) throw();
extern bool Actor_SwimsOnly(Actor const *self) throw();
extern float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR const *self) throw();

struct RefMethods {
    void *pad[0x600 / 8];
    bool (*IsDead)(TESObjectREFR *, bool);
    void *pad608[(0x7f0 - 0x608) / 8];
    bool (*IsInCombat)(TESObjectREFR *);
};

class TESObjectREFR {
public:
    RefMethods *vtable;
    char pad08[0x10 - 8];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xd0 - 0xc0];
    float location[3];

    bool IsDead(bool abNotEssential) { return vtable->IsDead(this, abNotEssential); }
    bool IsInCombat() { return vtable->IsInCombat(this); }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsIgnored() const { return (formFlags >> 14) & 1; }
};

class Actor : public TESObjectREFR {
public:
    char pade0[0x2d0 - 0xe0];
    unsigned int niFlags;
    char pad2d4[0x328 - 0x2d4];
    CombatController *pCombatController;
    bool IsFlag30Set() const { return (niFlags >> 30) & 1; }
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern TESObjectREFR *pstaticActor;

class FleePackage {
public:
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x140f55150
bool FleePackage::EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData)
{
    Actor *pFleeingActor = (Actor *)aiFilterData;
    if (!apRef || apRef->IsDead(false) || apRef->IsDeleted() || apRef->IsIgnored() || apRef->IsDisabled())
        return false;
    if (!pFleeingActor)
        return false;

    Actor *pActor = apRef->formType == 0x41 ? (Actor *)apRef : 0;
    bool bHostile = false;
    if (!pActor)
        return false;
    if (pActor->IsInCombat())
        bHostile = true;
    else if (pFleeingActor->IsInCombat()) {
        if (CombatController_IsActoraCombatTarget(pFleeingActor->pCombatController, pActor))
            bHostile = true;
    }

    if (pActor == pFleeingActor || pFleeingActor == TESObjectREFR_pPlayerRefr || bHostile || pActor->IsDisabled()
        || pActor->IsDead(false) || pActor->IsDeleted() || !pActor->IsFlag30Set())
        return false;

    float fZ = pActor->location[2];
    if (Actor_DoesSwim(pFleeingActor) && Actor_IsAllowedToSwim(pFleeingActor)) {
        if (Actor_SwimsOnly(pFleeingActor) && pActor->parentCell && !(TESObjectREFR_GetRelevantWaterHeight(pActor) >= fZ))
            return false;
    } else if (pActor->parentCell && TESObjectREFR_GetRelevantWaterHeight(pActor) > fZ)
        return false;
    pstaticActor = pActor;
    return true;

}
}   // namespace ns_FleePackage_EvaluateReferenceforGuardorFriend

// @f4 0x140f55300  game/ai/custompackages/FleePackage.cpp:254
namespace ns_FleePackage_SetTeleportDoor {
extern int BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(int* out);


struct FleePackage {
    char pad[0xF0];
    int hTeleportDoor;
    void FleePackage_SetTeleportDoor(TESObjectREFR* obj);
};
void FleePackage::FleePackage_SetTeleportDoor(TESObjectREFR* apdoor) {
    int v;
    if (apdoor && (apdoor->m_uiRefCount & 0x3ff) == 0) {
        v = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&v);
    }
    hTeleportDoor = v;
}
}   // namespace ns_FleePackage_SetTeleportDoor

// @f4 0x140f55540  game/ai/custompackages/FleePackage.cpp:562
namespace ns_FleePackage_SaveGame {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (FleePackage)
class FleePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefCount();
    }

    ObjectRefHandleArray AvoidRefsA;        // c8
    NiPoint3 pFleePoint;                    // e0
    float fFleeTimer;                       // ec
    ObjectRefHandle hTeleportDoor;          // f0
    ObjectRefHandle hRefFleeTo;             // f4
    bool bEvaluatePoint;                    // f8
    bool bCombatMode;                       // f9
    bool bFleeSucceeded;                    // fa
    bool bknowstarget;                      // fb
    bool busehorse;                         // fc
};

// src: PC_PDB_2019 0x140f55540
void FleePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bEvaluatePoint);
    apSaveGameBuffer->Write(bCombatMode);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeTimer);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bknowstarget);
    apSaveGameBuffer->Write(busehorse);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
}
}   // namespace ns_FleePackage_SaveGame

// @f4 0x140f55820  game/ai/custompackages/FleePackage.cpp:584
namespace ns_FleePackage_LoadGame {
// src: checked FO4 Buffer field serialization reference; target offsets, array resize and element loop independently recovered.
struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);unsigned BGSLoadGameBuffer_LoadVariableSizedValue();};struct Point{float x,y,z;};struct Array{unsigned* data;unsigned count,capacity;void BSTArray_SetSize_BGSProcedureStayAway(unsigned);};
struct FleePackage{void* unk00;void* unk08;void* unk10;void* unk18;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* unk68;void* unk70;void* unk78;void* unk80;void* unk88;void* unk90;void* unk98;void* unka0;void* unka8;void* unkb0;void* unkb8;void* unkc0;Array array;void* unkD8;Point fieldE0;unsigned fieldEC,fieldF0,fieldF4;unsigned char fieldF8,fieldF9,fieldFA,fieldFB,fieldFC;void TESPackage_LoadGame(BGSLoadFormBuffer*);void FleePackage_LoadGame(BGSLoadFormBuffer*);};
void FleePackage::FleePackage_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer){TESPackage_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldF8,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldF9,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldE0,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldEC,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFA,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFB,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fieldFC,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&fieldF0);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&fieldF4);unsigned n=apLoadGameBuffer->BGSLoadGameBuffer_LoadVariableSizedValue();array.BSTArray_SetSize_BGSProcedureStayAway(n);for(unsigned i=0;i<n;++i)apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&array.data[i]);}
}   // namespace ns_FleePackage_LoadGame

// @f4 0x140f55980  game/ai/AIProcess.h:1380
namespace ns_FleePackage_lambda_eaee3ad7_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FleePackage_lambda_eaee3ad7_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_eaee3ad7_operator_call

// @f4 0x140f559b0  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FleePackage_lambda_8ad563ef_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140f55cc0  game/ai/custompackages/FleePackage.cpp:503
namespace ns_FleePackage_lambda_741ba3c7_operator_call {
// Handle-counted base of a reference: the low ten bits of refCount count the strong references.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool notEssential);

    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    BSHandleRefObject handleRef;

    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct RefPointer {
    TESObjectREFR* object;
};

struct Timestamp {
    float seconds;
};

struct DetectionState {
    Timestamp GetLastSeen() const { return *reinterpret_cast<const Timestamp*>(reinterpret_cast<const uint8_t*>(this) + 0x44); }
};

struct ActorOwner {
    bool IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xf9) != 0; }
};

struct Tracker;

extern float AITimer_fTimer;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t& handle, RefPointer& reference);
DetectionState* Actor_RequestDetectionState(Tracker* tracker, TESObjectREFR* actor, uint32_t kind);

struct StaleActorCheck {
    ActorOwner* owner;
    Tracker* tracker;
    const float* maxAge;

    int FleePackage_lambda_741ba3c7_operator_call(const uint32_t& handle, bool& stale);
};

int StaleActorCheck::FleePackage_lambda_741ba3c7_operator_call(const uint32_t& href, bool& stale)
{
    RefPointer spref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(href, spref);
    TESObjectREFR* ref = spref.object;
    stale = !ref || ref->IsDead(false) || ref->IsDeleted();
    if (!stale && owner->IsEnabled()) {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (actor) {
            DetectionState* data = Actor_RequestDetectionState(tracker, actor, DETECTION_PRIORITY_NORMAL);
            if (data) {
                Timestamp lastSeen = data->GetLastSeen();
                stale = AITimer_fTimer - lastSeen.seconds > *maxAge;
            }
        } else {
            stale = true;
        }
    }
    if (ref)
        ref->handleRef.DecRefHandle();
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_741ba3c7_operator_call

// @f4 0x140f55dc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FleePackage_lambda_de502824_operator_call {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool FleePackage_lambda_de502824_operator_call(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::FleePackage_lambda_de502824_operator_call(ObjectReference* const& aHandle) const
{
    if (aHandle)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->registry, aHandle, group);
    return false;
}
}   // namespace ns_FleePackage_lambda_de502824_operator_call

// @f4 0x140f55e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FleePackage_lambda_b15994ca_operator_call {
struct Item;

struct Registry {
    void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(Item* item, uint32_t value);
};

struct Manager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    Registry registry;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Visits items and records each one with the visitor's value.
struct RecordVisitor {
    bool FleePackage_lambda_b15994ca_operator_call(Item** item);

    uint32_t value;
};

// Records the item, when there is one, with the visitor's value in the manager's registry; always returns false so
// the walk goes on.
bool RecordVisitor::FleePackage_lambda_b15994ca_operator_call(Item** aHandle)
{
    Item* current = *aHandle;
    if (current) {
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registry.BSResource_Streamer_RescheduleEntry_BSAnimationDBData(current, value);
    }
    return false;
}
}   // namespace ns_FleePackage_lambda_b15994ca_operator_call

// @f4 0x140f55ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FleePackage_lambda_a9ba16e0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FleePackage_lambda_a9ba16e0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FleePackage_lambda_a9ba16e0_operator_call

// @f4 0x140f55ef0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FleePackage_lambda_a9ba16e0_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140f55f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FleePackage_lambda_30032062_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FleePackage_lambda_30032062_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FleePackage_lambda_30032062_operator_call

// @f4 0x140f55f90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FleePackage_lambda_30032062_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140f56030  game/ai/AIProcess.h:1441
namespace ns_FleePackage_lambda_5217a6a1_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FleePackage_lambda_5217a6a1_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_5217a6a1_operator_call

// @f4 0x140f56070  game/ai/AIProcess.h:1453
namespace ns_FleePackage_lambda_9781e8c8_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int FleePackage_lambda_9781e8c8_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_9781e8c8_operator_call

// @f4 0x140f560b0  game/ai/AIProcess.h:1441
namespace ns_FleePackage_lambda_528704a5_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FleePackage_lambda_528704a5_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_FleePackage_lambda_528704a5_operator_call

// @f4 0x140f560e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_41e3272f {
extern "C" int FleePackage_lambda_41e3272f_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = FleePackage_lambda_41e3272f_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_41e3272f

// @f4 0x140f56250  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_741ba3c7 {
extern "C" int FleePackage_lambda_741ba3c7_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = FleePackage_lambda_741ba3c7_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_741ba3c7

// @f4 0x140f563c0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_9205c370 {
extern "C" int FleePackage_lambda_9205c370_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = FleePackage_lambda_9205c370_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_9205c370

// @f4 0x140f56530
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FleePackage;

void FleePackage_dtor(FleePackage* object);  // FleePackage's destructor

// src: RTTI (slot 0 of FleePackage's vtable, .?AVFleePackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FleePackage* object, unsigned int flags)
{
    FleePackage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x140f56600  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_SetSize {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 36  /* sizeof(BSPathingAvoidNode) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_SetSize

// @f4 0x142ab1d10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FleePackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FleePackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FleePackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FleePackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FleePackage

// @f4 0x142ab1d40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FleePackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab1d50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage

// @f4 0x142ab1d60  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FleePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FleePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FleePackage);
}

// @f4 0x142ab1d70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage

// @f4 0x142ab1d80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FleePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FleePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FleePackage);
}

// @f4 0x142ab1d90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FleePackage {
extern float DEG_1_FleePackage;
extern float DEG_15_FleePackage;

// Derives one global setting from another at startup.
void init_DEG_15_FleePackage()
{
    DEG_15_FleePackage = DEG_1_FleePackage * 15.0f;
}
}   // namespace ns_init_DEG_15_FleePackage

// @f4 0x142ab1db0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_FleePackage;
extern float DEG_1_FleePackage;

void init_DEG_1_FleePackage()
{
    DEG_1_FleePackage = DEG_TO_RAD_FleePackage;
}

// @f4 0x142ab1dd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FleePackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FleePackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FleePackage, 0);
}

// @f4 0x142ab1de0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_FleePackage;
extern float fBS2HkScaleSC_FleePackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_FleePackage()
{
    fBS2HkScaleSC_FleePackage = 1.0f / fHk2BSScaleSC_FleePackage;
}

// @f4 0x142ab1e00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FleePackage {
extern float DEG_15_FleePackage;
extern float fMaxAngleToConsiderForwardC_FleePackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FleePackage()
{
    fMaxAngleToConsiderForwardC_FleePackage = DEG_15_FleePackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FleePackage

// @f4 0x142ab1e20  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_FleePackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_FleePackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FleePackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_FleePackage = DEG_15_FleePackage;
}

// @f4 0x142ab1e40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FleePackage {
extern float DEG_1_FleePackage;
extern float fSmallAngleS_FleePackage;

void init_Movement_Constants_fSmallAngleS_FleePackage()
{
    fSmallAngleS_FleePackage = DEG_1_FleePackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FleePackage

// @f4 0x142ab1e60  bspathfinding/MovementDefines.h:208
extern float DEG_1_FleePackage;
extern float fSmallAngleSpeedS_FleePackage;

void init_Movement_Constants_fSmallAngleSpeedS_FleePackage()
{
    fSmallAngleSpeedS_FleePackage = DEG_1_FleePackage;
}

// @f4 0x142ab1e80  game/ai/custompackages/FleePackage.cpp:41
namespace ns_init_spstaticTeleportDoor_FleePackage {
void atexit_atonexit(void (*)());
void atexit_spstaticTeleportDoor_FleePackage();

void init_spstaticTeleportDoor_FleePackage()
{
    atexit_atonexit(atexit_spstaticTeleportDoor_FleePackage);
}
}   // namespace ns_init_spstaticTeleportDoor_FleePackage

// @f4 0x142ab1e90  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_FleePackage;
extern float vBS2HkScaleSC_FleePackage;
extern float vBS2HkScaleSC_m128_f32_1_FleePackage;
extern float vBS2HkScaleSC_m128_f32_2_FleePackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_FleePackage()
{
    vBS2HkScaleSC_FleePackage = fBS2HkScaleSC_FleePackage;
    vBS2HkScaleSC_m128_f32_1_FleePackage = fBS2HkScaleSC_FleePackage;
    vBS2HkScaleSC_m128_f32_2_FleePackage = fBS2HkScaleSC_FleePackage;
}

// @f4 0x142ab1ec0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FleePackage {
extern float fHk2BSScaleSC_FleePackage;
extern float vHk2BSScaleSC_FleePackage;
extern float vHk2BSScaleSC_m128_f32_1_FleePackage;
extern float vHk2BSScaleSC_m128_f32_2_FleePackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_FleePackage()
{
    vHk2BSScaleSC_FleePackage = fHk2BSScaleSC_FleePackage;
    vHk2BSScaleSC_m128_f32_1_FleePackage = fHk2BSScaleSC_FleePackage;
    vHk2BSScaleSC_m128_f32_2_FleePackage = fHk2BSScaleSC_FleePackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FleePackage

// @f4 0x142be6790
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be67f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FleePackage

// @f4 0x142be6800
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FleePackage()
{
}

// @f4 0x142be6810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FleePackage

// @f4 0x142be6820
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FleePackage()
{
}

// @f4 0x142be6830
namespace ns_atexit_spstaticTeleportDoor_FleePackage {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spstaticTeleportDoor_FleePackage;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_spstaticTeleportDoor_FleePackage()
{
    spstaticTeleportDoor_FleePackage.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_spstaticTeleportDoor_FleePackage
