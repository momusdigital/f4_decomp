// Functions of game/interface/hud/HUDAmmoCountModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <atomic>
#include "shared/BSTArrayIterator.h"
#include "shared/EntryManager.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Part.h"
#include "shared/PointerPair.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include "types/HUDExplosiveAmmoCounterData.h"
#include "enums/BSContainer.h"

// @f4 0x140a19b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDAmmoCountModel_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDAmmoCountModel_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDAmmoCountModel_lambda_3917b636_operator_call

// @f4 0x140a19ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCountModel_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDAmmoCountModel_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDAmmoCountModel_lambda_4b841932_operator_call

// @f4 0x140a19bf0  game/interface/hud/HUDAmmoCountModel.cpp:29
void HUDAmmoCountModel_UpdateAmmoCount();

void HUDAmmoCountModel_UpdateHUDModel(void)
{
    HUDAmmoCountModel_UpdateAmmoCount();
    return;
}

// @f4 0x140a19ee0  game/ai/AIProcess.h:1380
namespace ns_HUDAmmoCountModel_lambda_8b77dad9_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t HUDAmmoCountModel_lambda_8b77dad9_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_8b77dad9_operator_call

// @f4 0x140a19f10  game/ai/AIProcess.h:1395
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t HUDAmmoCountModel_lambda_ad5103b6_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}

// @f4 0x140a19fe0  game/interface/hud/HUDAmmoCountModel.cpp:105
namespace ns_HUDAmmoCountModel_lambda_5630a0e0_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectWEAP {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t TextureName_pData;
    uint64_t unkc8;
    uint64_t pFormEnchanting;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t pData;
    uint64_t unkf0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    uint64_t WeaponData_pAimModel;
    uint64_t WeaponData_pZoomData;
    uint64_t WeaponData_pRangedData;
    uint64_t WeaponData_pEnchantments;
    uint64_t WeaponData_pMaterialSwapA;
    uint64_t WeaponData_pDamageTypesA;
    uint64_t WeaponData_pActorValuesA;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t WeaponData_pSkill;
    uint64_t WeaponData_pResistance;
    uint32_t unk2c8;
    uint16_t WeaponData_usRank;
    uint8_t WeaponData_cAccuracyBonus;
    union {
        volatile uint8_t weaponType;
        uint8_t rawWeaponType;
    };
};

struct EquippedItem {
    TESObjectWEAP* pObject;
};

struct EquippedAmmoCountFunctor {
    const EquippedItem& rWeapon;
    int& riKind;

    EquippedAmmoCountFunctor(const EquippedItem& arWeapon, int& ariKind)
        : rWeapon(arWeapon), riKind(ariKind) {}
};

class TESObjectREFR {
public:
    void ForEachEquippedItem(const EquippedAmmoCountFunctor& arFunctor) const;
};

extern TESObjectREFR* pPlayer_2;

struct EquippedAmmoCountLambda {
    int& riKind;

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140a19fe0
BSContainer::ForEachResult EquippedAmmoCountLambda::operator()(const EquippedItem& arEquippedWeapon) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    TESObjectWEAP* pWeapon = arEquippedWeapon.pObject;
    if ((uint8_t)(pWeapon->weaponType - 10) <= 1) {
        riKind = (pWeapon->rawWeaponType != 10) + 1;
        pPlayer_2->ForEachEquippedItem(EquippedAmmoCountFunctor(arEquippedWeapon, riKind));
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace ns_HUDAmmoCountModel_lambda_5630a0e0_operator_call

// @f4 0x140a1a0e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDAmmoCountModel_lambda_261d0ee4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDAmmoCountModel_lambda_261d0ee4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDAmmoCountModel_lambda_261d0ee4_operator_call

// @f4 0x140a1a160  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDAmmoCountModel_lambda_3256bca7_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDAmmoCountModel_lambda_3256bca7_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDAmmoCountModel_lambda_3256bca7_operator_call

// @f4 0x140a1a1f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCountModel_lambda_0e1b2de9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDAmmoCountModel_lambda_0e1b2de9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDAmmoCountModel_lambda_0e1b2de9_operator_call

// @f4 0x140a1a240  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDAmmoCountModel_lambda_0e1b2de9_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140a1a2c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCountModel_lambda_c2ccc60a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDAmmoCountModel_lambda_c2ccc60a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDAmmoCountModel_lambda_c2ccc60a_operator_call

// @f4 0x140a1a2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDAmmoCountModel_lambda_c2ccc60a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDAmmoCountModel_lambda_c2ccc60a_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDAmmoCountModel_lambda_c2ccc60a_helper_func_cdecl

// @f4 0x140a1a350  game/ai/AIProcess.h:1441
namespace ns_HUDAmmoCountModel_lambda_9a39de8e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int HUDAmmoCountModel_lambda_9a39de8e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_9a39de8e_operator_call

// @f4 0x140a1a390  game/ai/AIProcess.h:1453
namespace ns_HUDAmmoCountModel_lambda_3ea96881_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t HUDAmmoCountModel_lambda_3ea96881_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_3ea96881_operator_call

// @f4 0x140a1a3c0  game/ai/AIProcess.h:1453
namespace ns_HUDAmmoCountModel_lambda_b44a3bb1_operator_call {
struct Frame
{
    __int64 q[2];
};

extern unsigned char pPlayer_2[];
void TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46(__int64, __int64, __int64, __int64);

int HUDAmmoCountModel_lambda_b44a3bb1_operator_call(__int64 self, __int64 arEquippedItem)
{
    __int64 ammo = (__int64)(*(__int64*)((char*)((__int64)(arEquippedItem))));
    __int64 inner = (__int64)(*(__int64*)((char*)((__int64)(self))));
    uint32_t type = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719));
    uint8_t delta = (uint8_t)((uint8_t)(type) - (uint8_t)10);
    if (delta <= (uint8_t)1)
    {
        Frame frame;
        uint32_t flagValue = (uint32_t)0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        flagValue = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719) != (uint32_t)10);
        *(__int64*)((char*)((__int64)&frame)) = (__int64)((__int64)(arEquippedItem));
        __int64 addr = (__int64)((__int64)&frame);
        *(int*)(*(__int64*)((char*)((__int64)(inner)))) = (int)(flagValue + (uint32_t)1);
        __int64 target2 = (__int64)(*(__int64*)((char*)((__int64)(inner))));
        __int64 global = (__int64)((__int64)(*(__int64*)pPlayer_2));
        *(__int64*)((char*)((__int64)&frame) + 8) = (__int64)((__int64)(target2));
        TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46((__int64)(global), (__int64)(addr), (__int64)(ammo), (__int64)(inner));
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_b44a3bb1_operator_call

// @f4 0x140a1a440  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_HUDAmmoCountModel_lambda_a69386e2_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t m_ullVtable;
        uint64_t m_ullExtraData;
        Stack* m_pNext;
        uint64_t m_ullUnk18;
        uint32_t m_uiCount;
    };

    TESBoundObject* m_pObject;
    Stack* m_pStack;

    bool IsEquipped(unsigned int auiStackID) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const Stack* pStack = m_pStack;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(*pStack);
            pStack = pStack->m_pNext;
        } while (eResult == BSContainer::kContinue);
        return eResult;
    }
};

struct AmmoTotal {
    uint32_t m_uiUnk00;
    uint32_t m_uiTotal;
};

struct HUDAmmoCountData {
    BGSInventoryItem* m_pEquippedItem;
    AmmoTotal* m_pTotal;
};

struct lambda_a69386e269afbc3f7e6d92f89a32be26 {
    HUDAmmoCountData* m_pData;

    // src: PC_PDB_2019 0x140a1a440
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140a1a440
BSContainer::ForEachResult lambda_a69386e269afbc3f7e6d92f89a32be26::operator()(const BGSInventoryItem& arItem) const {
    if (arItem.IsEquipped(0)) {
        HUDAmmoCountData* pData = m_pData;
        if (arItem.m_pObject == pData->m_pEquippedItem->m_pObject) {
            AmmoTotal* pTotal = pData->m_pTotal;
            arItem.ForEachStack([pTotal](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult {
                pTotal->m_uiTotal += arStack.m_uiCount;
                return BSContainer::kContinue;
            });
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_a69386e2_operator_call

// @f4 0x140a1a4c0  game/ai/AIProcess.h:1441
namespace ns_HUDAmmoCountModel_lambda_e7c9e8fe_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int HUDAmmoCountModel_lambda_e7c9e8fe_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_e7c9e8fe_operator_call

// @f4 0x140a1a520  game/ai/AIProcess.h:1441
namespace ns_HUDAmmoCountModel_lambda_2c0bdafe_operator_call {
extern "C" unsigned __int64 pPlayer_2;
extern "C" void TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46(void* player, void* functor);

class TESFileArray;
struct TESForm {
    void* vftable;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct EquippedWeapon {
    TESForm* pObject;
};


struct InnerFunctor {
    HUDExplosiveAmmoCounterData* data;
};

struct MidFunctor {
    InnerFunctor* inner;
};

struct CallFunctor {
    const EquippedWeapon* weapon;
    HUDExplosiveAmmoCounterData* data;
};

struct EquippedItemVisitor {
    unsigned char* formType;
    MidFunctor* functor;
};

// <lambda_2c0bdafe68678cb3d8bdd5788888d4ce>::operator()  // src: PC_PDB_2019 0x140a1a520
int HUDAmmoCountModel_lambda_2c0bdafe_operator_call(EquippedItemVisitor* self, const EquippedWeapon* arEquippedItem)
{
    TESForm* object = arEquippedItem->pObject;
    if (object->formType == *self->formType)
    {
        InnerFunctor* inner = self->functor->inner;
        int result = 1;
        unsigned char ammoType = *(unsigned char*)((char*)arEquippedItem->pObject + 0x2cf);
        HUDExplosiveAmmoCounterData* data = inner->data;
        if ((unsigned char)(ammoType - 10) <= 1)
        {
            result = 0;
            bool isExplosive = (*(unsigned char*)((char*)object + 0x2cf) != 10);
            CallFunctor callFunctor;
            data->Type = isExplosive + 1;
            callFunctor.weapon = arEquippedItem;
            callFunctor.data = inner->data;
            TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46((void*)pPlayer_2, &callFunctor);
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDAmmoCountModel_lambda_2c0bdafe_operator_call

// @f4 0x140a1a5a0  bscore/BSTOptional.h:106
namespace ns_ConditionalClearValue_BSTValueEventSource_PlayerAmmoCountEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x10 under its spin lock at +0x14.
struct LockedReadyOwner_14_10 {
    char unk000[0x10];
    bool ready;  // 10
    char unk011[0x3];
    BSSpinLock lock;  // 14
};

void BSTValueEventSource_PlayerAmmoCountEvent_ClearValue(LockedReadyOwner_14_10* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool ConditionalClearValue_BSTValueEventSource_PlayerAmmoCountEvent(LockedReadyOwner_14_10* arContainer, int32_t aeCondition)
{
    if (aeCondition) {
        bool ready;
        {
            BSAutoSpinLock locker(&arContainer->lock);
            ready = arContainer->ready;
        }
        if (!ready) {
            return false;
        }
    }
    BSTValueEventSource_PlayerAmmoCountEvent_ClearValue(arContainer);
    return true;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_PlayerAmmoCountEvent

// @f4 0x140a1a610  bscore/BSTOptional.h:48
void BSTValueEventSource_PlayerAmmoCountEvent_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_PlayerAmmoCountEvent_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140a1b430 and succeeds; other modes go to 0x140a1b500.
bool ConditionalSetValue_BSTValueEventSource_PlayerAmmoCountEvent(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        BSTValueEventSource_PlayerAmmoCountEvent_SetValue(first, second, mode);
        return true;
    }
    return BSTValueEventSource_PlayerAmmoCountEvent_SetValueIfDifferent(first, second, mode);
}

// @f4 0x140a1a630  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}


class TESForm {
public:
    uint64_t f00;
    uint64_t SourceFiles_pArray;
    uint64_t f10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

struct WeapPad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class TESObjectWEAP : public TESForm {
public:
    WeapPad64 p020;
    WeapPad64 p060;
    WeapPad64 p0a0;
    WeapPad64 p0e0;
    WeapPad64 p120;
    WeapPad64 p160;
    WeapPad64 p1a0;
    WeapPad64 p1e0;
    WeapPad64 p220;
    WeapPad64 p260;
    uint64_t p2a0;
    uint64_t p2a8;
    uint64_t p2b0;
    uint64_t p2b8;
    uint64_t p2c0;
    uint32_t p2c8;
    uint16_t p2cc;
    uint8_t p2ce;
    uint8_t weaponType;
};

struct EquippedItem {
    TESForm* pObject;
    uint64_t Item_spInstanceData_pPtr;
    uint64_t pEquipSlot;
    uint64_t unk18;
    uint64_t spData_m_pObject;
};

struct HUDAmmoCountModel {
    int* pThrownType;
};

struct HUDThrownAmmoCountFunctor {
    HUDThrownAmmoCountFunctor(const EquippedItem& rItem, int* apThrownType)
        : pItem(&rItem), pThrownType(apThrownType) {}
    const EquippedItem* pItem;
    int* pThrownType;
};

extern TESObjectREFR* pPlayer_2;
void TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46(TESObjectREFR* apRef, const HUDThrownAmmoCountFunctor& arFunctor);

struct HUDFindThrownWeaponFunctor {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->formType != rFormType)
            return BSContainer::kContinue;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        HUDAmmoCountModel* pModel = rpModel;
        const TESObjectWEAP* pWeap = static_cast<const TESObjectWEAP*>(arItem.pObject);
        if (pWeap->weaponType >= 10 && pWeap->weaponType <= 11) {
            eResult = BSContainer::kStop;
            *pModel->pThrownType = (static_cast<const TESObjectWEAP*>(arItem.pObject)->weaponType == 10) ? 1 : 2;
            TESObjectREFR_ForEachEquippedItem_lambda_a4cafb46(pPlayer_2, HUDThrownAmmoCountFunctor(arItem, pModel->pThrownType));
        }
        return eResult;
    }
    const uint8_t& rFormType;
    HUDAmmoCountModel*& rpModel;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140a1a630
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<HUDFindThrownWeaponFunctor>(const HUDFindThrownWeaponFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe

// @f4 0x140a1a720  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a69386e2 {
// addr: 0x140a1a720
// src: public symbol name, PC_PDB_2019 0x140a1a720
// BSTArray<BGSInventoryItem>::ForEach with the ammo count lambda from HUDAmmoCountModel

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// BGSInventoryItem::Stack, only the fields used here.
class LocalStack
{
public:
    char m_pad00[0x10];
    LocalStack* m_pNextStack;  // 0x10
    void* m_pExtra;                 // 0x18
    uint32_t m_uiCount;             // 0x20
};

class LocalBGSInventoryItem
{
public:
    void* m_pObject;                 // 0x00
    LocalStack* m_pStackData;   // 0x08
};


// Captures of the lambda, all by reference.
struct LocalCaptures
{
    void** m_ppAmmo;
    HUDExplosiveAmmoCounterData* m_pCount;
};

struct Lambda
{
    LocalCaptures* m_pCaptures;
};

struct StackCounter
{
    HUDExplosiveAmmoCounterData* m_pCount;
};

struct ItemArray
{
    LocalBGSInventoryItem* m_pData;  // 0x00
    uint32_t m_uiCapacity;                // 0x08
    uint32_t m_uiPad0C;
    uint32_t m_uiSize;                    // 0x10
};

bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a69386e2(const ItemArray* apArray, Lambda& functor)
{
    ForEachResult eResult = kContinue;
    LocalBGSInventoryItem* pIter = apArray->m_uiSize == 0 ? 0 : apArray->m_pData;
    LocalBGSInventoryItem* pEnd = apArray->m_uiSize == 0 ? 0 : apArray->m_pData + apArray->m_uiSize;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = kContinue;
        if (HasIndexedStackActivity(pIter, 0))
        {
            LocalCaptures& rCap = *functor.m_pCaptures;
            if (pIter->m_pObject == *rCap.m_ppAmmo)
            {
                StackCounter kCounter = { rCap.m_pCount };
                bool bContinue = true;
                for (LocalStack* pStack = pIter->m_pStackData; bContinue && pStack; pStack = pStack->m_pNextStack)
                {
                    kCounter.m_pCount->Count += pStack->m_uiCount;
                    bContinue = true;
                }
            }
        }
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a69386e2

// @f4 0x140a1a7b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_a69386e2 {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a69386e2(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a69386e2(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_a69386e2

// @f4 0x140a1a8c0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_b44a3bb1 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_b44a3bb1(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b44a3bb1

// @f4 0x140a1a970  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5630a0e0 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2c0bdafe(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5630a0e0

// @f4 0x140a1aa30  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDExplosiveAmmoCounterData {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData[];
Manager* BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(void* storage, void* source);
void BSTEventSource_HUDExplosiveAmmoCounterData_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDExplosiveAmmoCounterData(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDExplosiveAmmoCounterData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExplosiveAmmoCounterData, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_HUDExplosiveAmmoCounterData = manager;
    }
    BSTEventSource_HUDExplosiveAmmoCounterData_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDExplosiveAmmoCounterData

// @f4 0x140a1aa80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerAmmoCountEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent;
Owner* BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerAmmoCountEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerAmmoCountEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent = BSTGlobalEvent_EventSource_PlayerAmmoCountEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAmmoCountEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerAmmoCountEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerAmmoCountEvent

// @f4 0x140a1ad50  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields8 {
    void* vtable;      // 00
    uint64_t value;    // 08
    bool present;      // 10
    char pad11[3];     // 11
    BSSpinLock lock;   // 14
};

void BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent(ValueSourceFields8* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerAmmoCountEvent_ClearValue(ValueSourceFields8* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_ClearValue

// @f4 0x140a1add0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_Notify {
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

    void BSTEventSource_HUDExplosiveAmmoCounterData_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDExplosiveAmmoCounterData_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDExplosiveAmmoCounterData_Notify

// @f4 0x140a1b0d0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerAmmoCountEvent_Notify {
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

    void BSTEventSource_PlayerAmmoCountEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerAmmoCountEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_PlayerAmmoCountEvent_Notify

// @f4 0x140a1b3d0  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x10 guarded by the lock at +0x14.
struct LockedFlagF10L14 {
    char unk00[0x10];
    bool flag;            // 10
    char pad[0x3];
    BSSpinLock lock;      // 14
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_PlayerAmmoCountEvent_QHasValue(LockedFlagF10L14* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_QHasValue

// @f4 0x140a1b430  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields8 {
    void* vtable;      // 00
    uint64_t value;    // 08
    bool present;      // 10
    char pad11[3];     // 11
    BSSpinLock lock;   // 14
};

void BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent(ValueSourceFields8* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_PlayerAmmoCountEvent_SetValue(ValueSourceFields8* source, const uint64_t* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *arValue;
    } else {
        source->value = *arValue;
        source->present = true;
    }
    BSTValueEventSource_PlayerAmmoCountEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_SetValue

// @f4 0x142a78690  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDAmmoCountModel {
extern float DEG_1_HUDAmmoCountModel;
extern float real_41700000;
extern float DEG_15_HUDAmmoCountModel;

void init_DEG_15_HUDAmmoCountModel()
{
	DEG_15_HUDAmmoCountModel = real_41700000 * DEG_1_HUDAmmoCountModel;
}
}   // namespace ns_init_DEG_15_HUDAmmoCountModel

// @f4 0x142a786b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDAmmoCountModel {
extern float DEG_TO_RAD_HUDAmmoCountModel;
extern float DEG_1_HUDAmmoCountModel;

void init_DEG_1_HUDAmmoCountModel()
{
    DEG_1_HUDAmmoCountModel = DEG_TO_RAD_HUDAmmoCountModel;
}
}   // namespace ns_init_DEG_1_HUDAmmoCountModel

// @f4 0x142a786d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDAmmoCountModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDAmmoCountModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDAmmoCountModel, 0);
}

// @f4 0x142a786e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDAmmoCountModel {
extern float fHk2BSScaleSC_HUDAmmoCountModel;
extern float fBS2HkScaleSC_HUDAmmoCountModel;

float init_bhkConvert_fBS2HkScaleSC_HUDAmmoCountModel()
{
    fBS2HkScaleSC_HUDAmmoCountModel = 1.0f / fHk2BSScaleSC_HUDAmmoCountModel;
    return 1.0f / fHk2BSScaleSC_HUDAmmoCountModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDAmmoCountModel

// @f4 0x142a78700  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDAmmoCountModel {
extern float DEG_15_HUDAmmoCountModel;
extern float fMaxAngleToConsiderForwardC_HUDAmmoCountModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDAmmoCountModel()
{
    fMaxAngleToConsiderForwardC_HUDAmmoCountModel = DEG_15_HUDAmmoCountModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDAmmoCountModel

// @f4 0x142a78720  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDAmmoCountModel {
extern float DEG_15_HUDAmmoCountModel;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDAmmoCountModel;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDAmmoCountModel()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDAmmoCountModel = DEG_15_HUDAmmoCountModel;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDAmmoCountModel

// @f4 0x142a78740  bspathfinding/MovementDefines.h:205
extern float DEG_1_HUDAmmoCountModel;
extern float fSmallAngleS_HUDAmmoCountModel;

void init_Movement_Constants_fSmallAngleS_HUDAmmoCountModel()
{
    fSmallAngleS_HUDAmmoCountModel = DEG_1_HUDAmmoCountModel;
}

// @f4 0x142a78760  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDAmmoCountModel {
extern float DEG_1_HUDAmmoCountModel;
extern float fSmallAngleSpeedS_HUDAmmoCountModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDAmmoCountModel()
{
    fSmallAngleSpeedS_HUDAmmoCountModel = DEG_1_HUDAmmoCountModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDAmmoCountModel

// @f4 0x142a78780  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDAmmoCountModel {
extern float fBS2HkScaleSC_HUDAmmoCountModel;
extern float vBS2HkScaleSC_HUDAmmoCountModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDAmmoCountModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDAmmoCountModel;

void init_bhkConvert_vBS2HkScaleSC_HUDAmmoCountModel()
{
	vBS2HkScaleSC_HUDAmmoCountModel = fBS2HkScaleSC_HUDAmmoCountModel;
	vBS2HkScaleSC_m128_f32_1_HUDAmmoCountModel = fBS2HkScaleSC_HUDAmmoCountModel;
	vBS2HkScaleSC_m128_f32_2_HUDAmmoCountModel = fBS2HkScaleSC_HUDAmmoCountModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDAmmoCountModel

// @f4 0x142a787b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDAmmoCountModel {
extern float fHk2BSScaleSC_HUDAmmoCountModel;
extern float vHk2BSScaleSC_HUDAmmoCountModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDAmmoCountModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDAmmoCountModel;

void init_bhkConvert_vHk2BSScaleSC_HUDAmmoCountModel()
{
	vHk2BSScaleSC_HUDAmmoCountModel = fHk2BSScaleSC_HUDAmmoCountModel;
	vHk2BSScaleSC_m128_f32_1_HUDAmmoCountModel = fHk2BSScaleSC_HUDAmmoCountModel;
	vHk2BSScaleSC_m128_f32_2_HUDAmmoCountModel = fHk2BSScaleSC_HUDAmmoCountModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDAmmoCountModel

// @f4 0x142bc80f0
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
