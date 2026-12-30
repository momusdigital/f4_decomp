// Functions of game/ai/combat/CombatBehaviorEquip in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/ThreadData.h"
#include "NiPointer.h"
#include "shared/Form.h"
#include "types/CombatInventory.h"
#include "types/BGSSaveGameBuffer.h"
#include "enums/BSContainer.h"

// @f4 0x141105e40  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorEquip_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141105e60  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorEquip_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorEquip_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x141105ea0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorEquip_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141105eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorEquip_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorEquip_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_3917b636_operator_call

// @f4 0x141105f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_4b841932_operator_call

// @f4 0x141105f50  game/ai/combat/CombatBehaviorEquip.cpp:27
namespace ns_CombatBehaviorEquipContext_ctor_uint {
class CombatFormObject {
public:
    virtual ~CombatFormObject();
    virtual void DeleteThis();
    volatile long m_refCount;
    void IncRefCount(){_InterlockedIncrement(&m_refCount);}
    void DecRefCount(){if(_InterlockedDecrement(&m_refCount)==0)DeleteThis();}
};
class CombatInventoryItem:public CombatFormObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer():ptr(0) {}
    NiPointer& operator=(T* value) {
        T* old=ptr;
        if(old!=value){if(value)value->IncRefCount();ptr=value;if(old)old->DecRefCount();}
        return *this;
    }
};
class CombatEquipment {public:CombatInventoryItem* GetItem(unsigned short slots) const;};
class CombatInventory {
public:
    unsigned char reserved[352];
    CombatEquipment CurrentEquipment;
};
class CombatController {
public:
    unsigned char reserved[80];
    CombatInventory* pCombatInventory;
};
class CombatBehaviorThread;
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
class CombatBehaviorController {
public:
    unsigned char reserved[48];
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char reserved[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
class CombatBehaviorEquipContext:public CombatBehaviorContext<CombatBehaviorEquipContext> {
public:
    unsigned int uiSlot;
    NiPointer<CombatInventoryItem> spItem;
    bool bEquipped;
    CombatBehaviorEquipContext(unsigned int slot);
};
// src: PC_PDB_2019 0x141105f50
CombatBehaviorEquipContext::CombatBehaviorEquipContext(unsigned int auiSlot):uiSlot(auiSlot),bEquipped(false) {
    CombatInventory* inventory=CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory;
    unsigned short mask=1;
    mask=static_cast<unsigned short>(mask<<uiSlot);
    spItem=inventory->CurrentEquipment.GetItem(mask);
}

}   // namespace ns_CombatBehaviorEquipContext_ctor_uint

// @f4 0x141105ff0  game/ai/combat/CombatBehaviorEquip.cpp:36
namespace ns_CombatBehaviorEquipContext_CheckEquipmentChanged {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long refCount;
};

class CombatInventoryItemPtr {
public:
    CombatInventoryItemPtr& operator=(CombatInventoryItem* p) throw()
    {
        CombatInventoryItem* old = object;
        if (old != p) {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    CombatInventoryItem* object;
};

class CombatEquipment {
public:
    CombatInventoryItem* GetItem(uint16_t slotMask) const;
};

class CombatInventory {
public:
    bool CanEquip(uint32_t slot, CombatInventoryItem* item);
    bool IsItemEquipped(CombatInventoryItem* item) const;

    char pad000[0x160];
    CombatEquipment equipment;      // 0x160
};

struct CombatController {
    char pad000[0x50];
    CombatInventory* inventory;     // 0x50
};

struct CombatObj68 {
    char pad000[0x68];
    CombatController* controller; // 0x68
};

struct CombatActor {
    char pad000[0x158];
    CombatObj68* obj;     // 0x158
};


extern __declspec(thread) CombatActor* CombatBehaviorController_pCurrentThread;

class CombatBehaviorEquipContext {
public:
    bool CheckEquipmentChanged();

    uint32_t uiSlot;                // 0x00
    CombatInventoryItemPtr spItem;  // 0x08
    bool bEquipped;                 // 0x10
};

// src: PC_PDB_2019 0x141105ff0
bool CombatBehaviorEquipContext::CheckEquipmentChanged()
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->obj->controller->inventory;
    CombatInventoryItem* item = inventory->equipment.GetItem((uint16_t)(1 << uiSlot));
    if (item == spItem.object || !inventory->CanEquip(uiSlot, item)) {
        if (!bEquipped || !spItem.object || inventory->IsItemEquipped(spItem.object))
            return false;
    }
    spItem = item;
    bEquipped = false;
    return true;
}
}   // namespace ns_CombatBehaviorEquipContext_CheckEquipmentChanged

// @f4 0x1411060e0  game/ai/combat/CombatBehaviorEquip.cpp:61
class CombatInventoryItem;
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    CombatInventory* inventory;         // 0x50
};
struct CombatBehaviorController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorController* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorEquipContext
{
public:
    bool CanEquipItem() const;

