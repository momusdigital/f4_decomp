// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include <type_traits>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchView.h"
#include "shared/HashMap.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "NiPoint2.h"
#include "types/TBO_InstanceData.h"
#include "enums/BSContainer.h"
#include "types/BGSAnimationSubGraphDataSingleton.h"

// @f4 0x1403592e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_Clear {
struct NiRefObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t m_uiRefCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    NiRefObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ItemContainer* container);

void BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_Clear(ItemContainer* container, bool abFreeMemory) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    NiRefObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->m_uiRefCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(container);
        }
        container->count = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_Clear

// @f4 0x140359370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_Clear {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_NiPoint2_BSScrapArrayAllocator_Clear(ScrapBuffer14035* buffer, bool abFreeMemory)
{
    if (buffer->data) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_Clear

// @f4 0x1403593d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_Create {
class MemoryManager;
class TESObjectWEAP;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectWEAP* TESObjectWEAP_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectWEAP* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectWEAP* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x300;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return TESObjectWEAP_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_Create

// @f4 0x140359420  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MELEE_ATTACK_SPEED {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MELEE_ATTACK_SPEED(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MELEE_ATTACK_SPEED

// @f4 0x140359480  bscore/BSTArray.inl:1452
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}

// @f4 0x140359520  shared/tesforms/objects/TESObjectWEAP.cpp:491
namespace ns_WeaponUtils_CollectCalculationIdentifiers_ForEachOperator {
extern "C" bool SubGraphDataUtils_GetAllKeywordsMatch(void* self, void* key);
extern "C" void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(void* self, void* out);
extern "C" void BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(void* self, void* a, void* b);

struct CollectCalculationIdentifiers {
    uint8_t unk00[8];
    void* rImportantIdentifiersA;
    void* rRaceKeywordBaseA;
};

struct SubGraphData {
    uint8_t unk00[8];
    uint8_t rImportantIdentifiersA[0x48];
    uint32_t eRole;
};

extern "C" uint32_t WeaponUtils_CollectCalculationIdentifiers_ForEachOperator(CollectCalculationIdentifiers* self, SubGraphData* arg)
{
    if (arg->eRole <= BGSAnimationSubGraphDataSingleton::SGR_WEAPON) {
        if (SubGraphDataUtils_GetAllKeywordsMatch(self->rRaceKeywordBaseA, &arg->rImportantIdentifiersA)) {
            BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(self->rImportantIdentifiersA, arg, arg);
            return BSContainer::Continue;
        }
    }
    if (arg->eRole == BGSAnimationSubGraphDataSingleton::SGR_WEAPON) {
        uint8_t flag = 0;
        void* ptr = &flag;
        BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(&arg->rImportantIdentifiersA, &ptr);
        if (flag == 0) {
            BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(self->rImportantIdentifiersA, arg, arg);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_WeaponUtils_CollectCalculationIdentifiers_ForEachOperator

// @f4 0x1403595f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_MELEE_ATTACK_SPEED {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_MELEE_ATTACK_SPEED(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MELEE_ATTACK_SPEED

// @f4 0x140359720  shared/tesforms/objects/TESObjectWEAP.h:387
namespace ns_TESObjectWEAP_GetBaseInstanceData {
struct TESObjectWEAP { char m_pad[1]; };
TESObjectWEAP* TESObjectWEAP_GetBaseInstanceData(const TESObjectWEAP* self) { return (TESObjectWEAP*)(self + 0x198); }
}   // namespace ns_TESObjectWEAP_GetBaseInstanceData

// @f4 0x140359730  shared/tesforms/objects/TESObjectWEAP.h:566
// src: reasoned — reads a nested scalar from instance data or the base object.
float GetNestedInstanceOrBaseScalar(const void *owner, const void *instance) {
  const void *data = 0;
  if (instance)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
  if (!data)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(owner) + 0x230);
  return data ? *reinterpret_cast<const float *>(
                    static_cast<const uint8_t *>(data) + 0x1C)
              : 0.0f;
}

// @f4 0x140359760  shared/tesforms/objects/TESObjectWEAP.h:573
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::RangedData, field read only)
struct LocalRangedData {
    uint8_t pad[0x1c];         // src: reasoned
    float fBoltChargeSeconds;  // src: reasoned
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::InstanceData, fields read only)
struct LocalInstanceData {
    uint8_t pad00[0x98];                // src: reasoned
    LocalRangedData* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t padA0[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP, fields read only)
struct Weapon {
    uint8_t pad00[0x230];               // src: reasoned
    LocalRangedData* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t pad238[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
    float TESObjectWEAP_GetBoltChargeTime(const LocalInstanceData* apData) const;
};
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::GetBoltChargeTime)
float Weapon::TESObjectWEAP_GetBoltChargeTime(const LocalInstanceData* apData) const {
    float charge;
    const LocalRangedData* instRanged = 0;
    if (apData) {
        instRanged = apData->pRangedData;
    }
    if (instRanged) {
        charge = instRanged->fBoltChargeSeconds;
    } else if (pRangedData) {
        charge = pRangedData->fBoltChargeSeconds;
    } else {
        charge = 0.0f;
    }
    float speed;
    if (apData) {
        speed = apData->fSpeed;
    } else {
        speed = fSpeed;
    }
    return charge / speed;
}

// @f4 0x1403597b0  shared/tesforms/objects/BGSAimModel.h:101
struct BGSAimModel {
    char m_pad_0[0x20];
    char m_arr[1];
    void GetData(unsigned __int64 a);
};

extern "C" void BGSAimModel_Data_operator_assign(unsigned __int64, void*);
void BGSAimModel::GetData(unsigned __int64 a) { BGSAimModel_Data_operator_assign(a, m_arr); }

// @f4 0x1403597c0  shared/tesforms/objects/TESObjectWEAP.h:377
namespace ns_TESObjectWEAP_GetDescriptionOwnerFile {
// The file that owns a weapon's description: the file of its template weapon when it has one, else its own
// (the last file that changed it).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class TESFile;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);   // src: the shared symbol map; -1 is the last file

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectWEAP)
class TESObjectWEAP : public TESForm
{
public:
    TESFile* GetDescriptionOwnerFile();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2B8];
    TESObjectWEAP* weaponTemplate;
};

TESFile* TESObjectWEAP::GetDescriptionOwnerFile()
{
    if (weaponTemplate)
        return weaponTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace ns_TESObjectWEAP_GetDescriptionOwnerFile

// @f4 0x1403597e0  shared/tesforms/objects/TESObjectWEAP.h:392
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    BGSEquipSlot* TESObjectWEAP_GetEquipSlot(const void* instanceData) const;
private:
    BGSEquipSlot* equipSlot;
};

BGSEquipSlot* BGSEquipType::TESObjectWEAP_GetEquipSlot(const void* instanceData) const
{
    if (instanceData)
    {
        const char* data = static_cast<const char*>(instanceData);
        return *reinterpret_cast<BGSEquipSlot* const*>(data + 0x70);
    }
    return equipSlot;
}

// @f4 0x1403597f0  shared/tesforms/objects/BGSProjectile.h:192
float BGSProjectile_GetExplosionTimer(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe4);
}

// @f4 0x140359800  shared/tesforms/objects/TESObjectWEAP.h:711
namespace ns_TESObjectWEAP_GetFiringRumbleDuration {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x14.  src: reasoned name
struct RangedData {
    char unknown000[0x14];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct TESObjectWEAP {
    char unknown000[0x230];
    RangedData* part;

    float TESObjectWEAP_GetFiringRumbleDuration() const;
};

// The part's value, or the default when there is no part.
float TESObjectWEAP::TESObjectWEAP_GetFiringRumbleDuration() const
{
    return part ? part->value : 0.33000001311302185f;
}
}   // namespace ns_TESObjectWEAP_GetFiringRumbleDuration

// @f4 0x140359820  shared/tesforms/objects/TESObjectWEAP.h:701
namespace ns_TESObjectWEAP_GetFiringRumbleLeftMotorStrength {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0xc.  src: reasoned name
struct RangedData {
    char unknown000[0xc];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct TESObjectWEAP {
    char unknown000[0x230];
    RangedData* part;

    float TESObjectWEAP_GetFiringRumbleLeftMotorStrength() const;
};

// The part's value, or the default when there is no part.
float TESObjectWEAP::TESObjectWEAP_GetFiringRumbleLeftMotorStrength() const
{
    return part ? part->value : 0.5f;
}
}   // namespace ns_TESObjectWEAP_GetFiringRumbleLeftMotorStrength

// @f4 0x140359840  shared/tesforms/objects/TESObjectWEAP.h:716
namespace ns_TESObjectWEAP_GetFiringRumblePeriod {
struct TESObjectWEAP {
    char m_pad_0x0[0x230];
    char* WeaponData_pRangedData;
    int GetFiringRumblePeriod();
};

int TESObjectWEAP::GetFiringRumblePeriod() { return WeaponData_pRangedData ? *(int*)(WeaponData_pRangedData + 0x24) : 0; }
}   // namespace ns_TESObjectWEAP_GetFiringRumblePeriod

// @f4 0x140359860  shared/tesforms/objects/TESObjectWEAP.h:706
namespace ns_TESObjectWEAP_GetFiringRumbleRightMotorStrength {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x10.  src: reasoned name
struct RangedData {
    char unknown000[0x10];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct TESObjectWEAP {
    char unknown000[0x230];
    RangedData* part;

    float TESObjectWEAP_GetFiringRumbleRightMotorStrength() const;
};

// The part's value, or the default when there is no part.
float TESObjectWEAP::TESObjectWEAP_GetFiringRumbleRightMotorStrength() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_TESObjectWEAP_GetFiringRumbleRightMotorStrength

// @f4 0x140359880  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectWEAPFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2b);
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_GetFormID

// @f4 0x140359890  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_GetFormName {
class TESObjectWEAP;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual const char* GetFormName() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::GetFormName() const
{
    return name;
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_GetFormName

// @f4 0x1403598a0  shared/tesforms/objects/BGSProjectile.h:169
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int flags;
};
unsigned char BGSProjectile_GetHasExplosionAltTrigger(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1403598b0  shared/tesforms/objects/TESObjectWEAP.h:726
struct TESObjectWEAP_GetImpactDataSet_Item
{
    uint8_t unk00[0x58];
    void*    value; // 0x58
};

// Reasoned: the item's value, or this object's default (0x1f0) without an item.
struct TESObjectWEAP_GetImpactDataSet_Owner
{
    void* TESObjectWEAP_GetImpactDataSet(const TESObjectWEAP_GetImpactDataSet_Item* item) const;

    uint8_t unk000[0x1f0];
    void*    defaultValue; // 0x1f0
};

void* TESObjectWEAP_GetImpactDataSet_Owner::TESObjectWEAP_GetImpactDataSet(const TESObjectWEAP_GetImpactDataSet_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}

// @f4 0x1403598d0  bscore/BSTArray.inl:546
struct BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray at 0x08 (data at 0x08, size at 0x18); its last entry.
struct BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Owner
{
    BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Entry* BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast();

    uint64_t             unk00;
    BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Entry* data;     // 0x08
    uint64_t             capacity; // 0x10
    uint32_t             size;     // 0x18
};

BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Entry* BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast_Owner::BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_GetLast()
{
    return &data[size - 1];
}

// @f4 0x1403598e0  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_MELEE_ATTACK_SPEED(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}

// @f4 0x140359930  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectWEAPFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}

// @f4 0x140359940  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_GetObjectName

// @f4 0x140359950  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectWEAPFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xc);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_GetObjectType

// @f4 0x140359960  shared/tesforms/objects/TESObjectWEAP.h:977
extern const char* const weaponTypeString[];

const char* TESObjectWEAP_GetObjectTypeName(const void* weapon)
{
    const char* record = static_cast<const char*>(weapon);
    const int8_t type = *(record + 0x2CF);
    return weaponTypeString[type];
}

// @f4 0x140359980  shared/tesforms/objects/TESObjectWEAP.h:599
// src: reasoned — reads a nested pointer from instance data or the base object.
void *GetNestedInstanceOrBasePointer(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
    if (data)
      return *static_cast<void *const *>(data);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x230);
  if (data)
    return *static_cast<void *const *>(data);
  return 0;
}

// @f4 0x1403599b0  shared/tesforms/objects/TESObjectWEAP.h:868
namespace ns_TESObjectWEAP_GetPlayable {
struct Object;
struct TESObjectWEAP;

struct Object
{
    uint8_t pad0[0x110];
    uint32_t m110;
};

struct TESObjectWEAP
{
    uint8_t pad0[0x2a8];
    uint32_t WeaponData_uiFlags;
};

bool TESObjectWEAP_GetPlayable(const TESObjectWEAP* apArg1, Object* apData)
{
    uint8_t playable;
    if (apData != 0)
    {
        playable = (uint8_t)((apData->m110 >> 0x14) & 1);
    }
    else
    {
        playable = (uint8_t)((apArg1->WeaponData_uiFlags >> 0x14) & 1);
    }
    return playable == 0;
}
}   // namespace ns_TESObjectWEAP_GetPlayable

// @f4 0x1403599e0  shared/tesforms/objects/TESObjectWEAP.h:899
// An object with packed flags at +0x2a8.  src: reasoned name
struct Flags {
    char unknown000[0x2a8];
    uint32_t bits;

    uint32_t TESObjectWEAP_GetPreventUseInNormalCombat() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::TESObjectWEAP_GetPreventUseInNormalCombat() const
{
    return (bits >> 6) & 1;
}

// @f4 0x1403599f0  shared/tesforms/objects/TESObject.h:149
namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_GetPropertyBridge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_GetPropertyBridge

// @f4 0x140359a00  shared/tesforms/objects/BGSMod_Bridge.h:139
// The form type this object reports.
int BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyCount()
{
    return 0x5f;
}

// @f4 0x140359a10  shared/tesforms/objects/BGSMod_Bridge.h:178
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyDisplayName {
class TESBoundObject;
class TESObjectWEAP {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359a10
template <>
const char* Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyDisplayName

// @f4 0x140359a50  shared/tesforms/objects/BGSMod_Bridge.h:194
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pDisplayName[];
}

void* BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESObjectWEAP(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pDisplayName[offset];
}

// @f4 0x140359a70  shared/tesforms/objects/BGSMod_Bridge.h:206
namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectWEAP {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader
{
	float BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectWEAP(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader::BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectWEAP(uint32_t auiIndex) const
{
	return BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[auiIndex].GetFloat();
}
}   // namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectWEAP

// @f4 0x140359aa0  shared/tesforms/objects/BGSMod_Bridge.h:218
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_bHigherIsBad[];

uint8_t BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_bHigherIsBad[index].unknown000;
}

// @f4 0x140359ac0  shared/tesforms/objects/BGSMod_Bridge.h:148
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyIndex {
extern uint8_t BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pName[];

uint32_t BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyIndex(uint64_t self,int64_t apProperty)

{

  int stricmp;

  uint32_t index;

  int64_t *value3;

  index = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pName);

  do {

    if ((*value3 != 0) && (apProperty != 0)) {

      stricmp = _stricmp((const char*)(*value3), (const char*)(apProperty));

      if (stricmp == 0) {

        return index;

      }

    }

    index = index + 1;

    value3 = value3 + 6;

  } while (index < 0x5f);

  return 0xffffffff;

}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyIndex

// @f4 0x140359b30  shared/tesforms/objects/BGSMod_Bridge.h:167
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pName[];
}

void* BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA_0_pName[offset];
}

// @f4 0x140359b50  shared/tesforms/objects/BGSMod_Bridge.h:259
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyValue {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359b50
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& arData, Filter::Value& arDest) const
{
    return ReadProperty<&PropertyEntry::get>(BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[auiIndex], arData, arDest);
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_GetPropertyValue

// @f4 0x140359b80  shared/tesforms/objects/TESObjectWEAP.h:549
namespace ns_TESObjectWEAP_GetReloadSeconds {
struct InstanceData;
struct RangedData;
struct TESObjectWEAP;
struct Type3_230;

struct InstanceData
{
	char pad00[0x98];
	RangedData* pRangedData;
};

struct RangedData
{
	char pad00[0x18];
	float fReloadSeconds;
};

struct TESObjectWEAP
{
	char pad00[0x230];
	Type3_230* WeaponData_pRangedData;
    float GetReloadSeconds(InstanceData* apArg1);
};

struct Type3_230
{
	char pad00[0x18];
	float f18;
};

float TESObjectWEAP::GetReloadSeconds(InstanceData* apData)
{
	if (apData)
	{
	RangedData* p982 = apData->pRangedData;
	if (p982)
	{
	return p982->fReloadSeconds;
	}
	}
	Type3_230* p2302 = WeaponData_pRangedData;
	if (p2302)
	{
	return p2302->f18;
	}
	return 0.0f;
}
}   // namespace ns_TESObjectWEAP_GetReloadSeconds

// @f4 0x140359bb0  shared/tesforms/objects/TESObjectWEAP.h:428
namespace ns_TESObjectWEAP_GetReloadSpeed {
struct TESObjectWEAP {
    uint8_t unk00[0x25c];
    float WeaponData_fReloadSpeed;
};

struct InstanceData {
    uint8_t unk00[0xc4];
    float fReloadSpeed;
};

extern "C" float TESObjectWEAP_GetReloadSpeed(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr) {
        return apData->fReloadSpeed;
    }
    return self->WeaponData_fReloadSpeed;
}
}   // namespace ns_TESObjectWEAP_GetReloadSpeed

// @f4 0x140359bd0  shared/tesforms/objects/TESObjectWEAP.h:562
struct SpeedStats {
    uint8_t unk00[0x18];
    float value;
};

struct MovingActor {
    uint8_t unk00[0x98];
    SpeedStats* stats;
    uint8_t unka0[0x24];
    float scale;
};

struct MovementDefaults {
    float TESObjectWEAP_GetReloadTime(MovingActor* actor) const;

    uint8_t unk000[0x230];
    SpeedStats* stats;
    uint8_t unk238[0x24];
    float scale;
};

// The actor's (or the default) speed value divided by its scale.
float MovementDefaults::TESObjectWEAP_GetReloadTime(MovingActor* actor) const {
    float value = 0.0f;
    SpeedStats* source = (actor && actor->stats) ? actor->stats : stats;
    if (source) {
        value = source->value;
    }
    return value / (actor ? actor->scale : scale);
}

// @f4 0x140359c20  shared/tesforms/objects/TESObjectWEAP.h:721
struct InnerRecord {
    char pad00[0x28];
    uint32_t value;
};

struct OuterRecord {
    char pad00[0x230];
    InnerRecord* inner;
};

int TESObjectWEAP_GetRumblePattern(OuterRecord* self)
{
    InnerRecord* inner = self->inner;
    if (inner)
        return (int)inner->value;
    return 0;
}

// @f4 0x140359c40  game/misc/Main.h:293
extern int32_t Main_iSceneIsComplex;

// Reasoned: whether the global counter is nonzero.
bool Main_GetSceneIsComplex()
{
    return Main_iSceneIsComplex != 0;
}

// @f4 0x140359c50  bsmain/bspointerhandlemanager.h:427
struct RefBase {
    virtual ~RefBase();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    RefBase ref;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad;
    RefBase* objRef;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr {
    TargetObj* ptr;

    void Assign(TargetObj* p) {
        TargetObj* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle(const uint32_t* handle, SmartPtr& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        RefBase* r = entry->objRef;
        TargetObj* target = r ? reinterpret_cast<TargetObj*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}

// @f4 0x140359d90  shared/tesforms/objects/BGSMod_Bridge.h:229
struct WeaponPropertyBridge;
struct WeaponPropertyOperations
{
    std::aligned_storage<0x10, 8>::type baseOperations;
    const char* (*getEncodedName)(const WeaponPropertyBridge*);
};

struct WeaponPropertyBridge
{
    const WeaponPropertyOperations* operations;

    const char* BGSMod_Property_Bridge_GetViewablePropertyName_TESObjectWEAP() const;
};

const char* WeaponPropertyBridge::BGSMod_Property_Bridge_GetViewablePropertyName_TESObjectWEAP() const
{
    const char* name = operations->getEncodedName(this);
    switch (name[0])
    {
    case 'e':
    case 'p':
    case 'v':
        return name + 2;
    default:
        return name + 1;
    }
}

// @f4 0x140359dc0  shared/formcomponents/TESLeveledList.h:263
namespace ns_TESLeveledList_HasObject {
// src: PC_PDB_2019 0x140359dc0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

struct LEVELED_OBJECT
{
    TESForm* pForm;
    char pad08[0x10];
};

struct Lambda
{
    unsigned int& raiFormID;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        return apForm->formID != raiFormID ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class TESLeveledList
{
public:
    virtual ~TESLeveledList();
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);
    BSContainer::ForEachResult ForEachNonListFormRecursive(Lambda& arFunctor); // ForEachNonListFormRecursive<lambda>
    bool HasObject(unsigned int aiFormID);
    char pad08[0x10];
    LEVELED_OBJECT* pLeveledListA; // +0x18
    char pad20[0x09];
    unsigned char cNumLeveledList; // +0x29
};

bool TESLeveledList::HasObject(unsigned int aiFormID)
{
    Lambda kFunctor = { aiFormID };
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < cNumLeveledList && eResult == BSContainer::kContinue; ++i)
    {
        TESForm* pForm = pLeveledListA[i].pForm;
        if (pForm)
        {
            TESLeveledList* pList = GetFormAsLeveledList(pForm);
            if (pList)
                eResult = pList->ForEachNonListFormRecursive(kFunctor);
            else
                eResult = kFunctor(pLeveledListA[i].pForm);
        }
    }
    return eResult == BSContainer::kStop;
}
}   // namespace ns_TESLeveledList_HasObject

// @f4 0x140359ec0  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}

// @f4 0x140359f00  shared/tesforms/objects/TESObjectWEAP.cpp:206
namespace ns_WeaponUtils_InitializeArrays {
struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern uint8_t WeaponUtils_anonymous_namespace_InitializeArrays_bInitialized;
extern BSFixedString WeaponUtils_weaponToWeaponBoneName;
extern BSFixedString WeaponUtils_InitializeArrays_data;
extern BSFixedString WeaponUtils_InitializeArrays_data_2;
extern BSFixedString WeaponUtils_InitializeArrays_data_3;
extern BSFixedString WeaponUtils_InitializeArrays_data_4;
extern BSFixedString WeaponUtils_InitializeArrays_data_5;
extern BSFixedString WeaponUtils_InitializeArrays_data_6;
extern BSFixedString WeaponUtils_InitializeArrays_data_7;
extern BSFixedString WeaponUtils_InitializeArrays_data_8;
extern BSFixedString WeaponUtils_InitializeArrays_data_9;
extern BSFixedString WeaponUtils_InitializeArrays_data_10;
extern BSFixedString WeaponUtils_InitializeArrays_data_11;
extern BSFixedString FixedStrings_strWeapon;
extern BSFixedString FixedStrings_strSwordBone;
extern BSFixedString FixedStrings_strDaggerBone;
extern BSFixedString FixedStrings_strAxeBone;
extern BSFixedString FixedStrings_strMaceBone;
extern BSFixedString FixedStrings_strWeapBackBone;
extern BSFixedString FixedStrings_strBowBone;

extern BSFixedString WeaponUtils_InitializeArrays_data_12;

void BSFixedString_operator_assign(BSFixedString* dst, BSFixedString* src);
BSFixedString* BSFixedString_ctor(BSFixedString* out);
void BSFixedString_operator_assign_2(BSFixedString* dst, BSFixedString* src);

void WeaponUtils_InitializeArrays()
{
    if (!WeaponUtils_anonymous_namespace_InitializeArrays_bInitialized) {
        WeaponUtils_anonymous_namespace_InitializeArrays_bInitialized = 1;
        BSFixedString_operator_assign(&WeaponUtils_weaponToWeaponBoneName, &FixedStrings_strWeapon);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data, &FixedStrings_strSwordBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_2, &FixedStrings_strDaggerBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_3, &FixedStrings_strAxeBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_4, &FixedStrings_strMaceBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_5, &FixedStrings_strWeapBackBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_6, &FixedStrings_strWeapBackBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_7, &FixedStrings_strBowBone);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_8, &FixedStrings_strWeapon);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_9, &FixedStrings_strWeapon);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_10, &FixedStrings_strWeapon);
        BSFixedString_operator_assign(&WeaponUtils_InitializeArrays_data_11, &FixedStrings_strWeapon);
        void* storage[1];
        BSFixedString* temp = (BSFixedString*)storage;
        BSFixedString* value = BSFixedString_ctor(temp);
        BSFixedString_operator_assign_2(&WeaponUtils_InitializeArrays_data_12, value);
        temp->~BSFixedString();
    }
}
}   // namespace ns_WeaponUtils_InitializeArrays

// @f4 0x14035a0d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x14035a100  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_SubgraphIdentifier(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x14035a180  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_SubgraphIdentifier {
// A pooled 0x80-byte node.
struct PoolNode
{
    uint8_t unk00[0x30];
    PoolNode* next;   // 0x30
    uint8_t unk38[0x30];
    uint32_t count;   // 0x68
    uint8_t unk6c[0x14];
};

// Node pool: fresh nodes come from the block allocator, released ones are kept on a free list.
struct NodePool
{
    uint8_t unk00[0xc];
    uint32_t allocatedUnits;  // 0x0c
    uint8_t unk10[0x8];
    PoolNode* freeList;       // 0x18

    PoolNode* BSTBTreePolicy_NewNode_SubgraphIdentifier();
};

PoolNode* BSTObjectArenaScrapAlloc_Allocate(NodePool* pool, size_t size);

// Takes a node from the free list (or allocates one) and resets its link and count.
PoolNode* NodePool::BSTBTreePolicy_NewNode_SubgraphIdentifier()
{
    PoolNode* node = freeList;
    if (node)
    {
        freeList = node->next;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(PoolNode));
        allocatedUnits += 6;
    }
    node->next = 0;
    node->count = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_SubgraphIdentifier

// @f4 0x14035a1d0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MELEE_ATTACK_SPEED()
{
}

// @f4 0x14035a1e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_WeaponFiredEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_WeaponFiredEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_WeaponFiredEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_Notify

// @f4 0x14035a900  bscore/bstevent.h:131
namespace ns_BSTEventSource_WeaponFiredEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_WeaponFiredEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_RegisterSink

// @f4 0x14035aab0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14035ac10  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_MELEE_ATTACK_SPEED {
// BSTHashMapBase_RemoveAt_MELEE_ATTACK_SPEED: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_MELEE_ATTACK_SPEED(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_MELEE_ATTACK_SPEED(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_MELEE_ATTACK_SPEED

// @f4 0x14035ac70  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_MELEE_ATTACK_SPEED {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_MELEE_ATTACK_SPEED(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_MELEE_ATTACK_SPEED

// @f4 0x14035aca0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_MELEE_ATTACK_SPEED {
// BSTScatterTableBase_RemoveAtImpl_MELEE_ATTACK_SPEED: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_MELEE_ATTACK_SPEED(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_MELEE_ATTACK_SPEED(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MELEE_ATTACK_SPEED

// @f4 0x14035ad00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWeaponFiredEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14035add0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator

// @f4 0x14035af70  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    void* m0;
    uintptr_t m8;
};

extern "C" bool BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect(void*, void*, uint32_t*, void*, void*, void*, void*, unsigned char);
extern "C" void* SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, unsigned int);

bool BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(Object* apArg1, void* arKey, void* arValue)
{
    StackObj40 tmp;
    uint32_t tmp3;
    uint8_t tmp2;
    StackObj50 tmp4;

    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m30;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 6;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m30 = 0;
    }

    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&tmp);
    void* value6 = apArg1->m10;
    tmp4.m0 = &tmp2;
    tmp.m8 = 0;
    tmp3 = 0;
    tmp4.m8 = 1;

    bool result3 = BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect(apArg1, value6, &tmp3, &tmp, arKey, arValue, &tmp4, 1);

    if (tmp3 != 0)
    {
        Object4* value10;
        if (apArg1->m18 != 0)
        {
            void* value8 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m30;
            value10 = (Object4*)value8;
        }
        else
        {
            void* result4 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 6;
            value10 = (Object4*)result4;
        }
        value10->m68 = 1;
        value10->m30 = value6;
        value10->m0 = tmp.m0;
        value10->m38 = (void*)tmp.m8;
        apArg1->m10 = value10;
    }

    apArg1->m8 += tmp4.m8;
    return result3;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet

// @f4 0x14035b0a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableHeapAllocator

// @f4 0x14035b240  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint2ArrayScrap::SetSize(uint32_t aiNewSize)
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
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 8  /* sizeof(NiPoint2) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8  /* sizeof(NiPoint2) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_SetSize

// @f4 0x14035b330  bscore/bstbtree.h:883
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_SubgraphIdentifier(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}

// @f4 0x14035b3d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_WeaponFiredEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_WeaponFiredEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_UnregisterSink

// @f4 0x1429c6650  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectWEAP {
extern float DEG_1_TESObjectWEAP;
extern float real_41700000;
extern float DEG_15_TESObjectWEAP;

void init_DEG_15_TESObjectWEAP()
{
	DEG_15_TESObjectWEAP = real_41700000 * DEG_1_TESObjectWEAP;
}
}   // namespace ns_init_DEG_15_TESObjectWEAP

// @f4 0x1429c6670  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESObjectWEAP;
extern float DEG_1_TESObjectWEAP;

void init_DEG_1_TESObjectWEAP()
{
    DEG_1_TESObjectWEAP = DEG_TO_RAD_TESObjectWEAP;
}

// @f4 0x1429c6690  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectWEAP[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectWEAP()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectWEAP, 0);
}

// @f4 0x1429c66a0  shared/tesforms/objects/TESObjectWEAP.cpp:144
namespace ns_init_MeleeAttackSpeedMap {
void atexit_MeleeAttackSpeedMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MeleeAttackSpeedMap()
{
    atexit_atonexit(atexit_MeleeAttackSpeedMap);
}
}   // namespace ns_init_MeleeAttackSpeedMap

// @f4 0x1429c66b0  shared/tesforms/objects/TESObjectWEAP.cpp:171
namespace ns_init_WEAPON_PROJECTILE_NODE {
class BSFixedString;

extern BSFixedString WEAPON_PROJECTILE_NODE;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_WEAPON_PROJECTILE_NODE();
extern int atexit_atonexit(void (*cleanup)());

void init_WEAPON_PROJECTILE_NODE()
{
    BSFixedString_ctor_char(&WEAPON_PROJECTILE_NODE, "ProjectileNode");
    atexit_atonexit(atexit_WEAPON_PROJECTILE_NODE);
}
}   // namespace ns_init_WEAPON_PROJECTILE_NODE

// @f4 0x1429c66e0  shared/tesforms/objects/TESObjectWEAP.cpp:172
namespace ns_init_WEAPON_PROJECTILE_NODE_BACKUP {
class BSFixedString;

extern BSFixedString WEAPON_PROJECTILE_NODE_BACKUP;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_WEAPON_PROJECTILE_NODE_BACKUP();
extern int atexit_atonexit(void (*cleanup)());

void init_WEAPON_PROJECTILE_NODE_BACKUP()
{
    BSFixedString_ctor_char(&WEAPON_PROJECTILE_NODE_BACKUP, "##ProjectileNode");
    atexit_atonexit(atexit_WEAPON_PROJECTILE_NODE_BACKUP);
}
}   // namespace ns_init_WEAPON_PROJECTILE_NODE_BACKUP

// @f4 0x1429c6710  shared/tesforms/objects/TESObjectWEAP.cpp:174
extern unsigned char WEAPregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsWEAP();

void init_WEAPregister()
{
    RegisterComponentAccessFunction_ctor(WEAPregister, 0x2b, GetComponentsWEAP);
}

// @f4 0x1429c6730  shared/tesforms/objects/TESObjectWEAP.cpp:133
namespace ns_init_WeaponEquipSlot {
extern unsigned char WeaponEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WeaponEquipSlot();

void init_WeaponEquipSlot()
{
    BGSDefaultObject_ctor(WeaponEquipSlot, "Weapon Equip Slot", 0x7c, "Default Equip Slot for weapons");
    atexit_atonexit(atexit_WeaponEquipSlot);
}
}   // namespace ns_init_WeaponEquipSlot

// @f4 0x1429c6770  shared/tesforms/objects/TESObjectWEAP.cpp:257
namespace ns_init_WeaponUtils_WeaponFiredEventSource {
extern void *volatile WeaponUtils_WeaponFiredEventSource;
extern volatile uint32_t WeaponUtils_WeaponFiredEventSource_mLock_uiLockCount;
extern char WeaponUtils_WeaponFiredEventSource_pSinksA_pBuffer;
extern char WeaponUtils_WeaponFiredEventSource_pSinksA_iSize;
extern char WeaponUtils_WeaponFiredEventSource_pPendingRegistersA_pBuffer;
extern char WeaponUtils_WeaponFiredEventSource_pPendingRegistersA_iSize;
extern char WeaponUtils_WeaponFiredEventSource_pPendingUnregistersA_pBuffer;
extern char WeaponUtils_WeaponFiredEventSource_pPendingUnregistersA_iSize;
extern bool WeaponUtils_WeaponFiredEventSource_cNotifying;
extern char atexit_WeaponUtils_WeaponFiredEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_WeaponUtils_WeaponFiredEventSource() {
  WeaponUtils_WeaponFiredEventSource_mLock_uiLockCount = 0;
  (void)WeaponUtils_WeaponFiredEventSource;
  BSTArrayHeapAllocator_ctor(&WeaponUtils_WeaponFiredEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&WeaponUtils_WeaponFiredEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&WeaponUtils_WeaponFiredEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&WeaponUtils_WeaponFiredEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&WeaponUtils_WeaponFiredEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&WeaponUtils_WeaponFiredEventSource_pPendingUnregistersA_iSize);
  WeaponUtils_WeaponFiredEventSource_cNotifying = false;
  atexit_atonexit(&atexit_WeaponUtils_WeaponFiredEventSource);
}
}   // namespace ns_init_WeaponUtils_WeaponFiredEventSource

// @f4 0x1429c67f0  shared/tesforms/objects/TESObjectWEAP.cpp:136
extern unsigned char WeaponRequiresMods[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WeaponRequiresMods();

void init_WeaponRequiresMods()
{
    BGSDefaultObject_ctor(WeaponRequiresMods, "Weapon Requires Mods Keyword", 4, "Indicates the weapon requires mods to be functional");
    atexit_atonexit(atexit_WeaponRequiresMods);
}

// @f4 0x1429c6a30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectWEAP {
extern float fHk2BSScaleSC_TESObjectWEAP;
extern float fBS2HkScaleSC_TESObjectWEAP;

float init_bhkConvert_fBS2HkScaleSC_TESObjectWEAP()
{
    fBS2HkScaleSC_TESObjectWEAP = 1.0f / fHk2BSScaleSC_TESObjectWEAP;
    return 1.0f / fHk2BSScaleSC_TESObjectWEAP;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectWEAP

// @f4 0x1429c6f20  shared/tesforms/objects/TESObjectWEAP.cpp:640
namespace ns_init_fCombatSneakStaffMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fCombatSneakStaffMult;
void SettingDestructor_fCombatSneakStaffMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fCombatSneakStaffMult"
void InitGameSetting_fCombatSneakStaffMult()
{
    GameSettingCollection::Register(&fCombatSneakStaffMult, 1.0f);
    atexit_atonexit(SettingDestructor_fCombatSneakStaffMult);
}
}   // namespace ns_init_fCombatSneakStaffMult

// @f4 0x1429c6f90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectWEAP {
extern float DEG_15_TESObjectWEAP;
extern float fMaxAngleToConsiderForwardC_TESObjectWEAP;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectWEAP()
{
    fMaxAngleToConsiderForwardC_TESObjectWEAP = DEG_15_TESObjectWEAP;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectWEAP

// @f4 0x1429c6fb0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectWEAP {
extern float DEG_15_TESObjectWEAP;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectWEAP;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectWEAP()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectWEAP = DEG_15_TESObjectWEAP;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectWEAP

// @f4 0x1429c7040  shared/tesforms/objects/tesobjectweapbridge.cxx:594
namespace ns_init_WeaponProperties_fPropModScaleWeapcNumProjectiles {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapcNumProjectiles;
void SettingDestructor_fPropModScaleWeapcNumProjectiles();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapcNumProjectiles"
void InitGameSetting_fPropModScaleWeapcNumProjectiles()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapcNumProjectiles, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapcNumProjectiles);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapcNumProjectiles

// @f4 0x1429c70b0  shared/tesforms/objects/tesobjectweapbridge.cxx:544
namespace ns_init_WeaponProperties_fPropModScaleWeapeHitBehavior {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeHitBehavior;
void SettingDestructor_fPropModScaleWeapeHitBehavior();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapeHitBehavior"
void InitGameSetting_fPropModScaleWeapeHitBehavior()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeHitBehavior, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapeHitBehavior);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapeHitBehavior

// @f4 0x1429c7120  shared/tesforms/objects/tesobjectweapbridge.cxx:608
namespace ns_init_WeaponProperties_fPropModScaleWeapeSoundLevel {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeSoundLevel;
void SettingDestructor_fPropModScaleWeapeSoundLevel();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapeSoundLevel"
void InitGameSetting_fPropModScaleWeapeSoundLevel()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeSoundLevel, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapeSoundLevel);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapeSoundLevel

// @f4 0x1429c7200  shared/tesforms/objects/tesobjectweapbridge.cxx:548
namespace ns_init_WeaponProperties_fPropModScaleWeapeType {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeType;
void SettingDestructor_fPropModScaleWeapeType();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapeType"
void InitGameSetting_fPropModScaleWeapeType()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeType, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapeType);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapeType

// @f4 0x1429c7270  shared/tesforms/objects/tesobjectweapbridge.cxx:588
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelBaseStability {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelBaseStability;
void SettingDestructor_fPropModScaleWeapfAimModelBaseStability();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelBaseStability"
void InitGameSetting_fPropModScaleWeapfAimModelBaseStability()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelBaseStability

// @f4 0x1429c72e0  shared/tesforms/objects/tesobjectweapbridge.cxx:576
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;
void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec"
void InitGameSetting_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec

// @f4 0x1429c7350  shared/tesforms/objects/tesobjectweapbridge.cxx:575
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;
void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot"
void InitGameSetting_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot

// @f4 0x1429c73c0  shared/tesforms/objects/tesobjectweapbridge.cxx:587
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier

// @f4 0x1429c7430  shared/tesforms/objects/tesobjectweapbridge.cxx:578
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier

// @f4 0x1429c74a0  shared/tesforms/objects/tesobjectweapbridge.cxx:574
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;
void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees"
void InitGameSetting_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees

// @f4 0x1429c7580  shared/tesforms/objects/tesobjectweapbridge.cxx:585
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg

// @f4 0x1429c75f0  shared/tesforms/objects/tesobjectweapbridge.cxx:586
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg

// @f4 0x1429c7660  shared/tesforms/objects/tesobjectweapbridge.cxx:580
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult

// @f4 0x1429c76d0  shared/tesforms/objects/tesobjectweapbridge.cxx:579
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce

// @f4 0x1429c7740  shared/tesforms/objects/tesobjectweapbridge.cxx:583
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilHipMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult

// @f4 0x1429c77b0  shared/tesforms/objects/tesobjectweapbridge.cxx:581
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot

// @f4 0x1429c7820  shared/tesforms/objects/tesobjectweapbridge.cxx:582
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot

// @f4 0x1429c7890  shared/tesforms/objects/tesobjectweapbridge.cxx:613
namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackActionPointCost {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackActionPointCost;
void SettingDestructor_fPropModScaleWeapfAttackActionPointCost();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackActionPointCost"
void InitGameSetting_fPropModScaleWeapfAttackActionPointCost()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackActionPointCost

// @f4 0x1429c7900  shared/tesforms/objects/tesobjectweapbridge.cxx:539
namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackDelaySec {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackDelaySec;
void SettingDestructor_fPropModScaleWeapfAttackDelaySec();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackDelaySec"
void InitGameSetting_fPropModScaleWeapfAttackDelaySec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackDelaySec, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackDelaySec

// @f4 0x1429c7970  shared/tesforms/objects/tesobjectweapbridge.cxx:612
namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackSeconds;
void SettingDestructor_fPropModScaleWeapfAttackSeconds();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackSeconds"
void InitGameSetting_fPropModScaleWeapfAttackSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackSeconds, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfAttackSeconds);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAttackSeconds

// @f4 0x1429c79e0  shared/tesforms/objects/tesobjectweapbridge.cxx:619
namespace ns_init_WeaponProperties_fPropModScaleWeapfColorRemappingIndex {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfColorRemappingIndex;
void SettingDestructor_fPropModScaleWeapfColorRemappingIndex();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfColorRemappingIndex"
void InitGameSetting_fPropModScaleWeapfColorRemappingIndex()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfColorRemappingIndex

// @f4 0x1429c7a50  shared/tesforms/objects/tesobjectweapbridge.cxx:543
namespace ns_init_WeaponProperties_fPropModScaleWeapfCriticalChargeBonus {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;
void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalChargeBonus"
void InitGameSetting_fPropModScaleWeapfCriticalChargeBonus()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfCriticalChargeBonus

// @f4 0x1429c7ac0  shared/tesforms/objects/tesobjectweapbridge.cxx:547
namespace ns_init_WeaponProperties_fPropModScaleWeapfCriticalDamageMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalDamageMult;
void SettingDestructor_fPropModScaleWeapfCriticalDamageMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalDamageMult"
void InitGameSetting_fPropModScaleWeapfCriticalDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfCriticalDamageMult

// @f4 0x1429c7ba0  shared/tesforms/objects/tesobjectweapbridge.cxx:590
namespace ns_init_WeaponProperties_fPropModScaleWeapfFOVMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFOVMult;
void SettingDestructor_fPropModScaleWeapfFOVMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFOVMult"
void InitGameSetting_fPropModScaleWeapfFOVMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFOVMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfFOVMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfFOVMult

// @f4 0x1429c7c10  shared/tesforms/objects/tesobjectweapbridge.cxx:592
namespace ns_init_WeaponProperties_fPropModScaleWeapfFireSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFireSeconds;
void SettingDestructor_fPropModScaleWeapfFireSeconds();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFireSeconds"
void InitGameSetting_fPropModScaleWeapfFireSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFireSeconds, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfFireSeconds);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfFireSeconds

// @f4 0x1429c7c80  shared/tesforms/objects/tesobjectweapbridge.cxx:614
namespace ns_init_WeaponProperties_fPropModScaleWeapfFullPowerSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFullPowerSeconds;
void SettingDestructor_fPropModScaleWeapfFullPowerSeconds();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFullPowerSeconds"
void InitGameSetting_fPropModScaleWeapfFullPowerSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfFullPowerSeconds

// @f4 0x1429c7cf0  shared/tesforms/objects/tesobjectweapbridge.cxx:538
namespace ns_init_WeaponProperties_fPropModScaleWeapfMaxRange {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMaxRange;
void SettingDestructor_fPropModScaleWeapfMaxRange();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMaxRange"
void InitGameSetting_fPropModScaleWeapfMaxRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMaxRange, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfMaxRange);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfMaxRange

// @f4 0x1429c7d60  shared/tesforms/objects/tesobjectweapbridge.cxx:615
namespace ns_init_WeaponProperties_fPropModScaleWeapfMinPowerPerShot {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinPowerPerShot;
void SettingDestructor_fPropModScaleWeapfMinPowerPerShot();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinPowerPerShot"
void InitGameSetting_fPropModScaleWeapfMinPowerPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfMinPowerPerShot

// @f4 0x1429c7dd0  shared/tesforms/objects/tesobjectweapbridge.cxx:537
namespace ns_init_WeaponProperties_fPropModScaleWeapfMinRange {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinRange;
void SettingDestructor_fPropModScaleWeapfMinRange();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinRange"
void InitGameSetting_fPropModScaleWeapfMinRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinRange, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfMinRange);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfMinRange

// @f4 0x1429c7e40  shared/tesforms/objects/tesobjectweapbridge.cxx:541
namespace ns_init_WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;
void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult"
void InitGameSetting_fPropModScaleWeapfOutOfRangeDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult

// @f4 0x1429c7eb0  shared/tesforms/objects/tesobjectweapbridge.cxx:536
namespace ns_init_WeaponProperties_fPropModScaleWeapfReach {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReach;
void SettingDestructor_fPropModScaleWeapfReach();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReach"
void InitGameSetting_fPropModScaleWeapfReach()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReach, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfReach);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfReach

// @f4 0x1429c7f20  shared/tesforms/objects/tesobjectweapbridge.cxx:535
namespace ns_init_WeaponProperties_fPropModScaleWeapfReloadSpeed {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReloadSpeed;
void SettingDestructor_fPropModScaleWeapfReloadSpeed();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReloadSpeed"
void InitGameSetting_fPropModScaleWeapfReloadSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReloadSpeed, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfReloadSpeed);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfReloadSpeed

// @f4 0x1429c8000  shared/tesforms/objects/tesobjectweapbridge.cxx:593
namespace ns_init_WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;
void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds"
void InitGameSetting_fPropModScaleWeapfSightedTransitionSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds

// @f4 0x1429c8070  shared/tesforms/objects/tesobjectweapbridge.cxx:610
namespace ns_init_WeaponProperties_fPropModScaleWeapfSoundLevelMult {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSoundLevelMult;
void SettingDestructor_fPropModScaleWeapfSoundLevelMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSoundLevelMult"
void InitGameSetting_fPropModScaleWeapfSoundLevelMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSoundLevelMult, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfSoundLevelMult

// @f4 0x1429c80e0  shared/tesforms/objects/tesobjectweapbridge.cxx:534
namespace ns_init_WeaponProperties_fPropModScaleWeapfSpeed {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSpeed;
void SettingDestructor_fPropModScaleWeapfSpeed();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSpeed"
void InitGameSetting_fPropModScaleWeapfSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSpeed, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfSpeed);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfSpeed

// @f4 0x1429c8150  shared/tesforms/objects/tesobjectweapbridge.cxx:571
namespace ns_init_WeaponProperties_fPropModScaleWeapfWeight {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfWeight;
void SettingDestructor_fPropModScaleWeapfWeight();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapfWeight"
void InitGameSetting_fPropModScaleWeapfWeight()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfWeight, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapfWeight);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfWeight

// @f4 0x1429c81c0  shared/tesforms/objects/tesobjectweapbridge.cxx:604
namespace ns_init_WeaponProperties_fPropModScaleWeappAmmo {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAmmo;
void SettingDestructor_fPropModScaleWeappAmmo();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappAmmo"
void InitGameSetting_fPropModScaleWeappAmmo()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAmmo, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappAmmo);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappAmmo

// @f4 0x1429c8230  shared/tesforms/objects/tesobjectweapbridge.cxx:598
namespace ns_init_WeaponProperties_fPropModScaleWeappAttackFailSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackFailSound;
void SettingDestructor_fPropModScaleWeappAttackFailSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackFailSound"
void InitGameSetting_fPropModScaleWeappAttackFailSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackFailSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappAttackFailSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappAttackFailSound

// @f4 0x1429c82a0  shared/tesforms/objects/tesobjectweapbridge.cxx:597
namespace ns_init_WeaponProperties_fPropModScaleWeappAttackLoop {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackLoop;
void SettingDestructor_fPropModScaleWeappAttackLoop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackLoop"
void InitGameSetting_fPropModScaleWeappAttackLoop()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackLoop, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappAttackLoop);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappAttackLoop

// @f4 0x1429c8310  shared/tesforms/objects/tesobjectweapbridge.cxx:596
namespace ns_init_WeaponProperties_fPropModScaleWeappAttackSound2D {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound2D;
void SettingDestructor_fPropModScaleWeappAttackSound2D();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound2D"
void InitGameSetting_fPropModScaleWeappAttackSound2D()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound2D, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappAttackSound2D);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappAttackSound2D

// @f4 0x1429c8380  shared/tesforms/objects/tesobjectweapbridge.cxx:595
namespace ns_init_WeaponProperties_fPropModScaleWeappAttackSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound;
void SettingDestructor_fPropModScaleWeappAttackSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound"
void InitGameSetting_fPropModScaleWeappAttackSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappAttackSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappAttackSound

// @f4 0x1429c83f0  shared/tesforms/objects/tesobjectweapbridge.cxx:607
namespace ns_init_WeaponProperties_fPropModScaleWeappEffect {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEffect;
void SettingDestructor_fPropModScaleWeappEffect();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappEffect"
void InitGameSetting_fPropModScaleWeappEffect()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEffect, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappEffect);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappEffect

// @f4 0x1429c8460  shared/tesforms/objects/tesobjectweapbridge.cxx:606
namespace ns_init_WeaponProperties_fPropModScaleWeappEquipSlot {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSlot;
void SettingDestructor_fPropModScaleWeappEquipSlot();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSlot"
void InitGameSetting_fPropModScaleWeappEquipSlot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSlot, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappEquipSlot);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappEquipSlot

// @f4 0x1429c84d0  shared/tesforms/objects/tesobjectweapbridge.cxx:600
namespace ns_init_WeaponProperties_fPropModScaleWeappEquipSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSound;
void SettingDestructor_fPropModScaleWeappEquipSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSound"
void InitGameSetting_fPropModScaleWeappEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappEquipSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappEquipSound

// @f4 0x1429c8540  shared/tesforms/objects/tesobjectweapbridge.cxx:602
namespace ns_init_WeaponProperties_fPropModScaleWeappFastEquipSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappFastEquipSound;
void SettingDestructor_fPropModScaleWeappFastEquipSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappFastEquipSound"
void InitGameSetting_fPropModScaleWeappFastEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappFastEquipSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappFastEquipSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappFastEquipSound

// @f4 0x1429c85b0  shared/tesforms/objects/tesobjectweapbridge.cxx:599
namespace ns_init_WeaponProperties_fPropModScaleWeappIdleSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappIdleSound;
void SettingDestructor_fPropModScaleWeappIdleSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappIdleSound"
void InitGameSetting_fPropModScaleWeappIdleSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappIdleSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappIdleSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappIdleSound

// @f4 0x1429c8620  shared/tesforms/objects/tesobjectweapbridge.cxx:603
namespace ns_init_WeaponProperties_fPropModScaleWeappImpactDataSet {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappImpactDataSet;
void SettingDestructor_fPropModScaleWeappImpactDataSet();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappImpactDataSet"
void InitGameSetting_fPropModScaleWeappImpactDataSet()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappImpactDataSet, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappImpactDataSet);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappImpactDataSet

// @f4 0x1429c8700  shared/tesforms/objects/tesobjectweapbridge.cxx:601
namespace ns_init_WeaponProperties_fPropModScaleWeappUnEquipSound {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappUnEquipSound;
void SettingDestructor_fPropModScaleWeappUnEquipSound();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeappUnEquipSound"
void InitGameSetting_fPropModScaleWeappUnEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappUnEquipSound, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeappUnEquipSound);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappUnEquipSound

// @f4 0x1429c8770  shared/tesforms/objects/tesobjectweapbridge.cxx:577
namespace ns_init_WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;
void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs"
void InitGameSetting_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs

// @f4 0x1429c87e0  shared/tesforms/objects/tesobjectweapbridge.cxx:584
namespace ns_init_WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;
void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway"
void InitGameSetting_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway

// @f4 0x1429c88c0  shared/tesforms/objects/tesobjectweapbridge.cxx:546
namespace ns_init_WeaponProperties_fPropModScaleWeapusAmmoCapacity {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAmmoCapacity;
void SettingDestructor_fPropModScaleWeapusAmmoCapacity();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAmmoCapacity"
void InitGameSetting_fPropModScaleWeapusAmmoCapacity()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAmmoCapacity, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapusAmmoCapacity

// @f4 0x1429c8930  shared/tesforms/objects/tesobjectweapbridge.cxx:569
namespace ns_init_WeaponProperties_fPropModScaleWeapusAttackDamage {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAttackDamage;
void SettingDestructor_fPropModScaleWeapusAttackDamage();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAttackDamage"
void InitGameSetting_fPropModScaleWeapusAttackDamage()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAttackDamage, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapusAttackDamage);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapusAttackDamage

// @f4 0x1429c89a0  shared/tesforms/objects/tesobjectweapbridge.cxx:545
namespace ns_init_WeaponProperties_fPropModScaleWeapusRank {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusRank;
void SettingDestructor_fPropModScaleWeapusRank();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPropModScaleWeapusRank"
void InitGameSetting_fPropModScaleWeapusRank()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusRank, 1.0f);
    atexit_atonexit(SettingDestructor_fPropModScaleWeapusRank);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapusRank

// @f4 0x1429c8a10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectWEAP {
extern float DEG_1_TESObjectWEAP;
extern float fSmallAngleS_TESObjectWEAP;

void init_Movement_Constants_fSmallAngleS_TESObjectWEAP()
{
    fSmallAngleS_TESObjectWEAP = DEG_1_TESObjectWEAP;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectWEAP

// @f4 0x1429c8a30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectWEAP {
extern float DEG_1_TESObjectWEAP;
extern float fSmallAngleSpeedS_TESObjectWEAP;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectWEAP()
{
    fSmallAngleSpeedS_TESObjectWEAP = DEG_1_TESObjectWEAP;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectWEAP

// @f4 0x1429c8ba0  shared/tesforms/objects/TESObjectWEAP.cpp:2209
namespace ns_init_fStaggerDaggerAR {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fStaggerDaggerAR;
void SettingDestructor_fStaggerDaggerAR();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fStaggerDaggerAR"
void InitGameSetting_fStaggerDaggerAR()
{
    GameSettingCollection::Register(&fStaggerDaggerAR, 5.0f);
    atexit_atonexit(SettingDestructor_fStaggerDaggerAR);
}
}   // namespace ns_init_fStaggerDaggerAR

// @f4 0x1429c8c10  shared/tesforms/objects/tesobjectweapbridge.cxx:609
namespace ns_init_WeaponProperties_sPropModNameWeapEnchantment {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapEnchantment[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapEnchantment();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapEnchantment; registers the game setting and its exit handler.
int RegisterSPropModNameWeapEnchantment() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapEnchantment);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapEnchantment);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapEnchantment

// @f4 0x1429c8c70  shared/tesforms/objects/tesobjectweapbridge.cxx:611
namespace ns_init_WeaponProperties_sPropModNameWeapcAccuracyBonus {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcAccuracyBonus[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapcAccuracyBonus();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapcAccuracyBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcAccuracyBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapcAccuracyBonus);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapcAccuracyBonus);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapcAccuracyBonus

// @f4 0x1429c8cd0  shared/tesforms/objects/tesobjectweapbridge.cxx:594
namespace ns_init_WeaponProperties_sPropModNameWeapcNumProjectiles {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcNumProjectiles[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapcNumProjectiles();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapcNumProjectiles; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcNumProjectiles() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapcNumProjectiles);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapcNumProjectiles);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapcNumProjectiles

// @f4 0x1429c8d30  shared/tesforms/objects/tesobjectweapbridge.cxx:544
namespace ns_init_WeaponProperties_sPropModNameWeapeHitBehavior {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeHitBehavior[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapeHitBehavior();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapeHitBehavior; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeHitBehavior() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapeHitBehavior);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapeHitBehavior);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapeHitBehavior

// @f4 0x1429c8d90  shared/tesforms/objects/tesobjectweapbridge.cxx:608
namespace ns_init_WeaponProperties_sPropModNameWeapeSoundLevel {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeSoundLevel[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapeSoundLevel();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapeSoundLevel; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeSoundLevel() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapeSoundLevel);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapeSoundLevel);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapeSoundLevel

// @f4 0x1429c8df0  shared/tesforms/objects/tesobjectweapbridge.cxx:618
namespace ns_init_WeaponProperties_sPropModNameWeapeStaggerValue {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeStaggerValue[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapeStaggerValue();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapeStaggerValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeStaggerValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapeStaggerValue);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapeStaggerValue);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapeStaggerValue

// @f4 0x1429c8e50  shared/tesforms/objects/tesobjectweapbridge.cxx:548
namespace ns_init_WeaponProperties_sPropModNameWeapeType {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeType[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapeType();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapeType; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeType() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapeType);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapeType);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapeType

// @f4 0x1429c8eb0  shared/tesforms/objects/tesobjectweapbridge.cxx:588
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelBaseStability {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelBaseStability[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelBaseStability();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelBaseStability; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelBaseStability() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelBaseStability);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelBaseStability

// @f4 0x1429c8f10  shared/tesforms/objects/tesobjectweapbridge.cxx:576
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelConeDecreasePerSec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeDecreasePerSec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec

// @f4 0x1429c8f70  shared/tesforms/objects/tesobjectweapbridge.cxx:575
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIncreasePerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIncreasePerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot

// @f4 0x1429c8fd0  shared/tesforms/objects/tesobjectweapbridge.cxx:587
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIronSightsMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIronSightsMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier

// @f4 0x1429c9030  shared/tesforms/objects/tesobjectweapbridge.cxx:578
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelConeSneakMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeSneakMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier

// @f4 0x1429c9090  shared/tesforms/objects/tesobjectweapbridge.cxx:574
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelMaxConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMaxConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees

// @f4 0x1429c90f0  shared/tesforms/objects/tesobjectweapbridge.cxx:573
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelMinConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMinConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees

// @f4 0x1429c9150  shared/tesforms/objects/tesobjectweapbridge.cxx:585
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg

// @f4 0x1429c91b0  shared/tesforms/objects/tesobjectweapbridge.cxx:586
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcRotateDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcRotateDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg

// @f4 0x1429c9210  shared/tesforms/objects/tesobjectweapbridge.cxx:580
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSightsMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSightsMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult

// @f4 0x1429c9270  shared/tesforms/objects/tesobjectweapbridge.cxx:579
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSpringForce; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSpringForce() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce

// @f4 0x1429c92d0  shared/tesforms/objects/tesobjectweapbridge.cxx:583
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilHipMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilHipMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult

// @f4 0x1429c9330  shared/tesforms/objects/tesobjectweapbridge.cxx:581
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMaxDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMaxDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot

// @f4 0x1429c9390  shared/tesforms/objects/tesobjectweapbridge.cxx:582
namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMinDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMinDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot

// @f4 0x1429c93f0  shared/tesforms/objects/tesobjectweapbridge.cxx:613
namespace ns_init_WeaponProperties_sPropModNameWeapfAttackActionPointCost {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_GameSettingCollection_pCollection;
extern Registration WeaponProperties_sPropModNameWeapfAttackActionPointCost;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAttackActionPointCost();
void atexit_atonexit(void (*cleanup)());

void init_WeaponProperties_sPropModNameWeapfAttackActionPointCost()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
    etMemContextS = previousContext;
    atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAttackActionPointCost

// @f4 0x1429c9450  shared/tesforms/objects/tesobjectweapbridge.cxx:539
namespace ns_init_WeaponProperties_sPropModNameWeapfAttackDelaySec {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackDelaySec[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAttackDelaySec();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAttackDelaySec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackDelaySec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackDelaySec);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAttackDelaySec);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAttackDelaySec

// @f4 0x1429c94b0  shared/tesforms/objects/tesobjectweapbridge.cxx:612
namespace ns_init_WeaponProperties_sPropModNameWeapfAttackSeconds {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackSeconds[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfAttackSeconds();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfAttackSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackSeconds);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfAttackSeconds);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfAttackSeconds

// @f4 0x1429c9510  shared/tesforms/objects/tesobjectweapbridge.cxx:619
namespace ns_init_WeaponProperties_sPropModNameWeapfColorRemappingIndex {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfColorRemappingIndex[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfColorRemappingIndex();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfColorRemappingIndex; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfColorRemappingIndex() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfColorRemappingIndex);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfColorRemappingIndex

// @f4 0x1429c9570  shared/tesforms/objects/tesobjectweapbridge.cxx:543
namespace ns_init_WeaponProperties_sPropModNameWeapfCriticalChargeBonus {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalChargeBonus[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfCriticalChargeBonus();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfCriticalChargeBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalChargeBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfCriticalChargeBonus

// @f4 0x1429c95d0  shared/tesforms/objects/tesobjectweapbridge.cxx:547
namespace ns_init_WeaponProperties_sPropModNameWeapfCriticalDamageMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalDamageMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfCriticalDamageMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfCriticalDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalDamageMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfCriticalDamageMult

// @f4 0x1429c9630  shared/tesforms/objects/tesobjectweapbridge.cxx:540
namespace ns_init_WeaponProperties_sPropModNameWeapfDamageToWeaponMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfDamageToWeaponMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfDamageToWeaponMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfDamageToWeaponMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfDamageToWeaponMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfDamageToWeaponMult

// @f4 0x1429c9690  shared/tesforms/objects/tesobjectweapbridge.cxx:590
namespace ns_init_WeaponProperties_sPropModNameWeapfFOVMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFOVMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfFOVMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfFOVMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFOVMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfFOVMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfFOVMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfFOVMult

// @f4 0x1429c96f0  shared/tesforms/objects/tesobjectweapbridge.cxx:592
namespace ns_init_WeaponProperties_sPropModNameWeapfFireSeconds {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFireSeconds[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfFireSeconds();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfFireSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFireSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfFireSeconds);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfFireSeconds);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfFireSeconds

// @f4 0x1429c9750  shared/tesforms/objects/tesobjectweapbridge.cxx:614
namespace ns_init_WeaponProperties_sPropModNameWeapfFullPowerSeconds {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFullPowerSeconds[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfFullPowerSeconds();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfFullPowerSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFullPowerSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfFullPowerSeconds);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfFullPowerSeconds

// @f4 0x1429c97b0  shared/tesforms/objects/tesobjectweapbridge.cxx:538
namespace ns_init_WeaponProperties_sPropModNameWeapfMaxRange {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMaxRange[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfMaxRange();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfMaxRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMaxRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfMaxRange);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfMaxRange);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfMaxRange

// @f4 0x1429c9810  shared/tesforms/objects/tesobjectweapbridge.cxx:615
namespace ns_init_WeaponProperties_sPropModNameWeapfMinPowerPerShot {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinPowerPerShot[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfMinPowerPerShot();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfMinPowerPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinPowerPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfMinPowerPerShot);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfMinPowerPerShot

// @f4 0x1429c9870  shared/tesforms/objects/tesobjectweapbridge.cxx:537
namespace ns_init_WeaponProperties_sPropModNameWeapfMinRange {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinRange[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfMinRange();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfMinRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfMinRange);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfMinRange);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfMinRange

// @f4 0x1429c98d0  shared/tesforms/objects/tesobjectweapbridge.cxx:541
namespace ns_init_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfOutOfRangeDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfOutOfRangeDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult

// @f4 0x1429c9930  shared/tesforms/objects/tesobjectweapbridge.cxx:536
namespace ns_init_WeaponProperties_sPropModNameWeapfReach {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReach[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfReach();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfReach; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReach() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfReach);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfReach);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfReach

// @f4 0x1429c9990  shared/tesforms/objects/tesobjectweapbridge.cxx:535
namespace ns_init_WeaponProperties_sPropModNameWeapfReloadSpeed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReloadSpeed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfReloadSpeed();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfReloadSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReloadSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfReloadSpeed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfReloadSpeed);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfReloadSpeed

// @f4 0x1429c99f0  shared/tesforms/objects/tesobjectweapbridge.cxx:542
namespace ns_init_WeaponProperties_sPropModNameWeapfSecondaryDamage {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting WeaponProperties_sPropModNameWeapfSecondaryDamage;   // GameSetting "sPropModNameWeapfSecondaryDamage"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_WeaponProperties_sPropModNameWeapfSecondaryDamage();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sPropModNameWeapfSecondaryDamage": registers it with the GameSettingCollection.
// src: STRING "sPropModNameWeapfSecondaryDamage" (the key of the setting at WeaponProperties_sPropModNameWeapfSecondaryDamage)
void InitGameSetting_sPropModNameWeapfSecondaryDamage()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfSecondaryDamage);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfSecondaryDamage

// @f4 0x1429c9a50  shared/tesforms/objects/tesobjectweapbridge.cxx:593
namespace ns_init_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSightedTransitionSeconds[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfSightedTransitionSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSightedTransitionSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds

// @f4 0x1429c9ab0  shared/tesforms/objects/tesobjectweapbridge.cxx:610
namespace ns_init_WeaponProperties_sPropModNameWeapfSoundLevelMult {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSoundLevelMult[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfSoundLevelMult();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfSoundLevelMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSoundLevelMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfSoundLevelMult);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfSoundLevelMult);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfSoundLevelMult

// @f4 0x1429c9b10  shared/tesforms/objects/tesobjectweapbridge.cxx:534
namespace ns_init_WeaponProperties_sPropModNameWeapfSpeed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSpeed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfSpeed();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfSpeed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfSpeed);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfSpeed

// @f4 0x1429c9b70  shared/tesforms/objects/tesobjectweapbridge.cxx:571
namespace ns_init_WeaponProperties_sPropModNameWeapfWeight {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfWeight[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapfWeight();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapfWeight; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfWeight() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapfWeight);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapfWeight);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapfWeight

// @f4 0x1429c9bd0  shared/tesforms/objects/tesobjectweapbridge.cxx:604
namespace ns_init_WeaponProperties_sPropModNameWeappAmmo {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAmmo[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappAmmo();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappAmmo; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAmmo() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappAmmo);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappAmmo);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappAmmo

// @f4 0x1429c9c30  shared/tesforms/objects/tesobjectweapbridge.cxx:598
namespace ns_init_WeaponProperties_sPropModNameWeappAttackFailSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackFailSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappAttackFailSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappAttackFailSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackFailSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappAttackFailSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappAttackFailSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappAttackFailSound

// @f4 0x1429c9c90  shared/tesforms/objects/tesobjectweapbridge.cxx:597
namespace ns_init_WeaponProperties_sPropModNameWeappAttackLoop {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackLoop[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappAttackLoop();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappAttackLoop; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackLoop() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappAttackLoop);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappAttackLoop);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappAttackLoop

// @f4 0x1429c9cf0  shared/tesforms/objects/tesobjectweapbridge.cxx:596
namespace ns_init_WeaponProperties_sPropModNameWeappAttackSound2D {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound2D[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappAttackSound2D();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappAttackSound2D; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound2D() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound2D);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappAttackSound2D);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappAttackSound2D

// @f4 0x1429c9d50  shared/tesforms/objects/tesobjectweapbridge.cxx:595
namespace ns_init_WeaponProperties_sPropModNameWeappAttackSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappAttackSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappAttackSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappAttackSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappAttackSound

// @f4 0x1429c9db0  shared/tesforms/objects/tesobjectweapbridge.cxx:607
namespace ns_init_WeaponProperties_sPropModNameWeappEffect {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEffect[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappEffect();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappEffect; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEffect() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappEffect);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappEffect);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappEffect

// @f4 0x1429c9e10  shared/tesforms/objects/tesobjectweapbridge.cxx:606
namespace ns_init_WeaponProperties_sPropModNameWeappEquipSlot {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSlot[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappEquipSlot();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappEquipSlot; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSlot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSlot);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappEquipSlot);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappEquipSlot

// @f4 0x1429c9e70  shared/tesforms/objects/tesobjectweapbridge.cxx:600
namespace ns_init_WeaponProperties_sPropModNameWeappEquipSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappEquipSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappEquipSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappEquipSound

// @f4 0x1429c9ed0  shared/tesforms/objects/tesobjectweapbridge.cxx:602
namespace ns_init_WeaponProperties_sPropModNameWeappFastEquipSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappFastEquipSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappFastEquipSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappFastEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappFastEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappFastEquipSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappFastEquipSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappFastEquipSound

// @f4 0x1429c9f30  shared/tesforms/objects/tesobjectweapbridge.cxx:599
namespace ns_init_WeaponProperties_sPropModNameWeappIdleSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappIdleSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappIdleSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappIdleSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappIdleSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappIdleSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappIdleSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappIdleSound

// @f4 0x1429c9f90  shared/tesforms/objects/tesobjectweapbridge.cxx:603
namespace ns_init_WeaponProperties_sPropModNameWeappImpactDataSet {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappImpactDataSet[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappImpactDataSet();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappImpactDataSet; registers the game setting and its exit handler.
int RegisterSPropModNameWeappImpactDataSet() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappImpactDataSet);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappImpactDataSet);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappImpactDataSet

// @f4 0x1429c9ff0  shared/tesforms/objects/tesobjectweapbridge.cxx:605
namespace ns_init_WeaponProperties_sPropModNameWeappNPCAddAmmoList {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappNPCAddAmmoList[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappNPCAddAmmoList();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappNPCAddAmmoList; registers the game setting and its exit handler.
int RegisterSPropModNameWeappNPCAddAmmoList() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappNPCAddAmmoList);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappNPCAddAmmoList

// @f4 0x1429ca050  shared/tesforms/objects/tesobjectweapbridge.cxx:601
namespace ns_init_WeaponProperties_sPropModNameWeappUnEquipSound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappUnEquipSound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeappUnEquipSound();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeappUnEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappUnEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeappUnEquipSound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeappUnEquipSound);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeappUnEquipSound

// @f4 0x1429ca0b0  shared/tesforms/objects/tesobjectweapbridge.cxx:577
namespace ns_init_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapuAimModelConeDecreaseDelayMs; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelConeDecreaseDelayMs() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs

// @f4 0x1429ca110  shared/tesforms/objects/tesobjectweapbridge.cxx:584
namespace ns_init_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapuAimModelRecoilShotsForRunaway; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelRecoilShotsForRunaway() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway

// @f4 0x1429ca170  shared/tesforms/objects/tesobjectweapbridge.cxx:570
namespace ns_init_WeaponProperties_sPropModNameWeapuiValue {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuiValue[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapuiValue();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapuiValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuiValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapuiValue);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapuiValue);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapuiValue

// @f4 0x1429ca1d0  shared/tesforms/objects/tesobjectweapbridge.cxx:546
namespace ns_init_WeaponProperties_sPropModNameWeapusAmmoCapacity {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAmmoCapacity[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapusAmmoCapacity();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapusAmmoCapacity; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAmmoCapacity() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapusAmmoCapacity);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapusAmmoCapacity);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapusAmmoCapacity

// @f4 0x1429ca230  shared/tesforms/objects/tesobjectweapbridge.cxx:569
namespace ns_init_WeaponProperties_sPropModNameWeapusAttackDamage {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAttackDamage[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapusAttackDamage();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapusAttackDamage; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAttackDamage() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapusAttackDamage);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapusAttackDamage);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapusAttackDamage

// @f4 0x1429ca290  shared/tesforms/objects/tesobjectweapbridge.cxx:545
namespace ns_init_WeaponProperties_sPropModNameWeapusRank {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusRank[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_sPropModNameWeapusRank();
int atexit_atonexit(void (*callback)());

// src: string sPropModNameWeapusRank; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusRank() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(WeaponProperties_sPropModNameWeapusRank);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_WeaponProperties_sPropModNameWeapusRank);
}
}   // namespace ns_init_WeaponProperties_sPropModNameWeapusRank

// @f4 0x1429ca2f0  shared/tesforms/objects/TESObjectWEAP.cpp:170
namespace ns_init_sWeaponFactory {
extern unsigned char ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable[];
extern unsigned char WeaponBridgeInstance[];
extern void* sWeaponFactory;
extern void* sWeaponFactory_pBridge;
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sWeaponFactory();

void init_sWeaponFactory()
{
    IFormFactory_RegisterFormFactory(0x2b, &sWeaponFactory);
    sWeaponFactory = ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable;
    sWeaponFactory_pBridge = WeaponBridgeInstance;
    atexit_atonexit(atexit_sWeaponFactory);
}
}   // namespace ns_init_sWeaponFactory

// @f4 0x1429ca330  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESObjectWEAP;
extern "C" float vBS2HkScaleSC_TESObjectWEAP;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectWEAP;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectWEAP;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectWEAP()
{
    float v = fBS2HkScaleSC_TESObjectWEAP;
    vBS2HkScaleSC_TESObjectWEAP = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectWEAP = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectWEAP = v;
}

// @f4 0x1429ca360  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectWEAP {
extern "C" float fHk2BSScaleSC_TESObjectWEAP;
extern "C" float vHk2BSScaleSC_TESObjectWEAP;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectWEAP;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectWEAP;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectWEAP()
{
    float v = fHk2BSScaleSC_TESObjectWEAP;
    vHk2BSScaleSC_TESObjectWEAP = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectWEAP = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectWEAP = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectWEAP

// @f4 0x1429ca390  shared/tesforms/objects/TESObjectWEAP.cpp:203
namespace ns_init_WeaponUtils_weaponToWeaponBoneName {
extern unsigned char WeaponUtils_weaponToWeaponBoneName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_WeaponUtils_weaponToWeaponBoneName();

void init_WeaponUtils_weaponToWeaponBoneName()
{
    void* cur = WeaponUtils_weaponToWeaponBoneName;
    int cur2 = 0xc;
    do
    {
        BSFixedString_ctor(cur);
        cur = (uint8_t*)cur + 0x8;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_atonexit(atexit_WeaponUtils_weaponToWeaponBoneName);
}
}   // namespace ns_init_WeaponUtils_weaponToWeaponBoneName

// @f4 0x142b65650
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

// @f4 0x142b656f0
namespace ns_atexit_MeleeAttackSpeedMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MeleeAttackSpeedMap_at_8;
void BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED(void *object);

void atexit_MeleeAttackSpeedMap() { BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED(&MeleeAttackSpeedMap_at_8); }
}   // namespace ns_atexit_MeleeAttackSpeedMap

// @f4 0x142b65700
namespace ns_atexit_WEAPON_PROJECTILE_NODE {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WEAPON_PROJECTILE_NODE;
void BSFixedString_dtor(void *object);

void atexit_WEAPON_PROJECTILE_NODE() { BSFixedString_dtor(&WEAPON_PROJECTILE_NODE); }
}   // namespace ns_atexit_WEAPON_PROJECTILE_NODE

// @f4 0x142b65710
namespace ns_atexit_WEAPON_PROJECTILE_NODE_BACKUP {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WEAPON_PROJECTILE_NODE_BACKUP;
void BSFixedString_dtor(void *object);

void atexit_WEAPON_PROJECTILE_NODE_BACKUP() { BSFixedString_dtor(&WEAPON_PROJECTILE_NODE_BACKUP); }
}   // namespace ns_atexit_WEAPON_PROJECTILE_NODE_BACKUP

// @f4 0x142b65720
namespace ns_atexit_WeaponEquipSlot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_WeaponEquipSlot() { BGSDefaultObject_dtor(&WeaponEquipSlot); }
}   // namespace ns_atexit_WeaponEquipSlot

// @f4 0x142b65730
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponUtils_WeaponFiredEventSource;
void BSTEventSource_WeaponFiredEvent_dtor(void *object);

void atexit_WeaponUtils_WeaponFiredEventSource() { BSTEventSource_WeaponFiredEvent_dtor(&WeaponUtils_WeaponFiredEventSource); }

// @f4 0x142b65740
namespace ns_atexit_WeaponRequiresMods {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponRequiresMods;
void BGSDefaultObject_dtor(void *object);

void atexit_WeaponRequiresMods() { BGSDefaultObject_dtor(&WeaponRequiresMods); }
}   // namespace ns_atexit_WeaponRequiresMods

// @f4 0x142b65850
namespace ns_atexit_f3PArrowTiltUpAngle {
// vftable of SettingT<INISettingCollection>  // src: PDB 1.10.155
extern const unsigned char SettingT_INISettingCollection_vftable[];
// the f3PArrowTiltUpAngle INI setting object  // src: PDB 1.10.155
extern unsigned __int64 f3PArrowTiltUpAngle;
// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern unsigned __int64 SettingT_INISettingCollection_pCollection;

extern void SettingT_INISettingCollection_InitCollection();         // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(void *);   // Setting::~Setting

// A settings entry; only the slots the destructor calls are named.
struct Setting
{
	virtual void Unk_00();                  // 0x00
	virtual void IsPrefSetting();                  // 0x08
	virtual void Remove(Setting *setting);  // 0x10
};

// atexit destructor for f3PArrowTiltUpAngle: restores the base vftable, drops the
// setting from the INI collection and runs the base destructor.
void atexit_f3PArrowTiltUpAngle()
{
	*(const void **)&f3PArrowTiltUpAngle = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	((Setting *)SettingT_INISettingCollection_pCollection)->Remove((Setting *)&f3PArrowTiltUpAngle);
	Setting_dtor(&f3PArrowTiltUpAngle);
}
}   // namespace ns_atexit_f3PArrowTiltUpAngle

// @f4 0x142b65b50
namespace ns_atexit_fCombatSneakStaffMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fCombatSneakStaffMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fCombatSneakStaffMult;

void SettingDestructor_fCombatSneakStaffMult()
{
    fCombatSneakStaffMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fCombatSneakStaffMult);

    Setting_dtor(&fCombatSneakStaffMult);
}
}   // namespace ns_atexit_fCombatSneakStaffMult

// @f4 0x142b65b90
namespace ns_atexit_WeaponProperties_fPropModScaleWeapcAccuracyBonus {
struct GameSetting
{
    const void* vtable;
};

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting WeaponProperties_fPropModScaleWeapcAccuracyBonus;
extern GameSettings* SettingT_GameSettingCollection_pCollection;
extern const void* SettingT_GameSettingCollection_vftable;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_WeaponProperties_fPropModScaleWeapcAccuracyBonus()
{
    WeaponProperties_fPropModScaleWeapcAccuracyBonus.vtable = &SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
    return Setting_dtor(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapcAccuracyBonus

// @f4 0x142b65bd0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapcNumProjectiles {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapcNumProjectiles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapcNumProjectiles;

void SettingDestructor_fPropModScaleWeapcNumProjectiles()
{
    WeaponProperties_fPropModScaleWeapcNumProjectiles = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcNumProjectiles);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapcNumProjectiles);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapcNumProjectiles

// @f4 0x142b65c10
namespace ns_atexit_WeaponProperties_fPropModScaleWeapeHitBehavior {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeHitBehavior;

void SettingDestructor_fPropModScaleWeapeHitBehavior()
{
    WeaponProperties_fPropModScaleWeapeHitBehavior = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeHitBehavior);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapeHitBehavior

// @f4 0x142b65c50
namespace ns_atexit_WeaponProperties_fPropModScaleWeapeSoundLevel {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeSoundLevel;

void SettingDestructor_fPropModScaleWeapeSoundLevel()
{
    WeaponProperties_fPropModScaleWeapeSoundLevel = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeSoundLevel);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapeSoundLevel

// @f4 0x142b65c90
namespace ns_atexit_WeaponProperties_fPropModScaleWeapeStaggerValue {

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_GameSettingCollection_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapeStaggerValue;

// At-exit destructor of a game setting.
void atexit_WeaponProperties_fPropModScaleWeapeStaggerValue()
{
    WeaponProperties_fPropModScaleWeapeStaggerValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapeStaggerValue

// @f4 0x142b65cd0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapeType {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeType;

void SettingDestructor_fPropModScaleWeapeType()
{
    WeaponProperties_fPropModScaleWeapeType = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeType);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeType);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapeType

// @f4 0x142b65d10
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelBaseStability {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelBaseStability;

void SettingDestructor_fPropModScaleWeapfAimModelBaseStability()
{
    WeaponProperties_fPropModScaleWeapfAimModelBaseStability = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelBaseStability

// @f4 0x142b65d50
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;

void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec

// @f4 0x142b65d90
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;

void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot

// @f4 0x142b65dd0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier

// @f4 0x142b65e10
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier

// @f4 0x142b65e50
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;

void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees

// @f4 0x142b65e90
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees

// @f4 0x142b65ed0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg

// @f4 0x142b65f10
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg

// @f4 0x142b65f50
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult

// @f4 0x142b65f90
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce

// @f4 0x142b65fd0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult

// @f4 0x142b66010
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot

// @f4 0x142b66050
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot

// @f4 0x142b66090
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackActionPointCost {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackActionPointCost;

void SettingDestructor_fPropModScaleWeapfAttackActionPointCost()
{
    WeaponProperties_fPropModScaleWeapfAttackActionPointCost = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackActionPointCost

// @f4 0x142b660d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackDelaySec {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackDelaySec;

void SettingDestructor_fPropModScaleWeapfAttackDelaySec()
{
    WeaponProperties_fPropModScaleWeapfAttackDelaySec = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackDelaySec

// @f4 0x142b66110
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackSeconds;

void SettingDestructor_fPropModScaleWeapfAttackSeconds()
{
    WeaponProperties_fPropModScaleWeapfAttackSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackSeconds);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfAttackSeconds

// @f4 0x142b66150
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfColorRemappingIndex {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfColorRemappingIndex;

void SettingDestructor_fPropModScaleWeapfColorRemappingIndex()
{
    WeaponProperties_fPropModScaleWeapfColorRemappingIndex = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfColorRemappingIndex

// @f4 0x142b66190
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfCriticalChargeBonus {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;

void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus()
{
    WeaponProperties_fPropModScaleWeapfCriticalChargeBonus = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfCriticalChargeBonus

// @f4 0x142b661d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfCriticalDamageMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalDamageMult;

void SettingDestructor_fPropModScaleWeapfCriticalDamageMult()
{
    WeaponProperties_fPropModScaleWeapfCriticalDamageMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfCriticalDamageMult

// @f4 0x142b66210
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult()
{
    WeaponProperties_fPropModScaleWeapfDamageToWeaponMult.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult

// @f4 0x142b66250
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFOVMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFOVMult;

void SettingDestructor_fPropModScaleWeapfFOVMult()
{
    WeaponProperties_fPropModScaleWeapfFOVMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFOVMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFOVMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFOVMult

// @f4 0x142b66290
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFireSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFireSeconds;

void SettingDestructor_fPropModScaleWeapfFireSeconds()
{
    WeaponProperties_fPropModScaleWeapfFireSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFireSeconds);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFireSeconds

// @f4 0x142b662d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFullPowerSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFullPowerSeconds;

void SettingDestructor_fPropModScaleWeapfFullPowerSeconds()
{
    WeaponProperties_fPropModScaleWeapfFullPowerSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfFullPowerSeconds

// @f4 0x142b66310
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMaxRange {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMaxRange;

void SettingDestructor_fPropModScaleWeapfMaxRange()
{
    WeaponProperties_fPropModScaleWeapfMaxRange = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMaxRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMaxRange);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMaxRange

// @f4 0x142b66350
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMinPowerPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinPowerPerShot;

void SettingDestructor_fPropModScaleWeapfMinPowerPerShot()
{
    WeaponProperties_fPropModScaleWeapfMinPowerPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMinPowerPerShot

// @f4 0x142b66390
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMinRange {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinRange;

void SettingDestructor_fPropModScaleWeapfMinRange()
{
    WeaponProperties_fPropModScaleWeapfMinRange = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinRange);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfMinRange

// @f4 0x142b663d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;

void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult()
{
    WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult

// @f4 0x142b66410
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfReach {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReach;

void SettingDestructor_fPropModScaleWeapfReach()
{
    WeaponProperties_fPropModScaleWeapfReach = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReach);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReach);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfReach

// @f4 0x142b66450
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfReloadSpeed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReloadSpeed;

void SettingDestructor_fPropModScaleWeapfReloadSpeed()
{
    WeaponProperties_fPropModScaleWeapfReloadSpeed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReloadSpeed);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfReloadSpeed

// @f4 0x142b66490
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSecondaryDamage {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfSecondaryDamage;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_fPropModScaleWeapfSecondaryDamage()
{
    WeaponProperties_fPropModScaleWeapfSecondaryDamage.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSecondaryDamage

// @f4 0x142b664d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;

void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds()
{
    WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds

// @f4 0x142b66510
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSoundLevelMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSoundLevelMult;

void SettingDestructor_fPropModScaleWeapfSoundLevelMult()
{
    WeaponProperties_fPropModScaleWeapfSoundLevelMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSoundLevelMult

// @f4 0x142b66550
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSpeed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSpeed;

void SettingDestructor_fPropModScaleWeapfSpeed()
{
    WeaponProperties_fPropModScaleWeapfSpeed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSpeed);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfSpeed

// @f4 0x142b66590
namespace ns_atexit_WeaponProperties_fPropModScaleWeapfWeight {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfWeight;

void SettingDestructor_fPropModScaleWeapfWeight()
{
    WeaponProperties_fPropModScaleWeapfWeight = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfWeight);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfWeight);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapfWeight

// @f4 0x142b665d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeappAmmo {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappAmmo" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAmmo;

void SettingDestructor_fPropModScaleWeappAmmo()
{
    WeaponProperties_fPropModScaleWeappAmmo = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAmmo);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAmmo);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappAmmo

// @f4 0x142b66610
namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackFailSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappAttackFailSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackFailSound;

void SettingDestructor_fPropModScaleWeappAttackFailSound()
{
    WeaponProperties_fPropModScaleWeappAttackFailSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackFailSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackFailSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackFailSound

// @f4 0x142b66650
namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackLoop {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappAttackLoop" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackLoop;

void SettingDestructor_fPropModScaleWeappAttackLoop()
{
    WeaponProperties_fPropModScaleWeappAttackLoop = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackLoop);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackLoop);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackLoop

// @f4 0x142b66690
namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackSound2D {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappAttackSound2D" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound2D;

void SettingDestructor_fPropModScaleWeappAttackSound2D()
{
    WeaponProperties_fPropModScaleWeappAttackSound2D = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound2D);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound2D);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackSound2D

// @f4 0x142b666d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound;

void SettingDestructor_fPropModScaleWeappAttackSound()
{
    WeaponProperties_fPropModScaleWeappAttackSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappAttackSound

// @f4 0x142b66710
namespace ns_atexit_WeaponProperties_fPropModScaleWeappEffect {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEffect;

void SettingDestructor_fPropModScaleWeappEffect()
{
    WeaponProperties_fPropModScaleWeappEffect = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEffect);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEffect);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappEffect

// @f4 0x142b66750
namespace ns_atexit_WeaponProperties_fPropModScaleWeappEquipSlot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSlot;

void SettingDestructor_fPropModScaleWeappEquipSlot()
{
    WeaponProperties_fPropModScaleWeappEquipSlot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSlot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSlot);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappEquipSlot

// @f4 0x142b66790
namespace ns_atexit_WeaponProperties_fPropModScaleWeappEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSound;

void SettingDestructor_fPropModScaleWeappEquipSound()
{
    WeaponProperties_fPropModScaleWeappEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappEquipSound

// @f4 0x142b667d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeappFastEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappFastEquipSound;

void SettingDestructor_fPropModScaleWeappFastEquipSound()
{
    WeaponProperties_fPropModScaleWeappFastEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappFastEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappFastEquipSound

// @f4 0x142b66810
namespace ns_atexit_WeaponProperties_fPropModScaleWeappIdleSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappIdleSound;

void SettingDestructor_fPropModScaleWeappIdleSound()
{
    WeaponProperties_fPropModScaleWeappIdleSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappIdleSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappIdleSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappIdleSound

// @f4 0x142b66850
namespace ns_atexit_WeaponProperties_fPropModScaleWeappImpactDataSet {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappImpactDataSet;

void SettingDestructor_fPropModScaleWeappImpactDataSet()
{
    WeaponProperties_fPropModScaleWeappImpactDataSet = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappImpactDataSet);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappImpactDataSet

// @f4 0x142b66890
namespace ns_atexit_WeaponProperties_fPropModScaleWeappNPCAddAmmoList {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeappNPCAddAmmoList;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_fPropModScaleWeappNPCAddAmmoList()
{
    WeaponProperties_fPropModScaleWeappNPCAddAmmoList.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
    Setting_dtor(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappNPCAddAmmoList

// @f4 0x142b668d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeappUnEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappUnEquipSound;

void SettingDestructor_fPropModScaleWeappUnEquipSound()
{
    WeaponProperties_fPropModScaleWeappUnEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappUnEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeappUnEquipSound

// @f4 0x142b66910
namespace ns_atexit_WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs

// @f4 0x142b66950
namespace ns_atexit_WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway

// @f4 0x142b66990
namespace ns_atexit_WeaponProperties_fPropModScaleWeapuiValue {

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_GameSettingCollection_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapuiValue;

// At-exit destructor of a game setting.
void atexit_WeaponProperties_fPropModScaleWeapuiValue()
{
    WeaponProperties_fPropModScaleWeapuiValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapuiValue

// @f4 0x142b669d0
namespace ns_atexit_WeaponProperties_fPropModScaleWeapusAmmoCapacity {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAmmoCapacity;

void SettingDestructor_fPropModScaleWeapusAmmoCapacity()
{
    WeaponProperties_fPropModScaleWeapusAmmoCapacity = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapusAmmoCapacity

// @f4 0x142b66a10
namespace ns_atexit_WeaponProperties_fPropModScaleWeapusAttackDamage {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAttackDamage;

void SettingDestructor_fPropModScaleWeapusAttackDamage()
{
    WeaponProperties_fPropModScaleWeapusAttackDamage = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAttackDamage);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapusAttackDamage

// @f4 0x142b66a50
namespace ns_atexit_WeaponProperties_fPropModScaleWeapusRank {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPropModScaleWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusRank;

void SettingDestructor_fPropModScaleWeapusRank()
{
    WeaponProperties_fPropModScaleWeapusRank = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusRank);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusRank);
}
}   // namespace ns_atexit_WeaponProperties_fPropModScaleWeapusRank

// @f4 0x142b66b50
namespace ns_atexit_fStaggerDaggerAR {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fStaggerDaggerAR" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fStaggerDaggerAR;

void SettingDestructor_fStaggerDaggerAR()
{
    fStaggerDaggerAR = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fStaggerDaggerAR);

    Setting_dtor(&fStaggerDaggerAR);
}
}   // namespace ns_atexit_fStaggerDaggerAR

// @f4 0x142b66b90
namespace ns_atexit_WeaponProperties_sPropModNameWeapEnchantment {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapEnchantment" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapEnchantment;

void SettingDestructor_sPropModNameWeapEnchantment()
{
    WeaponProperties_sPropModNameWeapEnchantment = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapEnchantment);

    Setting_dtor(&WeaponProperties_sPropModNameWeapEnchantment);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapEnchantment

// @f4 0x142b66bd0
namespace ns_atexit_WeaponProperties_sPropModNameWeapcAccuracyBonus {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapcAccuracyBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapcAccuracyBonus;

void SettingDestructor_sPropModNameWeapcAccuracyBonus()
{
    WeaponProperties_sPropModNameWeapcAccuracyBonus = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapcAccuracyBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapcAccuracyBonus);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapcAccuracyBonus

// @f4 0x142b66c10
namespace ns_atexit_WeaponProperties_sPropModNameWeapcNumProjectiles {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapcNumProjectiles;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeapcNumProjectiles()
{
    WeaponProperties_sPropModNameWeapcNumProjectiles.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapcNumProjectiles);
    Setting_dtor(&WeaponProperties_sPropModNameWeapcNumProjectiles);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapcNumProjectiles

// @f4 0x142b66c50
namespace ns_atexit_WeaponProperties_sPropModNameWeapeHitBehavior {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeHitBehavior;

void SettingDestructor_sPropModNameWeapeHitBehavior()
{
    WeaponProperties_sPropModNameWeapeHitBehavior = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeHitBehavior);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapeHitBehavior

// @f4 0x142b66c90
namespace ns_atexit_WeaponProperties_sPropModNameWeapeSoundLevel {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeSoundLevel;

void SettingDestructor_sPropModNameWeapeSoundLevel()
{
    WeaponProperties_sPropModNameWeapeSoundLevel = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeSoundLevel);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapeSoundLevel

// @f4 0x142b66cd0
namespace ns_atexit_WeaponProperties_sPropModNameWeapeStaggerValue {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapeStaggerValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeStaggerValue;

void SettingDestructor_sPropModNameWeapeStaggerValue()
{
    WeaponProperties_sPropModNameWeapeStaggerValue = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapeStaggerValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeStaggerValue);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapeStaggerValue

// @f4 0x142b66d10
namespace ns_atexit_WeaponProperties_sPropModNameWeapeType {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeType;

void SettingDestructor_sPropModNameWeapeType()
{
    WeaponProperties_sPropModNameWeapeType = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapeType);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeType);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapeType

// @f4 0x142b66d50
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelBaseStability {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelBaseStability;

void SettingDestructor_sPropModNameWeapfAimModelBaseStability()
{
    WeaponProperties_sPropModNameWeapfAimModelBaseStability = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelBaseStability

// @f4 0x142b66d90
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec;

void SettingDestructor_sPropModNameWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec

// @f4 0x142b66dd0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot;

void SettingDestructor_sPropModNameWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot

// @f4 0x142b66e10
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier

// @f4 0x142b66e50
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier

// @f4 0x142b66e90
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees

// @f4 0x142b66ed0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelMinConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMinConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees

// @f4 0x142b66f10
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg

// @f4 0x142b66f50
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg

// @f4 0x142b66f90
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult

// @f4 0x142b66fd0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce

// @f4 0x142b67010
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilHipMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult

// @f4 0x142b67050
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot

// @f4 0x142b67090
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot

// @f4 0x142b670d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackActionPointCost {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackActionPointCost;

void SettingDestructor_sPropModNameWeapfAttackActionPointCost()
{
    WeaponProperties_sPropModNameWeapfAttackActionPointCost = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackActionPointCost

// @f4 0x142b67110
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackDelaySec {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackDelaySec;

void SettingDestructor_sPropModNameWeapfAttackDelaySec()
{
    WeaponProperties_sPropModNameWeapfAttackDelaySec = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackDelaySec);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackDelaySec

// @f4 0x142b67150
namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackSeconds;

void SettingDestructor_sPropModNameWeapfAttackSeconds()
{
    WeaponProperties_sPropModNameWeapfAttackSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackSeconds);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfAttackSeconds

// @f4 0x142b67190
namespace ns_atexit_WeaponProperties_sPropModNameWeapfColorRemappingIndex {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfColorRemappingIndex;

void SettingDestructor_sPropModNameWeapfColorRemappingIndex()
{
    WeaponProperties_sPropModNameWeapfColorRemappingIndex = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfColorRemappingIndex

// @f4 0x142b671d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfCriticalChargeBonus {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalChargeBonus;

void SettingDestructor_sPropModNameWeapfCriticalChargeBonus()
{
    WeaponProperties_sPropModNameWeapfCriticalChargeBonus = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfCriticalChargeBonus

// @f4 0x142b67210
namespace ns_atexit_WeaponProperties_sPropModNameWeapfCriticalDamageMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalDamageMult;

void SettingDestructor_sPropModNameWeapfCriticalDamageMult()
{
    WeaponProperties_sPropModNameWeapfCriticalDamageMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfCriticalDamageMult

// @f4 0x142b67250
namespace ns_atexit_WeaponProperties_sPropModNameWeapfDamageToWeaponMult {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeapfDamageToWeaponMult()
{
    WeaponProperties_sPropModNameWeapfDamageToWeaponMult.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfDamageToWeaponMult

// @f4 0x142b67290
namespace ns_atexit_WeaponProperties_sPropModNameWeapfFOVMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFOVMult;

void SettingDestructor_sPropModNameWeapfFOVMult()
{
    WeaponProperties_sPropModNameWeapfFOVMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFOVMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFOVMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfFOVMult

// @f4 0x142b672d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfFireSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFireSeconds;

void SettingDestructor_sPropModNameWeapfFireSeconds()
{
    WeaponProperties_sPropModNameWeapfFireSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFireSeconds);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfFireSeconds

// @f4 0x142b67310
namespace ns_atexit_WeaponProperties_sPropModNameWeapfFullPowerSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFullPowerSeconds;

void SettingDestructor_sPropModNameWeapfFullPowerSeconds()
{
    WeaponProperties_sPropModNameWeapfFullPowerSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfFullPowerSeconds

// @f4 0x142b67350
namespace ns_atexit_WeaponProperties_sPropModNameWeapfMaxRange {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMaxRange;

void SettingDestructor_sPropModNameWeapfMaxRange()
{
    WeaponProperties_sPropModNameWeapfMaxRange = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMaxRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMaxRange);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfMaxRange

// @f4 0x142b67390
namespace ns_atexit_WeaponProperties_sPropModNameWeapfMinPowerPerShot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinPowerPerShot;

void SettingDestructor_sPropModNameWeapfMinPowerPerShot()
{
    WeaponProperties_sPropModNameWeapfMinPowerPerShot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfMinPowerPerShot

// @f4 0x142b673d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfMinRange {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinRange;

void SettingDestructor_sPropModNameWeapfMinRange()
{
    WeaponProperties_sPropModNameWeapfMinRange = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinRange);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfMinRange

// @f4 0x142b67410
namespace ns_atexit_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult;

void SettingDestructor_sPropModNameWeapfOutOfRangeDamageMult()
{
    WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult

// @f4 0x142b67450
namespace ns_atexit_WeaponProperties_sPropModNameWeapfReach {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReach;

void SettingDestructor_sPropModNameWeapfReach()
{
    WeaponProperties_sPropModNameWeapfReach = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReach);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReach);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfReach

// @f4 0x142b67490
namespace ns_atexit_WeaponProperties_sPropModNameWeapfReloadSpeed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReloadSpeed;

void SettingDestructor_sPropModNameWeapfReloadSpeed()
{
    WeaponProperties_sPropModNameWeapfReloadSpeed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReloadSpeed);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfReloadSpeed

// @f4 0x142b674d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfSecondaryDamage {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfSecondaryDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSecondaryDamage;

void SettingDestructor_sPropModNameWeapfSecondaryDamage()
{
    WeaponProperties_sPropModNameWeapfSecondaryDamage = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSecondaryDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfSecondaryDamage

// @f4 0x142b67510
namespace ns_atexit_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSightedTransitionSeconds;

void SettingDestructor_sPropModNameWeapfSightedTransitionSeconds()
{
    WeaponProperties_sPropModNameWeapfSightedTransitionSeconds = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfSightedTransitionSeconds

// @f4 0x142b67550
namespace ns_atexit_WeaponProperties_sPropModNameWeapfSoundLevelMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSoundLevelMult;

void SettingDestructor_sPropModNameWeapfSoundLevelMult()
{
    WeaponProperties_sPropModNameWeapfSoundLevelMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSoundLevelMult);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfSoundLevelMult

// @f4 0x142b67590
namespace ns_atexit_WeaponProperties_sPropModNameWeapfSpeed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSpeed;

void SettingDestructor_sPropModNameWeapfSpeed()
{
    WeaponProperties_sPropModNameWeapfSpeed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSpeed);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfSpeed

// @f4 0x142b675d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapfWeight {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfWeight;

void SettingDestructor_sPropModNameWeapfWeight()
{
    WeaponProperties_sPropModNameWeapfWeight = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapfWeight);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfWeight);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapfWeight

// @f4 0x142b67610
namespace ns_atexit_WeaponProperties_sPropModNameWeappAmmo {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAmmo;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeappAmmo()
{
    WeaponProperties_sPropModNameWeappAmmo.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappAmmo);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAmmo);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappAmmo

// @f4 0x142b67650
namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackFailSound {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackFailSound;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeappAttackFailSound()
{
    WeaponProperties_sPropModNameWeappAttackFailSound.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackFailSound);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackFailSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackFailSound

// @f4 0x142b67690
namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackLoop {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackLoop;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeappAttackLoop()
{
    WeaponProperties_sPropModNameWeappAttackLoop.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackLoop);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackLoop);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackLoop

// @f4 0x142b676d0
namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackSound2D {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackSound2D;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_WeaponProperties_sPropModNameWeappAttackSound2D()
{
    WeaponProperties_sPropModNameWeappAttackSound2D.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound2D);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound2D);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackSound2D

// @f4 0x142b67710
namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappAttackSound;

void SettingDestructor_sPropModNameWeappAttackSound()
{
    WeaponProperties_sPropModNameWeappAttackSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappAttackSound

// @f4 0x142b67750
namespace ns_atexit_WeaponProperties_sPropModNameWeappEffect {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEffect;

void SettingDestructor_sPropModNameWeappEffect()
{
    WeaponProperties_sPropModNameWeappEffect = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappEffect);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEffect);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappEffect

// @f4 0x142b67790
namespace ns_atexit_WeaponProperties_sPropModNameWeappEquipSlot {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSlot;

void SettingDestructor_sPropModNameWeappEquipSlot()
{
    WeaponProperties_sPropModNameWeappEquipSlot = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSlot);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSlot);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappEquipSlot

// @f4 0x142b677d0
namespace ns_atexit_WeaponProperties_sPropModNameWeappEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSound;

void SettingDestructor_sPropModNameWeappEquipSound()
{
    WeaponProperties_sPropModNameWeappEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappEquipSound

// @f4 0x142b67810
namespace ns_atexit_WeaponProperties_sPropModNameWeappFastEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappFastEquipSound;

void SettingDestructor_sPropModNameWeappFastEquipSound()
{
    WeaponProperties_sPropModNameWeappFastEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappFastEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappFastEquipSound

// @f4 0x142b67850
namespace ns_atexit_WeaponProperties_sPropModNameWeappIdleSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappIdleSound;

void SettingDestructor_sPropModNameWeappIdleSound()
{
    WeaponProperties_sPropModNameWeappIdleSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappIdleSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappIdleSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappIdleSound

// @f4 0x142b67890
namespace ns_atexit_WeaponProperties_sPropModNameWeappImpactDataSet {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappImpactDataSet;

void SettingDestructor_sPropModNameWeappImpactDataSet()
{
    WeaponProperties_sPropModNameWeappImpactDataSet = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_sPropModNameWeappImpactDataSet);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappImpactDataSet

// @f4 0x142b678d0
namespace ns_atexit_WeaponProperties_sPropModNameWeappNPCAddAmmoList {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappNPCAddAmmoList" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappNPCAddAmmoList;

void SettingDestructor_sPropModNameWeappNPCAddAmmoList()
{
    WeaponProperties_sPropModNameWeappNPCAddAmmoList = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);

    Setting_dtor(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappNPCAddAmmoList

// @f4 0x142b67910
namespace ns_atexit_WeaponProperties_sPropModNameWeappUnEquipSound {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappUnEquipSound;

void SettingDestructor_sPropModNameWeappUnEquipSound()
{
    WeaponProperties_sPropModNameWeappUnEquipSound = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappUnEquipSound);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeappUnEquipSound

// @f4 0x142b67950
namespace ns_atexit_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_sPropModNameWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs

// @f4 0x142b67990
namespace ns_atexit_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_sPropModNameWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway

// @f4 0x142b679d0
namespace ns_atexit_WeaponProperties_sPropModNameWeapuiValue {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapuiValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuiValue;

void SettingDestructor_sPropModNameWeapuiValue()
{
    WeaponProperties_sPropModNameWeapuiValue = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapuiValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuiValue);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapuiValue

// @f4 0x142b67a10
namespace ns_atexit_WeaponProperties_sPropModNameWeapusAmmoCapacity {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAmmoCapacity;

void SettingDestructor_sPropModNameWeapusAmmoCapacity()
{
    WeaponProperties_sPropModNameWeapusAmmoCapacity = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAmmoCapacity);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapusAmmoCapacity

// @f4 0x142b67a50
namespace ns_atexit_WeaponProperties_sPropModNameWeapusAttackDamage {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAttackDamage;

void SettingDestructor_sPropModNameWeapusAttackDamage()
{
    WeaponProperties_sPropModNameWeapusAttackDamage = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAttackDamage);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapusAttackDamage

// @f4 0x142b67a90
namespace ns_atexit_WeaponProperties_sPropModNameWeapusRank {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPropModNameWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusRank;

void SettingDestructor_sPropModNameWeapusRank()
{
    WeaponProperties_sPropModNameWeapusRank = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&WeaponProperties_sPropModNameWeapusRank);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusRank);
}
}   // namespace ns_atexit_WeaponProperties_sPropModNameWeapusRank

// @f4 0x142b67b00
namespace ns_atexit_TESObjectWEAP_EjectShellCasing_strCasingConnect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCasingConnect;
void BSFixedString_dtor(void *object);

void atexit_TESObjectWEAP_EjectShellCasing_strCasingConnect() { BSFixedString_dtor(&strCasingConnect); }
}   // namespace ns_atexit_TESObjectWEAP_EjectShellCasing_strCasingConnect

// @f4 0x142b67b10
namespace ns_atexit_WeaponUtils_weaponToWeaponBoneName {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t atexit_WeaponUtils_weaponToWeaponBoneName_data;

extern "C" void atexit_WeaponUtils_weaponToWeaponBoneName()
{
    uint8_t* p = &atexit_WeaponUtils_weaponToWeaponBoneName_data;
    int32_t count = 0xC;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_atexit_WeaponUtils_weaponToWeaponBoneName