    unsigned int slot;                  // 0x00
    CombatInventoryItem* item;          // 0x08
};

// Condition of the "Check Equip" node: the item can still be equipped in the slot.
bool CombatBehaviorEquipContext::CanEquipItem() const
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->behavior->pCombatController->inventory;
    return inventory->CanEquip(slot, item);
}

// @f4 0x141106120  game/ai/combat/CombatBehaviorEquip.cpp:68
namespace ns_CombatBehaviorEquipContext_EquipItem {
uint64_t CombatInventory_Equip(uint64_t, uint32_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint8_t CombatBehaviorEquipContext_EquipItem(uint64_t self)
{
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value371 = CombatBehaviorController_pCurrentThread;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value371 + 0x158);
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(self);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value411 + 0x68);
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value501 + 0x50);
    CombatInventory_Equip(value541, value481, value281);
    *reinterpret_cast<uint8_t*>(self + 0x10) = 1;
    return 1;
}
}   // namespace ns_CombatBehaviorEquipContext_EquipItem

// @f4 0x141106180  game/ai/combat/CombatBehaviorEquip.cpp:77
namespace ns_CombatBehaviorEquipContext_GetEquipmentType {
uint64_t CombatInventory_GetEquipSlot(uint64_t, uint32_t);
uint64_t CombatInventoryItemSlot_GetSlotIndex(uint64_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint32_t CombatBehaviorEquipContext_GetEquipmentType(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value61 == 0)) {
        const uint64_t value401 = CombatBehaviorController_pCurrentThread;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401 + 0x158);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0x68);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value511 + 0x50);
        const uint32_t value591 = *reinterpret_cast<const uint32_t*>(self);
        const uint64_t callResult611 = CombatInventory_GetEquipSlot(value551, value591);
        if (!(callResult611 == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t callResult821 = CombatInventoryItemSlot_GetSlotIndex(value711 + 0x28, callResult611);
            if (!(static_cast<uint32_t>(callResult821) != 0)) {
                const uint32_t value911 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                return (static_cast<uint32_t>((static_cast<int32_t>(value911) >> 8)) & 15);
            } else {
                if (!(static_cast<uint32_t>(callResult821) != 1)) {
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                    return (static_cast<uint32_t>((static_cast<int32_t>(value1111) >> 12)) & 15);
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_CombatBehaviorEquipContext_GetEquipmentType

// @f4 0x141106210  game/ai/combat/CombatBehaviorEquip.cpp:92
namespace ns_CombatBehaviorEquipContext_SaveGame {
// A growable byte buffer that values are appended to.
struct OutputStream;

void BGSSaveGameBuffer_ExpandBuffer(OutputStream* stream, uint32_t size) throw();

struct OutputStream {
    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

static void Append(OutputStream* stream, uint32_t value) throw()
{
    uint32_t end = stream->position + 4;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    *reinterpret_cast<uint32_t*>(stream->buffer + stream->position) = value;
    stream->position = end;
}

static void Append(OutputStream* stream, uint8_t value) throw()
{
    uint32_t end = stream->position + 1;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    stream->buffer[stream->position] = value;
    stream->position = end;
}

class CombatInventoryItem;
struct CombatBehaviorEquipContext {
    void CombatBehaviorEquipContext_SaveGame(OutputStream* stream) throw();

    uint32_t uiSlot;
    uint32_t unk04;
    CombatInventoryItem* spItem;
    uint8_t bEquipped;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(CombatBehaviorEquipContext* record) throw();
void CombatObjectT_Save_CombatFormObject(OutputStream* stream, void* target) throw();

// Writes the record: its target, then its id and its flag.
void CombatBehaviorEquipContext::CombatBehaviorEquipContext_SaveGame(OutputStream* apSaveGameBuffer) throw()
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(this);
    CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, spItem);
    Append(apSaveGameBuffer, uiSlot);
    Append(apSaveGameBuffer, bEquipped);
}
}   // namespace ns_CombatBehaviorEquipContext_SaveGame

// @f4 0x1411062a0  game/ai/combat/CombatBehaviorEquip.cpp:103
namespace ns_CombatBehaviorEquipContext_LoadGame {


struct LoadSource;

struct CombatBehaviorEquipContext;

void CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(CombatBehaviorEquipContext* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A value, a reference-counted object and a flag, loaded in that order after the record's first part.
struct CombatBehaviorEquipContext
{
	unsigned int           uiSlot;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	bool                   bEquipped;    // 10

	void CombatBehaviorEquipContext_LoadGame(LoadSource* a_source);
};

void CombatBehaviorEquipContext::CombatBehaviorEquipContext_LoadGame(LoadSource* apLoadGameBuffer)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(this, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiSlot, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bEquipped, 1, 1);
}
}   // namespace ns_CombatBehaviorEquipContext_LoadGame

// @f4 0x1411067c0  game/ai/combat/CombatBehaviorEquip.cpp:166
void CombatBehaviorEquipObject_Enter();

void CombatBehaviorEquipRangedWeapon_Enter(void)
{
    CombatBehaviorEquipObject_Enter();
    return;
}

// @f4 0x1411069a0  game/ai/combat/CombatBehaviorEquip.cpp:195
namespace ns_CombatBehaviorEquipSpell_Update {
struct Actor;

// A pointer handle whose 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Combat handle with its cached smart pointer, raw pointer and original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155
extern "C" unsigned tls_index;  // module TLS index

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer

// Refcounted subobject embedded in Actor; slot 1 deletes the object.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;
    char pad30[0x134 - 0x30];
    unsigned weaponStateBits;  // ActorState bits: nWeaponState at bit 1
};

struct ActorSmartPtr  // src: PDB 1.10.155
{
    Actor* m_pObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6C[0x178 - 0x6C];
    ActorSmartPtr spCachedAttacker;
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

// Per-thread combat behavior thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // Ascend

// src: PDB 1.10.155
class CombatBehaviorEquipSpell
{
public:
    void Update();  // src: PC_PDB_2019 0x1411069a0
};

// src: PC_PDB_2019 0x1411069a0
void CombatBehaviorEquipSpell::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;

    unsigned iBitsLocal = controller->hAttacker.iBits;
    Actor* attacker = controller->spCachedAttacker.m_pObject;

    unsigned* selected = (unsigned*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &iBitsLocal;
    unsigned iBits = *selected;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    int weaponState = (int)((current->weaponStateBits >> 1) & 7);
    if (weaponState >= 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorEquipSpell_Update

// @f4 0x141106a90  game/ai/AIProcess.h:1380
namespace ns_CombatBehaviorEquip_lambda_ae7b9ce8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorEquip_lambda_ae7b9ce8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorEquip_lambda_ae7b9ce8_operator_call

// @f4 0x141106ac0  game/ai/AIProcess.h:1395
namespace ns_CombatBehaviorEquip_lambda_924e7a75_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorEquip_lambda_924e7a75_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorEquip_lambda_924e7a75_operator_call

// @f4 0x141106b20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorEquip_lambda_06d12051_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_06d12051_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_06d12051_operator_call

// @f4 0x141106ba0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_052cc04c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141106c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorEquip_lambda_26478e74_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_26478e74_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_26478e74_operator_call

// @f4 0x141106cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_f0e344a3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorEquip_lambda_f0e344a3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_f0e344a3_operator_call

// @f4 0x141106cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl

// @f4 0x141106d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_0e826e2d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_0e826e2d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorEquip_lambda_0e826e2d_operator_call

// @f4 0x141106d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl

// @f4 0x141106df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_9c64fc20_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorEquip_lambda_9c64fc20_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorEquip_lambda_9c64fc20_operator_call

// @f4 0x141106e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl

// @f4 0x141106ec0  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorEquip_lambda_dc8e353c_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorEquip_lambda_dc8e353c_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorEquip_lambda_dc8e353c_operator_call

// @f4 0x141106f00  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorEquip_lambda_0a0e6669_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x141106f90  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorEquip_lambda_5c2196ff_operator_call {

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

uint32_t CombatBehaviorEquip_lambda_5c2196ff_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatBehaviorEquip_lambda_5c2196ff_operator_call

// @f4 0x141107010  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5

// @f4 0x141107090  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1

// @f4 0x141107160  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext {
struct Item;
struct Key;

bool FindCombatBlackboardMember(Item* item, const Key* key);

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    Item* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext(const Key* key);
};

// Returns the first item that matches the key; null when none does.
Item* Array::CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext(const Key* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (FindCombatBlackboardMember(static_cast<Item**>(data)[i], arName))
        {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Item**>(data)[found] : NULL;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext

// @f4 0x141107290  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext

// @f4 0x1411073f0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext {

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext

// @f4 0x142abd110  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip

// @f4 0x142abd140  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorEquip()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abd150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip

// @f4 0x142abd160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip

// @f4 0x142abd170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip

// @f4 0x142abd180  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip

// @f4 0x142abd190  bscore/bscoremath.h:47
extern float DEG_1_CombatBehaviorEquip;
extern float DEG_15_CombatBehaviorEquip;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorEquip()
{
    DEG_15_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip * 15.0f;
}

// @f4 0x142abd1b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorEquip {
extern float DEG_TO_RAD_CombatBehaviorEquip;
extern float DEG_1_CombatBehaviorEquip;

void init_DEG_1_CombatBehaviorEquip()
{
    DEG_1_CombatBehaviorEquip = DEG_TO_RAD_CombatBehaviorEquip;
}
}   // namespace ns_init_DEG_1_CombatBehaviorEquip

// @f4 0x142abd1d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorEquip[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorEquip()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorEquip, 0);
}

// @f4 0x142abd1e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip {
extern float fHk2BSScaleSC_CombatBehaviorEquip;
extern float fBS2HkScaleSC_CombatBehaviorEquip;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip()
{
    fBS2HkScaleSC_CombatBehaviorEquip = 1.0f / fHk2BSScaleSC_CombatBehaviorEquip;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip

// @f4 0x142abd200  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip {
extern float DEG_15_CombatBehaviorEquip;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorEquip;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorEquip = DEG_15_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip

// @f4 0x142abd220  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip {
extern float DEG_15_CombatBehaviorEquip;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip = DEG_15_CombatBehaviorEquip;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip

// @f4 0x142abd240  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip {
extern float DEG_1_CombatBehaviorEquip;
extern float fSmallAngleS_CombatBehaviorEquip;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip()
{
    fSmallAngleS_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip

// @f4 0x142abd260  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip {
extern float DEG_1_CombatBehaviorEquip;
extern float fSmallAngleSpeedS_CombatBehaviorEquip;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip()
{
    fSmallAngleSpeedS_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip

// @f4 0x142abd280  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatBehaviorEquip;
extern float vBS2HkScaleSC_CombatBehaviorEquip;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorEquip;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorEquip;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorEquip()
{
	vBS2HkScaleSC_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
}

// @f4 0x142abd2b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip {
extern float fHk2BSScaleSC_CombatBehaviorEquip;
extern float vHk2BSScaleSC_CombatBehaviorEquip;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorEquip;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorEquip;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip()
{
	vHk2BSScaleSC_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip

// @f4 0x142bebf60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip

// @f4 0x142bebfc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip

// @f4 0x142bebfd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip

// @f4 0x142bebfe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip

// @f4 0x142bebff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip
