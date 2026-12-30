// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/ArrayCount.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/RecordTable.h"
#include "shared/RefCounted.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SourceStruct.h"
#include "shared/BSTArrayIterator.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "SEX.h"
#include "shared/TESModel.h"
#include "shared/BGSLocalizedString.h"
#include "shared/Handler.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/Provider.h"
#include "ActorValue.h"
#include "shared/HandleManager.h"
#include "NiPoint3A.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSPointerHandle.h"
#include "shared/Visitor.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "TESFileContainer.h"
#include "ENUM_FORM_ID.h"
#include "Setting.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkCharacterController.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeyword.h"
#include "types/NiNode.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSInventoryItem.h"
#include "types/BSGeometry.h"
#include "types/TESConditionItem.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSKeywordForm.h"
#include "types/TESHitEvent.h"
#include "types/ContainerObject.h"
#include "types/TESContainer.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/ENUM_LOD_MULT.h"

// @f4 0x1409cb090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PowerArmor_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PowerArmor_lambda_3917b636_operator_call

// @f4 0x1409cb0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PowerArmor_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PowerArmor_lambda_4b841932_operator_call

// @f4 0x1409cb150  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int PowerArmor_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1409cb1b0  bsmain/Setting.h:728
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t PowerArmor_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}

// @f4 0x1409cb2b0  game/ai/PowerArmor.cpp:1145
namespace ns_PowerArmor_ReferenceHasBattery {
void* PowerArmor_GetBatteryKeyword(void*);
uint32_t TESObjectREFR_GetKeywordItemCount(void*, void*, int, int, int64_t);

bool PowerArmor_ReferenceHasBattery(void* arRef)
{
    return TESObjectREFR_GetKeywordItemCount(arRef, PowerArmor_GetBatteryKeyword(arRef), NO_FORM, 0, 0) != 0;
}
}   // namespace ns_PowerArmor_ReferenceHasBattery

// @f4 0x1409cb2f0  game/ai/PowerArmor.cpp:1314
namespace ns_PowerArmor_IsPowerArmorBattery {
// src: reasoned name unknown; kept as the placeholder.
// True when a form of one of three types carries the keyword PowerArmor_GetBatteryKeyword returns.

struct Keyword;

Keyword* PowerArmor_GetBatteryKeyword();

// The keyword list embedded in a form; its second virtual function tests for one keyword.
class MagicItem
{
public:
    virtual void v00();
    virtual bool HasKeyword(Keyword* keyword, void* instanceData);
};

struct Form
{
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01b[0x80 - 0x1b];
    MagicItem keywords80;
    uint8_t unk088[0x130 - 0x88];
    MagicItem keywords130;
    MagicItem keywords138;
};

bool PowerArmor_IsPowerArmorBattery(Form* apItemData)
{
    if (apItemData)
    {
        if ((apItemData->formType == 0x30 && apItemData->keywords80.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)) ||
            (apItemData->formType == 0x2c && apItemData->keywords138.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)) ||
            (apItemData->formType == 0x23 && apItemData->keywords130.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)))
            return true;
    }
    return false;
}
}   // namespace ns_PowerArmor_IsPowerArmorBattery

// @f4 0x1409cb3b0  game/ai/PowerArmor.cpp:1154
namespace ns_PowerArmor_GetArmorFurnitureHandle {
// src: modding community (ObjectRefHandle: a 32-bit handle to a reference).
struct RefHandleValue {
    uint32_t value;  // 00
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null reference handle

class HandleSource;

// src: reasoned name. An object whose handle source is at +0x100.
struct HandleSourceOwner {
    char unk000[0x100];
    HandleSource* source;  // 100
};

void ExtraDataList_GetPowerArmorHandle(HandleSource* source, RefHandleValue* handle);  // fills the handle

// src: reasoned name (a getter returning a handle). Starts from the null handle and lets the source fill it.
RefHandleValue* PowerArmor_GetArmorFurnitureHandle(RefHandleValue* handle, HandleSourceOwner* arWearer)
{
    handle->value = BSUntypedPointerHandle_21_5_hNull;
    ExtraDataList_GetPowerArmorHandle(arWearer->source, handle);
    return handle;
}
}   // namespace ns_PowerArmor_GetArmorFurnitureHandle

// @f4 0x1409cb710  game/ai/PowerArmor.cpp:1110
namespace ns_PowerArmor_GetInternalBodyPartForDamage {
// addr: 0x1409cb710
// src: public symbol PowerArmor::GetInternalBodyPartForDamage(apActor, apBodyPart)

enum LIMB { };
class BodyPart;

class BodyPartData {
public:
    BodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(LIMB aeLimb) const;   // body part for a limb
};

class TESRace {
public:
    BodyPartData* TESRace_GetBodyPartData() const;   // race body part data
};

struct ActorValueInfo {
    char pad[0x170];
    int iType;                                  // +0x170
};

struct BGSBodyPart {
    char pad[0x100];
    ActorValueInfo* Data_pActorValue;      // +0x100
    char pad2[0x0d];
    unsigned char Data_cType;                       // +0x115
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
};

struct Actor {
    char pad[0x58];
    ActorValueOwner kValueOwner;      // +0x58
    char pad2[0x418 - 0x60];
    TESRace* pRace;                      // +0x418
};

BodyPart* PowerArmor_GetInternalBodyPartForDamage(Actor* apActor, BGSBodyPart* apBodyPart)
{
    if (!apActor || !apBodyPart)
        return 0;
    ActorValueInfo* pActorValue = apBodyPart->Data_pActorValue;
    if (!pActorValue || pActorValue->iType != 5)
        return 0;
    if (apActor->kValueOwner.GetActorValue(*pActorValue) > 0.0f)
        return 0;
    TESRace* pRace = apActor->pRace;
    if (!pRace)
        return 0;
    BodyPartData* pParts = pRace->TESRace_GetBodyPartData();
    if (!pParts)
        return 0;
    return pParts->BGSBodyPartData_GetBodyPart_BGSBodyPartDefs((LIMB)apBodyPart->Data_cType);
}
}   // namespace ns_PowerArmor_GetInternalBodyPartForDamage

// @f4 0x1409cb7a0  game/ai/PowerArmor.cpp:493
namespace ns_PowerArmor_GetInternalHeadCondition {
extern "C" void* TESRace_GetBodyPartData(void* self);
extern "C" void* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* self, int flag);

class TESRace;

extern "C" void* PowerArmor_GetInternalHeadCondition(Actor& arActor)
{
    void* a = TESRace_GetBodyPartData(arActor.pRace);
    if (a != nullptr) {
        void* b = TESRace_GetBodyPartData(arActor.pRace);
        void* c = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(b, BGSBodyPartDefs::LIMB_HEAD_1);
        if (c != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x100);
        }
    }
    return nullptr;
}
}   // namespace ns_PowerArmor_GetInternalHeadCondition

// @f4 0x1409cb800  game/ai/PowerArmor.cpp:1452
namespace ns_PowerArmor_DrainPlayerBattery {
struct ActorValueInfo;

// src: PDB 1.10.155
enum ACTOR_VALUE_MODIFIER
{
    AVM_PERMANENT = 0,
    AVM_TEMPORARY = 1,
    AVM_DAMAGE = 2,
};

// src: PDB 1.10.155 (vtable order)
struct ActorValueOwner
{
    virtual ~ActorValueOwner();                                                   // 00
    virtual float GetActorValue(const ActorValueInfo* apInfo) const;              // 08
    virtual float GetPermanentActorValue(const ActorValueInfo* apInfo) const;     // 10
    virtual float GetBaseActorValue(const ActorValueInfo* apInfo) const;          // 18
    virtual void SetBaseActorValue(const ActorValueInfo* apInfo, float afValue);  // 20
    virtual void ModBaseActorValue(const ActorValueInfo* apInfo, float afDelta);  // 28
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo* apInfo, float afDelta); // 30
};

// src: PDB 1.10.155
struct PlayerCharacter;

// src: PDB 1.10.155

struct PowerArmor
{
    static void DrainPlayerBattery(float afAmountToDrain);
};

extern PlayerCharacter* pPlayer_2;  // pPlayer.m_pObject

// src: PDB 1.10.155, BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
// src: PDB 1.10.155, PowerArmor::GetBatteryDamageRateValue
ActorValueInfo* PowerArmor_GetBatteryDamageRateValue();

// Spends part of the fusion core charge keeping the power armor running:
// the requested amount is scaled by the battery's damage rate, and only a
// suit with charge left is drained.
// src: PC_PDB_2019 0x1409cb800
void PowerArmor::DrainPlayerBattery(float afAmountToDrain)
{
    PlayerCharacter* player = pPlayer_2;
    ActorValueInfo* battery = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(BSTSingletonImplicit_ActorValue_QInstance()) + 0x190));
    if ((*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(player) + 0x58)).GetActorValue(battery) > 0.0f)
    {
        const ActorValueInfo* batteryDamageRate = PowerArmor_GetBatteryDamageRateValue();
        if (batteryDamageRate)
            afAmountToDrain = afAmountToDrain * (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(pPlayer_2) + 0x58)).GetActorValue(batteryDamageRate);

        if (afAmountToDrain > 0.0f)
        {
            PlayerCharacter* drained = pPlayer_2;
            ActorValueInfo* batteryToDrain = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(BSTSingletonImplicit_ActorValue_QInstance()) + 0x190));
            (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(drained) + 0x58)).ModActorValue(AVM_DAMAGE, batteryToDrain, -afAmountToDrain);
        }
    }
}
}   // namespace ns_PowerArmor_DrainPlayerBattery

// @f4 0x1409cbe90  game/ai/PowerArmor.cpp:1596
namespace ns_PowerArmor_HandleAddWornItem {
extern "C" void* GetPowerArmorConditionProtectedByArmor(void* arg);
extern "C" void* ExtraDataList_GetInstanceData(void* arg);
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" bool BaseExtraList_HasExtra(void* arg, uint8_t code);
extern "C" void BSReadWriteLock_LockForRead(void* arg);
extern "C" void BSReadWriteLock_UnlockRead(void* arg);
extern "C" float ExtraDataList_GetHealthPerc(void* arg);

extern float real_42c80000;

struct BGSKeywordForm
{
    virtual void unk00();
    virtual bool GetFormComponentType(void* a, void* b);
};

struct ActorValueOwner
{
    virtual void unk00();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void SetActorValue(void* arg, float value);
};

struct Actor
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner target;
};

struct TESObjectARMO
{
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName;
    uint64_t unk078;
    uint64_t pFormRace;
    uint64_t unk088;
    uint64_t pFormEnchanting;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t pData;
    uint64_t unk0b0;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t ConstraintTemplate_cModel;
    uint64_t ConstraintTemplate_pTexturesA;
    uint64_t ConstraintTemplate_pMaterialsA;
    uint64_t ConstraintTemplate_pAddonsA;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t pEquipSlot;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk208;
    BGSKeywordForm inner;
};

struct ExtraDataList
{
    uint64_t unk00;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    void* ExtraRWLock;
};

extern "C" void PowerArmor_HandleAddWornItem(Actor& arWearer, TESObjectARMO* arArmor, ExtraDataList* arExtra)
{
    void* handle = GetPowerArmorConditionProtectedByArmor(&arWearer);
    if (!handle)
        return;

    BGSKeywordForm* inner = &arArmor->inner;
    bool accepted = inner->GetFormComponentType(PowerArmor_GetArmorKeyword(), ExtraDataList_GetInstanceData(arExtra));

    float value2;
    if (accepted)
    {
        void* slot = &arExtra->ExtraRWLock;
        BSReadWriteLock_LockForRead(slot);
        bool flag = BaseExtraList_HasExtra(&arExtra->ExtraData_pHead, 0x25);
        if (slot)
            BSReadWriteLock_UnlockRead(slot);
        float value;
        if (flag)
            value = ExtraDataList_GetHealthPerc(arExtra) * real_42c80000;
        else
            value = real_42c80000;
        value2 = value;
        arWearer.target.SetActorValue(handle, value2);
    }
    else
    {
        value2 = 0.0f;
        arWearer.target.SetActorValue(handle, value2);
    }
}
}   // namespace ns_PowerArmor_HandleAddWornItem

// @f4 0x1409cc610  game/ai/PowerArmor.cpp:1614
namespace ns_PowerArmor_HandleUnequipArmor {
class ActorValueInfo;  // src: RTTI

class ActorValueOwner  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void GetActorValue();
	virtual void GetPermanentActorValue();
	virtual void GetBaseActorValue();
	virtual void Unk04();
	virtual void ModBaseActorValue();
	virtual void ModActorValue();
	virtual void GetModifier();
	virtual void RestoreActorValue();
	virtual void SetBaseActorValue(const ActorValueInfo* a_info, float a_value);  // 48
};

class BGSKeywordForm
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct TESObjectARMO
{
	uint8_t       unk000[0x210];
	BGSKeywordForm keywords;  // 210
};

void* PowerArmor_GetArmorKeyword();

class Actor  // src: RTTI
{
public:
	void DeleteModifiers(const ActorValueInfo& a_info);
	const ActorValueInfo* GetPowerArmorConditionProtectedByArmor(TESObjectARMO* a_source);
	void PowerArmor_HandleUnequipArmor(TESObjectARMO* a_source);

	uint8_t         unk00[0x58];
	ActorValueOwner valueOwner;  // 58
};

void Actor::PowerArmor_HandleUnequipArmor(TESObjectARMO* arArmor)
{
	if (arArmor->keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0)) {
		const ActorValueInfo* info = GetPowerArmorConditionProtectedByArmor(arArmor);
		if (info) {
			DeleteModifiers(*info);
			valueOwner.SetBaseActorValue(info, 0.0f);
		}
	}
}
}   // namespace ns_PowerArmor_HandleUnequipArmor

// @f4 0x1409cc7d0  game/ai/PowerArmor.cpp:1663
namespace ns_PowerArmor_HandleLeaveHigh {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};

class Actor;
class TESRace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor *apActor, bool abVal, bool abAllowOverwriting) throw();
};

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  char GetPowerArmorState() const throw();
  bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR> &arPowerArmorFurnitureHandle) const throw();
  void RemoveExtra(unsigned char acType) throw() {
    BSAutoWriteLock write(ExtraRWLock);
    ExtraData.RemoveExtra(acType);
  }
};

class Actor : public TESObjectREFR {
public:
  char refState[0x100 - 0x30];
  ExtraDataList *pExtraList;   // 100
};

class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *apRef, TESForm *apOwner, bool abAllowActors) throw();
};
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

enum PROCESS_TYPE {};
class TESRace : public TESForm {};

namespace PowerArmor {
TESRace *GetPowerArmorRace() throw();
void SwitchFromPowerArmorFurnitureLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void SwitchFromPowerArmorActorLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture, PROCESS_TYPE aProcessTypeOverride) throw();
void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType);
}

// src: PC_PDB_2019 0x1409cc7d0
void PowerArmor::HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType) {
  char cState = arWearer.pExtraList->GetPowerArmorState();
  if (cState == 3 || cState == 4) {
    arWearer.pExtraList->RemoveExtra(0xcd);
    arWearer.pExtraList->RemoveExtra(0xce);
    BSPointerHandle<TESObjectREFR> harmorFurniture;
    arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
    if (sparmorFurniture) {
      sparmorFurniture->SetMarkerReserved(0, &arWearer, false, true);
      if (cState == 3) {
        BGSDynamicPersistenceManager *pmanager = BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
        pmanager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
      }
    }
    if (cState == 3) {
      SwitchFromPowerArmorFurnitureLoaded(arWearer, aNewProcessType);
    } else if (cState == 4) {
      if (sparmorFurniture) {
        DoActorToFurnitureSwap(arWearer, *sparmorFurniture, aNewProcessType);
        SwitchFromPowerArmorActorLoaded(arWearer, aNewProcessType);
      }
    }
  }
  if (cState != 2)
    arWearer.pExtraList->RemoveExtra(0xbb);
}
}   // namespace ns_PowerArmor_HandleLeaveHigh

// @f4 0x1409ccb90  game/ai/PowerArmor.cpp:1195
namespace ns_PowerArmor_IsExitLocationClear {
class TESWorldSpace
{
public:
    bool GetHasBorderRegion() const;
};


template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};


class TESObjectCELL
{
public:
    char pad00[0x10];
    uint32_t uiFormFlags;

    bool QFormFlag4() const { return (uiFormFlags >> 4) & 1; }
};

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot050();
    virtual void Slot051();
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
    virtual void Slot076();
    virtual void Slot077();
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
    virtual float GetActorWidthOrRefDiameter();
    virtual float GetActorHeightOrRefBound();

    TESWorldSpace* GetWorldspace();

    char pad08[0xb8 - 8];
    TESObjectCELL* parentCell;
    NiPoint3 angle;
    char padcc[4];
    NiPoint3 location;
    char paddc[0x100 - 0xdc];
    BSTSmartPointer<ExtraDataList> spExtraList;
};



class Actor : public TESObjectREFR
{
public:
    int Actor_GetProcessLevel() const;
    bhkCharacterController* GetCharController() const;
};

class PlayerRegionState
{
public:
    bool CurrentBorderRegionPointTest(const NiPoint3& arPoint);

    char pad00[0x60];
    bool bInBorderRegion;
};


struct ExitBlockedFunctor
{
    const NiPoint3A* pPosition;
    bool* pBlocked;
};

class LoadedReferenceTable
{
public:
    void BSTScatterTableBase_ForEachImpl_lambda_8b84efe2(ExitBlockedFunctor& arFunctor);
};

class LoadedReferenceMap
{
public:
    uint32_t GetCount();

    BSReadWriteLock Lock;
    char pad08[8];
    LoadedReferenceTable Table;
};

class LoadedReferenceOwner
{
public:
    char pad00[0x150];
    LoadedReferenceMap LoadedRefs;
};

class PlayerCharacter : public Actor
{
};

namespace PowerArmor
{
    NiPoint3A GetExitLocation(const Actor& arActor);
    bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut);
}

namespace InteractionUtils
{
    bool SphereCast(const NiPoint3& arStart, const NiPoint3& arEnd, bool abFlag, const TESObjectREFR& arIgnore, float afHeight, float afRadius, bool abFlag2, TESObjectREFR** appHitRefrOut, bool abFlag3);
}

extern bool bEnableBorderRegion_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern LoadedReferenceOwner* pLoadedReferenceCollection;

// src: PC_PDB_2019 0x1409ccb90
bool PowerArmor::IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut)
{
    bool bblocked = !arActor.spExtraList->GetCanExitPowerArmor();
    if (arActor.Actor_GetProcessLevel() == 0)
    {
        if (bblocked == false)
        {
            if (!arActor.parentCell || arActor.parentCell->QFormFlag4())
                bblocked = true;
            else
            {
                NiPoint3A exitPosition = GetExitLocation(arActor);
                if (bEnableBorderRegion_uValue_str && (&arActor == TESObjectREFR_pPlayerRefr || arActor.parentCell == pPlayer_2->parentCell) && !BSTSingletonSDMBase_pinstanceS_PlayerRegionState->bInBorderRegion && pPlayer_2->GetWorldspace() && pPlayer_2->GetWorldspace()->GetHasBorderRegion())
                    bblocked = !BSTSingletonSDMBase_pinstanceS_PlayerRegionState->CurrentBorderRegionPointTest(exitPosition);
                if (!bblocked)
                {
                    LoadedReferenceMap* pmap = &pLoadedReferenceCollection->LoadedRefs;
                    if (pmap && pmap->GetCount())
                    {
                        ExitBlockedFunctor functor = { &exitPosition, &bblocked };
                        pmap->Lock.LockForRead();
                        pmap->Table.BSTScatterTableBase_ForEachImpl_lambda_8b84efe2(functor);
                        pmap->Lock.UnlockRead();
                    }
                    if (!bblocked)
                    {
                        TESObjectREFR& arRef = const_cast<Actor&>(arActor);
                        bblocked = InteractionUtils::SphereCast(arActor.location, exitPosition, false, arActor, arRef.GetActorWidthOrRefDiameter(), arRef.GetActorHeightOrRefBound(), false, appHitRefrOut, true);
                    }
                }
            }
        }
        bhkCharacterController* pcontroller = arActor.GetCharController();
        if (!bblocked && (!pcontroller || !pcontroller->GetSupportBody() || pcontroller->GetSupportBody()->IsBodyKeyframed()))
            bblocked = true;
    }
    else
        bblocked = false;
    return !bblocked;
}
}   // namespace ns_PowerArmor_IsExitLocationClear

// @f4 0x1409ccdd0  game/ai/PowerArmor.cpp:1267
namespace ns_PowerArmor_IsLimbCoveredByPowerArmor {
class Actor;
class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
	LIMB_NONE = -1
};
}

class BGSBodyPart {
public:
	char unk000[0x100];
	ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
	BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace {
public:
	BGSBodyPartData* GetBodyPartData() const;
};

class Actor {
public:
	char unk000[0x418];
	TESRace* pRace;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
bool IsLimbCoveredByPowerArmor(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb);
}

struct LimbCoveredFunctor {
	ActorValueInfo** ppLimbCondition;
	const BGSBodyPartDefs::LIMB_ENUM* pLimb;
	bool* pLimbCovered;
};

void TESObjectREFR_ForEachEquippedItem_lambda_8a9b1853(const Actor* apActor, LimbCoveredFunctor* apFunctor);

inline ActorValueInfo* GetLimbCondition(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	if (arActor.pRace && arActor.pRace->GetBodyPartData()) {
		BGSBodyPart* pPart = arActor.pRace->GetBodyPartData()->GetBodyPart(arLimb);
		if (pPart)
			return pPart->pActorValue;
	}
	return 0;
}

// src: PC_PDB_2019 0x1409ccdd0
bool PowerArmor::IsLimbCoveredByPowerArmor(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	bool blimbCovered = false;
	if (QActorInPowerArmor(arActor)) {
		ActorValueInfo* plimbCondition = GetLimbCondition(arActor, arLimb);
		if (plimbCondition) {
			LimbCoveredFunctor kFunctor = { &plimbCondition, &arLimb, &blimbCovered };
			TESObjectREFR_ForEachEquippedItem_lambda_8a9b1853(&arActor, &kFunctor);
		} else {
			return true;
		}
	}
	return blimbCovered;
}
}   // namespace ns_PowerArmor_IsLimbCoveredByPowerArmor

// @f4 0x1409cce80  game/ai/PowerArmor.cpp:2401
namespace ns_PowerArmor_InitiatePowerArmorEnter {
class Actor;
class TESObjectREFR;
class TESObjectARMO;
class ExtraDataList;
class PlayerCamera;

struct BSHandleRefObjectView
{
    void** m_vtable;
    volatile long m_refCount;
};

struct BSPointerHandleView
{
    uint32_t m_value;
};

struct NiPointerActorView
{
    Actor* m_object;
    NiPointerActorView() : m_object(0) {}
    ~NiPointerActorView() throw() {}
};

extern "C" {
    extern int BSUntypedPointerHandle_21_5_hNull;
    extern uint8_t PowerArmor_bPreloadPAEnter_uValue_str;
    extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

    bool ExtraDataList_GetPowerArmorHandle(ExtraDataList* apList, BSPointerHandleView* apHandle);
    void ExtraDataList_CreatePowerArmorExtraData(ExtraDataList* apList);
    char ExtraDataList_GetPowerArmorState(ExtraDataList* apList);
    void ExtraDataList_SetPowerArmorState(ExtraDataList* apList, char acState);
    void PowerArmor_SwitchFromPowerArmorActorLoaded(Actor* apActor, int aeProcessType);
    int Actor_GetProcessLevel(Actor* apActor);
    bool TESObjectREFR_IsCellAttached(Actor* apActor);
    TESObjectARMO* PowerArmor_GetPowerArmorArmorObject(Actor* apActor, bool abInactive);
    void PreloadSwitchToPowerArmor(Actor* apActor, TESObjectARMO* apArmor, TESObjectREFR* apFurniture);
    bool PlayerCamera_GetCameraTarget(PlayerCamera* apCamera, NiPointerActorView* apTarget);
    uint32_t PlayerCamera_SetReferenceCollisionGroupToCamera(TESObjectREFR* apFurniture);
    void ExtraDataList_SetPowerArmorCollisionGroup(ExtraDataList* apList, uint32_t auGroup);
    void LevelFurniture(TESObjectREFR* apFurniture);
}

static inline void releaseRefr(Actor* apRefr) throw()
{
    BSHandleRefObjectView* rc = (BSHandleRefObjectView*)((uint8_t*)apRefr + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (__fastcall*)(BSHandleRefObjectView*))rc->m_vtable[1])(rc);
}

namespace PowerArmor {

// src: PC_PDB_2019 0x1409cce80
void InitiatePowerArmorEnter(Actor& arWearer, TESObjectREFR& arArmorFurniture, bool abInstant)
{
    Actor* wearer = &arWearer;
    TESObjectREFR* furniture = &arArmorFurniture;
    bool instant = abInstant;

    BSPointerHandleView hinactiveArmorHandle;
    hinactiveArmorHandle.m_value = 0;
    ExtraDataList_GetPowerArmorHandle(*(ExtraDataList**)((uint8_t*)wearer + 0x100), &hinactiveArmorHandle);
    if (hinactiveArmorHandle.m_value == (uint32_t)BSUntypedPointerHandle_21_5_hNull)
        ExtraDataList_CreatePowerArmorExtraData(*(ExtraDataList**)((uint8_t*)wearer + 0x100));

    int state = ExtraDataList_GetPowerArmorState(*(ExtraDataList**)((uint8_t*)wearer + 0x100));
    if (state < 2)
    {
        ExtraDataList_SetPowerArmorState(*(ExtraDataList**)((uint8_t*)wearer + 0x100), 1);
    }
    else if (state == 5)
    {
        PowerArmor_SwitchFromPowerArmorActorLoaded(wearer, state - 1);
    }

    if (!instant)
    {
        int processLevel = Actor_GetProcessLevel(wearer);
        if (PowerArmor_bPreloadPAEnter_uValue_str != (uint8_t)instant && processLevel == 0 && TESObjectREFR_IsCellAttached(wearer))
        {
            TESObjectARMO* armor = PowerArmor_GetPowerArmorArmorObject(wearer, false);
            if (armor != 0)
                PreloadSwitchToPowerArmor(wearer, armor, furniture);
        }

        NiPointerActorView spcameraTarget;
        PlayerCamera_GetCameraTarget(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &spcameraTarget);
        Actor* cameraTarget = spcameraTarget.m_object;
        if (cameraTarget == wearer)
        {
            uint32_t group = PlayerCamera_SetReferenceCollisionGroupToCamera(furniture);
            ExtraDataList_SetPowerArmorCollisionGroup(*(ExtraDataList**)((uint8_t*)wearer + 0x100), group);
            cameraTarget = spcameraTarget.m_object;
        }

        if (cameraTarget != 0)
        {
            releaseRefr(cameraTarget);
        }
    }

    LevelFurniture(furniture);
}

} // namespace PowerArmor
}   // namespace ns_PowerArmor_InitiatePowerArmorEnter

// @f4 0x1409cdf90  game/ai/PowerArmor.cpp:1097
namespace ns_PowerArmor_PlaySoundAtPlayer {
struct BGSSoundDescriptorForm;
struct PlayerCharacter;

struct BGSSoundDescriptorForm
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual unsigned char Is3rdPersonVisible();
    uint8_t pad8[0xc8];
    unsigned char md0; // +0xd0
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

extern PlayerCharacter* pPlayer_2;
void* BSSoundHandle_Play(void*);
void* BSSoundHandle_SetPosition(void*, void*);
void* BSAudioManager_QInstance(BGSSoundDescriptorForm*);
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void PowerArmor_PlaySoundAtPlayer(BGSSoundDescriptorForm* apArg1)
{
    StackObj40 tmp;
    tmp.m0 = 0xffffffff;
    tmp.m4 = 0x0; tmp.m4_hi = 0x0;
    void* value;
    if (apArg1 != 0)
    {
        value = &apArg1->m20;
    }
    else
    {
        value = 0;
    }
    void* result = BSAudioManager_QInstance(apArg1);
    BSAudioManager_GetSoundHandle(result, &tmp, value, 0.0f, 0x10, 0);
    unsigned char result3 = pPlayer_2->Is3rdPersonVisible();
    if (result3 != 0)
    {
        BSSoundHandle_SetPosition(&tmp, &pPlayer_2->md0);
    }
    BSSoundHandle_Play(&tmp);
}
}   // namespace ns_PowerArmor_PlaySoundAtPlayer

// @f4 0x1409ce320  game/ai/PowerArmor.cpp:3074
namespace ns_PowerArmor_ResetActorInPowerArmor {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESBoundObject;
class TESObjectARMO;
class ExtraDataList;
class TESObjectREFR;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[Bytes];
  };
  void Deallocate() throw() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
  BSTSmallArrayHeapAllocator<16> alloc;
  BSTArrayBase base;
  SmallArray() throw() {
    alloc.capacity = 0;
    alloc.local = 1;
    BSTArrayBase_ctor(&base);
  }
  ~SmallArray() throw() {
    if (alloc.local || alloc.heap) {
      alloc.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
};
struct RemoveItemData {
  SmallArray stackData;
  TESBoundObject *object;
  int count;
  int reason;
  TESObjectREFR *otherContainer;
  void *dropLoc;
  void *rotate;
  RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther) throw()
      : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self) throw();
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    BaseExtraList_RemoveExtra_uchar(&ExtraData, type);
  }
};
extern bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList *self, ObjectRefHandle &arPowerArmorFurnitureHandle) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void SetEquipStateLocked(TESBoundObject *apObject, bool abLock);
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual void v140();
  virtual void v141();
  virtual void v142();
  virtual void v143();
  virtual void v144();
  virtual void v145();
  virtual void v146();
  virtual void v147();
  virtual void v148();
  virtual void v149();
  virtual void v150();
  virtual void v151();
  virtual void v152();
  virtual void v153();
  virtual void v154();
  virtual void v155();
  virtual void v156();
  virtual void v157();
  virtual void v158();
  virtual void v159();
  virtual void v160();
  virtual void v161();
  virtual void v162();
  virtual void v163();
  virtual void v164();
  virtual void v165();
  virtual void v166();
  virtual void v167();
  virtual void v168();
  virtual void v169();
  virtual void v170();
  virtual void v171();
  virtual void v172();
  virtual void v173();
  virtual void v174();
  virtual void v175();
  virtual void v176();
  virtual void ResetInventory(bool abLeveledOnly);
  char pad30[0x100 - 0x30];
  ExtraDataList *spExtraList; // 0x100
  void Enable(bool aResetInventory) throw();
  ObjectRefHandle DoRemoveItem(RemoveItemData &arData) throw() { return RemoveItem(arData); }
  void DoSetEquipStateLocked(TESBoundObject *apObject, bool abLock) throw() { SetEquipStateLocked(apObject, abLock); }
  void DoResetInventory(bool abLeveledOnly) throw() { ResetInventory(abLeveledOnly); }
};
class Actor : public TESObjectREFR {};

namespace PowerArmor {
TESObjectARMO *GetPowerArmorArmorObject(Actor &arForActor, bool abIgnoreInArmor) throw();
}
extern void TransferWornArmorToFurniture(TESObjectREFR *apArmorFurniture, Actor &arWearer, TESObjectARMO &arPowerArmorObject) throw();

namespace PowerArmor {
// src: PC_PDB_2019 0x1409ce320
void ResetActorInPowerArmor(Actor &arWearer, bool abRemoveItems) {
  ObjectRefHandle harmorfurniture(BSUntypedPointerHandle_21_5_hNull);
  ExtraDataList_GetPowerArmorHandle(arWearer.spExtraList, harmorfurniture);
  NiPointer<TESObjectREFR> spfurnref;
  RefManager::GetSmartPointer(harmorfurniture, spfurnref);
  if (spfurnref.ptr) {
    spfurnref.ptr->spExtraList->Remove(0x35);
    spfurnref.ptr->Enable(true);
    spfurnref.ptr->DoResetInventory(false);
  }
  if (abRemoveItems) {
    TESObjectARMO *armor = GetPowerArmorArmorObject(arWearer, false);
    arWearer.DoSetEquipStateLocked(reinterpret_cast<TESBoundObject *>(armor), false);
    RemoveItemData data(reinterpret_cast<TESBoundObject *>(armor), 1, 0, 0);
    arWearer.DoRemoveItem(data);
    TransferWornArmorToFurniture(0, arWearer, *armor);
  }
  arWearer.spExtraList->Remove(0xbb);
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_ResetActorInPowerArmor

// @f4 0x1409cf550  game/ai/PowerArmor.cpp:2909
void PowerArmor_SyncFurnitureVisualsToInventory(void*, int, int, int);

void PowerArmor_HandleFurniture3DLoad(void* apArg1)
{
    PowerArmor_SyncFurnitureVisualsToInventory(apArg1, 0, 0, 0);
}

// @f4 0x1409cfa00  game/ai/PowerArmor.cpp:610
namespace ns_PowerArmor_GetMobilityCrippled {
struct ReferenceNode;

struct ReferenceSettings
{
    static const size_t TargetOffset = 0x190;

    ReferenceNode* GetTarget() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ReferenceNode* const*>(storage + TargetOffset);
    }
};

ReferenceSettings* BSTSingletonImplicit_ActorValue_QInstance();

struct AlignmentTest
{
    struct Operations
    {
        void (*reset)(AlignmentTest*);
        void (*update)(AlignmentTest*);
        float (*compareDirection)(AlignmentTest*, ReferenceNode*);
    };

    const Operations* operations;
};

struct Actor
{
    static const size_t AlignmentTestOffset = 0x58;

    bool PowerArmor_GetMobilityCrippled();
};

bool Actor::PowerArmor_GetMobilityCrippled()
{
    bool aligned = false;
    ReferenceSettings* settings = BSTSingletonImplicit_ActorValue_QInstance();
    char* storage = reinterpret_cast<char*>(this);
    const AlignmentTest::Operations* operations =
        *reinterpret_cast<const AlignmentTest::Operations* const*>(storage + AlignmentTestOffset);
    ReferenceNode* target = settings->GetTarget();
    AlignmentTest* test = reinterpret_cast<AlignmentTest*>(storage + AlignmentTestOffset);
    if (!(operations->compareDirection(test, target) > -0.99f))
        aligned = true;
    return aligned;
}
}   // namespace ns_PowerArmor_GetMobilityCrippled

// @f4 0x1409d03b0  game/ai/AIProcess.h:1380
namespace ns_PowerArmor_lambda_3e8e006e_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t PowerArmor_lambda_3e8e006e_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_3e8e006e_operator_call

// @f4 0x1409d03e0  game/ai/AIProcess.h:1395
namespace ns_PowerArmor_lambda_bce2b7a5_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t PowerArmor_lambda_bce2b7a5_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_bce2b7a5_operator_call

// @f4 0x1409d0430  game/ai/PowerArmor.cpp:113
namespace ns_PowerArmor_ResetModLimbConditionActorValues {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" uint64_t pModLimbConditionActorValuesA;
extern "C" uint64_t pModLimbConditionActorValuesA_1;
extern "C" uint64_t pModLimbConditionActorValuesA_2;
extern "C" uint64_t pModLimbConditionActorValuesA_3;
extern "C" uint64_t pModLimbConditionActorValuesA_4;
extern "C" uint64_t pModLimbConditionActorValuesA_5;

extern "C" void PowerArmor_ResetModLimbConditionActorValues()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA_1 = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA_2 = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA_3 = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA_4 = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    pModLimbConditionActorValuesA_5 = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace ns_PowerArmor_ResetModLimbConditionActorValues

// @f4 0x1409d04c0  game/ai/PowerArmor.cpp:162
namespace ns_CompareObjectFormTypes {
// Match test for the inventory search of the power armor code: the same form, or two forms of the same type.
bool CompareObjectFormTypes(const TESForm* apObj1, const TESForm* apObj2)
{
    return apObj1 == apObj2 || (apObj1 && apObj2 && apObj1->cFormType == apObj2->cFormType);
}
}   // namespace ns_CompareObjectFormTypes

// @f4 0x1409d04f0  game/ai/PowerArmor.cpp:165
namespace ns_CompareObjects {
// Same code as 0x14042f280 (matched). Original name unknown.
bool CompareObjects(const void* apObj1, const void* apObj2)
{
    return apObj1 == apObj2;
}
}   // namespace ns_CompareObjects

// @f4 0x1409d0500  game/ai/PowerArmor.cpp:174
namespace ns_GetArmorDamageResistance {

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T* operator->() const { return current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> DamageTypeArray;


class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pBlockBashData;
        void* pKeywords;
        DamageTypeArray* pDamageTypesA;
        DamageTypeArray* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        unsigned int uiValue;
        unsigned int uiHealth;
        unsigned int eStaggerRating;
        unsigned short usRating;
        unsigned short usIndex;
    };

    unsigned short GetArmorRating(const InstanceData* apData) const { return apData ? apData->usRating : data.usRating; }

    unsigned char pad000[0x250];
    InstanceData data;
};

class HitData
{
public:
    unsigned char pad00[0x88];
    DamageTypeArray* pDamageTypesA;
};

// `anonymous namespace'::GetArmorDamageResistance (PowerArmor.cpp): the armor rating of the armor instance
// plus its resistance to each damage type of the hit.
// src: PC_PDB_2019 0x1409d0500
float GetArmorDamageResistance(const HitData& arHitData, TESObjectARMO& arArmorObj, const TESObjectARMO::InstanceData& arArmorInstance)
{
    float fResistance = arArmorObj.GetArmorRating(&arArmorInstance);
    if (const DamageTypeArray* pHitTypes = arHitData.pDamageTypesA)
    {
        DamageTypeArray::const_iterator pHit = pHitTypes->begin();
        DamageTypeArray::const_iterator pHitEnd = pHitTypes->end();
        for (; pHit != pHitEnd; ++pHit)
        {
            TESForm* pDamageType = pHit->first;
            if (const DamageTypeArray* pResistTypes = arArmorInstance.pDamageTypesA)
            {
                DamageTypeArray::const_iterator pResist = pResistTypes->begin();
                DamageTypeArray::const_iterator pResistEnd = pResistTypes->end();
                for (; pResist != pResistEnd; ++pResist)
                {
                    bool bContinue = true;   // ForEach-style result: stop after the first matching entry
                    if (pDamageType == pResist->first)
                    {
                        fResistance += pResist->second.i;
                        bContinue = false;
                    }
                    if (!bContinue)
                        break;
                }
            }
        }
    }
    return fResistance;
}
}   // namespace ns_GetArmorDamageResistance

// @f4 0x1409d05b0  game/ai/PowerArmor.cpp:196
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PowerArmor_lambda_df568f18_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1409d0640  game/ai/PowerArmor.cpp:184
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* PowerArmor_lambda_f1e13723_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}

// @f4 0x1409d0660  game/ai/PowerArmor.cpp:184
// src: reasoned name. A visitor adding a count to a float total when it meets the wanted object.
struct CountAdder {
    void** wanted;  // 00
    float* total;   // 08
    bool* found;    // 10
};

// src: reasoned name (one instance of a visitor template). For the wanted object, adds the count to the total and
// marks it found; asks for the next object until found.
bool PowerArmor_lambda_f1e13723_operator_call(CountAdder* adder, void* object, uint32_t count)
{
    if (*adder->wanted == object) {
        *adder->total += static_cast<float>(count);
        *adder->found = true;
    }
    return *adder->found == false;
}

// @f4 0x1409d0ae0  game/ai/PowerArmor.cpp:257
namespace ns_PowerArmor_lambda_e1854635_operator_call {
struct BGSKeywordForm
{
    virtual void vf0();
    virtual bool GetFormComponentType(void*, bool);
};

extern "C" void* PowerArmor_GetArmorKeyword();
unsigned char TESObjectARMO_Protects(__int64, __int64, int);
int BGSInventoryItem_ForEachStack_lambda_f3bea1f7(__int64, __int64);

int PowerArmor_lambda_e1854635_operator_call(__int64 self, __int64 arEquippedItem)
{
    int result;
    struct { __int64 q[5]; } lframe;
    __int64 obj;
    __declspec(align(16)) __int64 parmorObj;
    unsigned char ok1;
    unsigned int zero;
    __int64 p0;
    __int64 vtbl;
    __int64 avInfo;
    __int64 armor;
    unsigned char ok2;
    __int64 f8;
    __int64 framePtr;
    int uistackcount;
    __int64 f16;
    __int64 armorAddr;
    __int64 countAddr;
    __int64 f24;

    obj = *(__int64*)arEquippedItem;
    if (obj != 0) {
        if (*(unsigned char*)(obj + 26) == 29) {
            parmorObj = obj;
            ok1 = ((BGSKeywordForm*)(parmorObj + 528))->GetFormComponentType(PowerArmor_GetArmorKeyword(), false);
            if (ok1 != 0) {
                p0 = *(__int64*)(self);
                zero = 0;
                vtbl = *(__int64*)(p0);
                avInfo = *(__int64*)(vtbl + 256);
                armor = parmorObj;
                ok2 = TESObjectARMO_Protects(armor, avInfo, (int)zero);
                if (ok2 != 0) {
                    f8 = *(__int64*)(self + 8);
                    framePtr = (__int64)&lframe;
                    uistackcount = 0;
                    *(__int64*)((char*)&lframe) = f8;
                    f16 = *(__int64*)(self + 16);
                    *(__int64*)((char*)&lframe + 8) = f16;
                    armorAddr = (__int64)&parmorObj;
                    *(__int64*)((char*)&lframe + 16) = armorAddr;
                    countAddr = (__int64)&uistackcount;
                    *(__int64*)((char*)&lframe + 24) = countAddr;
                    f24 = *(__int64*)(self + 24);
                    *(__int64*)((char*)&lframe + 32) = f24;

                    BGSInventoryItem_ForEachStack_lambda_f3bea1f7(arEquippedItem, framePtr);
                    result = 0;
                    goto exit_fn;
                }
            }
        }
    }
    result = 1;
exit_fn:
    return result;
}
}   // namespace ns_PowerArmor_lambda_e1854635_operator_call

// @f4 0x1409d1130  game/ai/PowerArmor.cpp:392
namespace ns_PowerArmor_lambda_24d552ec_operator_call {
typedef unsigned char (*Callback)(__int64, __int64, int);
__int64 PowerArmor_GetArmorKeyword(__int64, __int64, int);
void BSTArray_Add_TESObjectARMO(__int64, __int64, int);

int PowerArmor_lambda_24d552ec_operator_call(__int64 obj, __int64 arEquippedItem)
{
    __int64 ptr;
    unsigned int value;
    __int64 ptr2;
    unsigned int index;
    unsigned char flag;
    ptr = *(__int64*)arEquippedItem;
    if (*(unsigned char*)(ptr + 0x1a) == 29) {
        value = *(int*)((char*)*(__int64*)obj + 0x14);
        if (*(int*)(ptr + 0x14) != (int)value) {
            if (((Callback)*(__int64*)((char*)*(__int64*)(ptr + 0x210) + 8))(ptr + 528, PowerArmor_GetArmorKeyword(obj, arEquippedItem, value), 0) != 0) {
                ptr2 = *(__int64*)(arEquippedItem + 8);
                index = 0;
                again:
                if (ptr2 != 0) {
                    flag = (*(unsigned char*)(ptr2 + 0x24) & 7) != 0;
                    if (flag == 0) {
                        ++index;
                    }
                    ptr2 = *(__int64*)(ptr2 + 0x10);
                    if (flag == 0) goto again;
                }
                BSTArray_Add_TESObjectARMO(*(__int64*)(obj + 8), *(__int64*)arEquippedItem, index);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_24d552ec_operator_call

// @f4 0x1409d13d0  game/ai/PowerArmor.cpp:438
class LinkedObject;
class ComputedValue;

ComputedValue* PowerArmor_GetPowerArmorRace(void* object);                       // computes a value for the object
void* ExtraDataList_SetPowerArmorRace(LinkedObject* linked, ComputedValue* value);  // applies it to the linked object

// src: reasoned name. An object with a linked object at +0x100.
struct LinkOwner {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. Computes the owner's value and applies it to its linked object.
void* PowerArmor_InitializePowerArmorRaceExtra(LinkOwner* owner)
{
    ComputedValue* value = PowerArmor_GetPowerArmorRace(owner);
    return ExtraDataList_SetPowerArmorRace(owner->linked, value);
}

// @f4 0x1409d1400  game/ai/PowerArmor.cpp:448
namespace ns_PowerArmor_GetFirstRequiredItem {
// src: PC_PDB_2019 0x1409d1400




namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data) + size;
    }
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
};

namespace PowerArmor
{
    TESForm* GetFirstRequiredItem(BGSConstructibleObject& arConstructObject);
}

TESForm* PowerArmor::GetFirstRequiredItem(BGSConstructibleObject& arConstructObject)
{
    TESForm* result = 0;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* requiredItems =
        arConstructObject.pRequiredItemA;
    if (requiredItems)
    {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = requiredItems->begin();
        if (it != requiredItems->end())
        {
            result = it->first;
        }
    }
    return result;
}
}   // namespace ns_PowerArmor_GetFirstRequiredItem

// @f4 0x1409d1440  game/ai/PowerArmor.cpp:454
void* PowerArmor_lambda_0b2ee2bb_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1409d1450  game/ai/PowerArmor.cpp:451
// src: reasoned name. Stores the value through the held pointer and returns 0.
uint32_t PowerArmor_lambda_0b2ee2bb_operator_call(void*** holder, void* value)
{
    **holder = value;
    return 0;
}

// @f4 0x1409d1460  game/ai/PowerArmor.cpp:463
namespace ns_PowerArmor_GetItemRequiredToConstructMod {
class TESForm {
public: unsigned char base[0x10];unsigned int flags,formID;unsigned short unknown;unsigned char formType;unsigned char reserved[5];
 inline bool IsDeleted() const {return (flags>>5)&1;}
};
class TESBoundObject:public TESForm {};
class BGSConstructibleObject:public TESForm {public:unsigned char components[0x60-sizeof(TESForm)];TESForm* created;};
namespace BGSMod {namespace Attachment {class Mod:public TESForm {};}}
template<class T,class A> class BSTArray:public A,public BSTArrayBase {
public:inline T* begin(){if(size==0) return 0;return static_cast<T*>(data);}
 inline T* end(){if(size==0) return 0;return static_cast<T*>(data)+size;}
};
class TESDataHandler {public:unsigned char forms[0xdd0];BSTArray<BGSConstructibleObject*,BSTArrayHeapAllocator> recipes;};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
namespace PowerArmor {
TESForm* GetFirstRequiredItem(BGSConstructibleObject&);
struct RequiredItemFinder {
 const BGSMod::Attachment::Mod& mod;
 TESBoundObject* result;
 inline int operator()(BGSConstructibleObject* recipe) {
  if(!recipe) return 1;
  if(recipe->formType==0x8f && !recipe->IsDeleted() && recipe->created && recipe->created->formID==mod.formID) {
   TESForm* item=GetFirstRequiredItem(*recipe);
   if(item) result=static_cast<TESBoundObject*>(item);
  }
  return result==0;
 }
};
// src: PC_PDB_2019 0x1409d1460
TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& arMod)
{
 RequiredItemFinder find={arMod,0};
 for(BGSConstructibleObject* recipe:BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes) {
  if(!find(recipe)) break;
 }
 return find.result;
}
}
}   // namespace ns_PowerArmor_GetItemRequiredToConstructMod

// @f4 0x1409d1540  game/ai/PowerArmor.cpp:466
uint64_t PowerArmor_GetFirstRequiredItem(uint64_t, uint64_t, uint64_t);

struct ObservedLayout2 {
    uint8_t unknown0[16];
    uint32_t field10;
    uint8_t unknown14[6];
    uint8_t field1a;
    uint8_t unknown1b[69];
    uint64_t field60;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t PowerArmor_lambda_af355c13_operator_call(const ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        const uint8_t value141 = typed2->field1a;
        if (!(value141 != 0x8f)) {
            const uint32_t value201 = typed2->field10;
            if (!((static_cast<uint8_t>((value201 >> 5)) & 1) != 0)) {
                const uint64_t value301 = typed2->field60;
                if (!(value301 == 0)) {
                    const uint64_t value391 = typed1->field0;
                    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(value391 + 0x14);
                    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value301 + 0x14);
                    if (!(value451 != value421)) {
                        const uint64_t callResult541 = PowerArmor_GetFirstRequiredItem(reinterpret_cast<uintptr_t>(typed2), reinterpret_cast<uintptr_t>(typed2), value301);
                        if (!(callResult541 == 0)) {
                            const uint64_t value641 = typed1->field8;
                            *reinterpret_cast<uint64_t*>(value641) = callResult541;
                        }
                    }
                }
            }
        }
    }
    const uint64_t value711 = typed1->field8;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(value711);
    return static_cast<uint8_t>(value771 == static_cast<uint64_t>(0));
}

// @f4 0x1409d15b0  game/ai/PowerArmor.cpp:551
namespace ns_PowerArmor_lambda_2bab55ca_operator_call {
class BGSKeywordForm
{
public:
    virtual void v0();
    virtual bool Check(void* arg, int flag);
};

struct Object
{
    char pad00[0x210];
    BGSKeywordForm checker;  // 0x210
};

struct ObjectArray : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18
};

struct Collector
{
    ObjectArray* array;

    int PowerArmor_lambda_2bab55ca_operator_call(Object* object);
};

void* PowerArmor_GetFrameKeyword() throw();

int Collector::PowerArmor_lambda_2bab55ca_operator_call(Object* apForm)
{
    if (apForm->checker.Check(PowerArmor_GetFrameKeyword(), 0))
    {
        ObjectArray* a = array;
        uint32_t capacity = a->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
        uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(Object*));
        if (index != 0xffffffff)
        {
            Object** slot = (Object**)a->data + index;
            if (slot)
                *slot = apForm;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_2bab55ca_operator_call

// @f4 0x1409d1680  game/ai/PowerArmor.cpp:562
namespace ns_PowerArmor_lambda_0b2b5b05_operator_call {
extern "C" void BGSKeywordForm_ForEachKeyword_lambda_310473cb(void* self, void* args);

struct Cls {
    void* unk00;
    void* unk08;
    char* unk10;
};

extern "C" bool PowerArmor_lambda_0b2b5b05_operator_call(Cls* self, uint8_t* apFrameArmor)
{
    struct {
        void* a;
        void* b;
        uint8_t** c;
        void* d;
    } args;
    args.a = self->unk00;
    args.b = self->unk08;
    args.c = &apFrameArmor;
    args.d = self->unk10;
    BGSKeywordForm_ForEachKeyword_lambda_310473cb(apFrameArmor + 0x208, &args);
    return *self->unk10 == 0;
}
}   // namespace ns_PowerArmor_lambda_0b2b5b05_operator_call

// @f4 0x1409d1700  game/ai/PowerArmor.cpp:587
namespace ns_PowerArmor_lambda_37cea51c_operator_call {
struct Form;
struct SceneObject;
struct FormList;
struct SceneChildren;

struct SceneLookup
{
    FormList* const* allowedForms;
    bool* found;
    SceneObject** matchedObject;
};

struct SceneVisitor : SceneLookup
{
    SceneObject* const* candidate;

    SceneVisitor(const SceneLookup& lookup, SceneObject* const& object)
        : SceneLookup(lookup), candidate(&object)
    {
    }
};

void BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(SceneChildren* children, const SceneVisitor& visitor);

struct SceneObject
{
    SceneChildren& Children()
    {
        return *reinterpret_cast<SceneChildren*>(reinterpret_cast<char*>(this) + 0x208);
    }
};

bool PowerArmor_lambda_37cea51c_operator_call(const SceneLookup& lookup, SceneObject* apFrameArmor)
{
    SceneVisitor visitor(lookup, apFrameArmor);
    BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(&apFrameArmor->Children(), visitor);
    return !*lookup.found;
}
}   // namespace ns_PowerArmor_lambda_37cea51c_operator_call

// @f4 0x1409d1780  game/ai/PowerArmor.cpp:564
namespace ns_PowerArmor_lambda_310473cb_operator_call {
class TESForm;
class BGSKeyword;

BGSKeyword* PowerArmor_GetFrameKeyword();                                 // returns the global keyword form if it is set
bool TESObjectREFR_WornHasKeyword(TESForm* a_form, BGSKeyword* a_keyword);  // keyword test on a form

// src: reasoned name; per-keyword visitor that takes the first keyword (other than the global one)
// the form has, writes the paired value out and stops the walk
struct FindFirstMatchingKeywordFunctor
{
    TESForm* form;       // 00
    void** result;       // 08
    void** value;        // 10
    bool* found;         // 18

    bool operator()(BGSKeyword* a_keyword);
};

bool FindFirstMatchingKeywordFunctor::operator()(BGSKeyword* a_keyword)
{
    if (a_keyword != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(form, a_keyword)) {
        *result = *value;
        *found = true;
    }
    return !*found;
}
}   // namespace ns_PowerArmor_lambda_310473cb_operator_call

// @f4 0x1409d1800  game/ai/PowerArmor.cpp:589
namespace ns_PowerArmor_lambda_0eff4c80_operator_call {
// addr: 0x1409d1800
// src: public symbol PC_PDB_2019 0x1409d1800
// lambda operator()(apKeyword)

class BGSKeywordForm {
public:
    virtual void vf0();
    virtual bool Matches(void* apKeyword, int a2);
};

struct Entry {
    char pad[0x1a];
    uint8_t type;
    char pad2[0x210 - 0x1b];
    BGSKeywordForm list;
};

struct Holder {
    char pad[0x20];
    Entry** data;
    char pad2[8];
    uint32_t size;
    bool empty() /* size test */ { return size == 0; }
    Entry** begin() /* first slot */ { if (empty()) return 0; return data; }
    Entry** end() /* past last slot */ { if (empty()) return 0; return data + size; }
};

struct Lambda {
    Holder** holder;
    bool* found;
    void** out;
    void** src;

};

uint32_t PowerArmor_lambda_0eff4c80_operator_call(Lambda* self, void* apKeyword) {
    Holder& h = **self->holder;
    bool r = false;
    Entry** it = h.begin();
    Entry** end = h.end();
    for (; it != end; ++it) {
        Entry* e = *it;
        if (e->type == 0x1d && e->list.Matches(apKeyword, 0)) {
            r = true;
            break;
        }
    }
    *self->found = r;
    if (*self->found) {
        *self->out = *self->src;
    }
    return !*self->found;
}
}   // namespace ns_PowerArmor_lambda_0eff4c80_operator_call

// @f4 0x1409d18c0  game/ai/PowerArmor.cpp:627
namespace ns_PowerArmor_GetBatteryObject {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct BGSInventoryList {
    char pad00[0x68];
    uint32_t count;             // 0x68
};

struct TESObjectREFR {
    char pad00[0xf8];
    BGSInventoryList* inner;     // 0xf8

    void* PowerArmor_GetBatteryObject();
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void* PowerArmor_GetBatteryKeyword() throw();
int TESObjectREFR_GetKeywordItemCount(TESObjectREFR* target, void* context, uint32_t a, uint32_t b, ScrapPtrArray* out) throw();

void* TESObjectREFR::PowerArmor_GetBatteryObject()
{
    void* result = 0;
    TESObjectREFR* target = 0;
    if (inner && inner->count != 0)
        target = this;

    ScrapPtrArray batteryList;
    batteryList.heap = 0;
    batteryList.data = 0;
    batteryList.capacity = 0;
    BSTArrayBase_ctor(&batteryList.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&batteryList);
        BSTArrayBase_InitialReserve(&batteryList.entries, allocate, 1, sizeof(void*));
    }

    if (target)
    {
        if (TESObjectREFR_GetKeywordItemCount(target, PowerArmor_GetBatteryKeyword(), NO_FORM, 0, &batteryList))
            result = *batteryList.data;
    }
    if (batteryList.data)
    {
        batteryList.Deallocate();
        batteryList.entries.size = 0;
    }
    BSTArrayBase_dtor(&batteryList.entries);
    return result;
}
}   // namespace ns_PowerArmor_GetBatteryObject

// @f4 0x1409d19a0  game/ai/PowerArmor.cpp:658
namespace ns_PowerArmor_RestoreBattery {
struct ActorValueInfo;

// Field names and order from the game's type information. // src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
bool Actor_IsActorValueDamaged(Actor* arWearer, const ActorValueInfo* arInfo);
void Actor_HandleRestoreActorValue(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);
bool Actor_UpdateRegenDelay(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);

// PowerArmor::RestoreBattery  // src: PDB 1.10.155
void PowerArmor_RestoreBattery(Actor& arWearer, float afDelta)
{
	ActorValue* values = BSTSingletonImplicit_ActorValue_QInstance();
	bool updated = Actor_UpdateRegenDelay(&arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	values = BSTSingletonImplicit_ActorValue_QInstance();
	if (Actor_IsActorValueDamaged(&arWearer, values->pPOWER_ARMOR_BATTERY) && !updated)
	{
		values = BSTSingletonImplicit_ActorValue_QInstance();
		Actor_HandleRestoreActorValue(&arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	}
}
}   // namespace ns_PowerArmor_RestoreBattery

// @f4 0x1409d1a20  game/ai/PowerArmor.cpp:671
namespace ns_PowerArmor_GetInventoryObjectFirstStackExtra {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x8];
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void InventoryInterface_Handle_ctor_TESBoundObject(uint8_t*, uint64_t, void*);
void InventoryInterface_Handle_dtor(uint8_t*);  // TableId_Lookup (src: f4decomp symbol map)
Object* BGSInventoryInterface_RequestInventoryItem(uint64_t, uint8_t*);  // BGSInventoryInterface::RequestInventoryItem (src: PDB 1.10.155)
bool TESObjectREFR_MakeInventoryChanges(void*);  // TESObjectREFR::MakeInventoryChanges (src: PDB 1.10.155)
uint64_t TESObjectREFR_GetHandle(void*, uint8_t*);

namespace PowerArmor {
    void* GetInventoryObjectFirstStackExtra(void*, void*);
}

// src: PDB 1.10.155 (function name, parameter names)
void* PowerArmor::GetInventoryObjectFirstStackExtra(void* arRef, void* arObject)
{
    bool flag;
    uint64_t value;
    Object* object2;
    void* entry;
    uint8_t hitem[8];
    uint8_t index[8];

    entry = NULL;
    flag = TESObjectREFR_MakeInventoryChanges(arRef);
    if (flag)
    {
        value = TESObjectREFR_GetHandle(arRef, index);
        InventoryInterface_Handle_ctor_TESBoundObject(hitem, value, arObject);
        object2 = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem);
        if (object2 != NULL)
        {
            entry = object2->unknown008->unknown018;
        }
        InventoryInterface_Handle_dtor(hitem);
    }
    return entry;
}
}   // namespace ns_PowerArmor_GetInventoryObjectFirstStackExtra

// @f4 0x1409d1aa0  game/ai/PowerArmor.cpp:690
namespace ns_PowerArmor_RepositionFurnitureOnExit {
// src: PC_PDB_2019 0x1409d1aa0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
};

class TESWorldSpace;

class NiAVObject {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual NiAVObject* vfn06(); // +0x30

    uint8_t unk08[0x108 - 0x08];
    union {
        uint64_t uiFlags;
        struct {
            uint64_t unk0_13 : 14;
            uint64_t bBit14 : 1;
        };
    }; // +0x108
    uint8_t unk110[0x1A0 - 0x110];
    float f1A0; // +0x1A0
    float f1A4; // +0x1A4
    uint8_t unk1A8[0x1B4 - 0x1A8];
    float f1B4; // +0x1B4
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3& arPos);
    void SetAngleOnReferenceZ(float afAngle);
    TESWorldSpace* GetWorldspace();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);

    virtual void vfn00(); virtual void vfn01(); virtual void vfn02(); virtual void vfn03();
    virtual void vfn04(); virtual void vfn05(); virtual void vfn06(); virtual void vfn07();
    virtual void vfn08(); virtual void vfn09(); virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34(); virtual void vfn35();
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42(); virtual void vfn43();
    virtual void vfn44(); virtual void vfn45(); virtual void vfn46(); virtual void vfn47();
    virtual void vfn48(); virtual void vfn49(); virtual void vfn50(); virtual void vfn51();
    virtual void vfn52(); virtual void vfn53(); virtual void vfn54(); virtual void vfn55();
    virtual void vfn56(); virtual void vfn57(); virtual void vfn58(); virtual void vfn59();
    virtual void vfn60(); virtual void vfn61(); virtual void vfn62(); virtual void vfn63();
    virtual void vfn64(); virtual void vfn65(); virtual void vfn66(); virtual void vfn67();
    virtual void vfn68(); virtual void vfn69(); virtual void vfn70(); virtual void vfn71();
    virtual void vfn72(); virtual void vfn73(); virtual void vfn74(); virtual void vfn75();
    virtual void vfn76(); virtual void vfn77(); virtual void vfn78(); virtual void vfn79();
    virtual void Update3DPosition(bool abWarp); // +0x280 (80)
    virtual void vfn81(); virtual void vfn82(); virtual void vfn83(); virtual void vfn84();
    virtual void vfn85(); virtual void vfn86(); virtual void vfn87(); virtual void vfn88();
    virtual void vfn89(); virtual void vfn90(); virtual void vfn91(); virtual void vfn92();
    virtual void vfn93(); virtual void vfn94(); virtual void vfn95(); virtual void vfn96();
    virtual void vfn97(); virtual void vfn98(); virtual void vfn99(); virtual void vfn100();
    virtual void vfn101(); virtual void vfn102(); virtual void vfn103(); virtual void vfn104();
    virtual void vfn105(); virtual void vfn106(); virtual void vfn107(); virtual void vfn108();
    virtual void vfn109(); virtual void vfn110(); virtual void vfn111(); virtual void vfn112();
    virtual void vfn113(); virtual void vfn114(); virtual void vfn115(); virtual void vfn116();
    virtual void vfn117(); virtual void vfn118(); virtual void vfn119(); virtual void vfn120();
    virtual void vfn121(); virtual void vfn122(); virtual void vfn123(); virtual void vfn124();
    virtual void vfn125(); virtual void vfn126(); virtual void vfn127(); virtual void vfn128();
    virtual void vfn129(); virtual void vfn130(); virtual void vfn131(); virtual void vfn132();
    virtual void vfn133(); virtual void vfn134(); virtual void vfn135(); virtual void vfn136();
    virtual void vfn137(); virtual void vfn138(); virtual void vfn139();
    virtual NiAVObject* Get3D(); // +0x460 (140)
    virtual void vfn141(); virtual void vfn142(); virtual void vfn143(); virtual void vfn144();
    virtual void vfn145(); virtual void vfn146(); virtual void vfn147(); virtual void vfn148();
    virtual void vfn149(); virtual void vfn150(); virtual void vfn151(); virtual void vfn152();
    virtual void vfn153(); virtual void vfn154(); virtual void vfn155(); virtual void vfn156();
    virtual void vfn157(); virtual void vfn158(); virtual void vfn159(); virtual void vfn160();
    virtual void vfn161(); virtual void vfn162(); virtual void vfn163(); virtual void vfn164();
    virtual void vfn165(); virtual void vfn166(); virtual void vfn167(); virtual void vfn168();
    virtual void vfn169(); virtual void vfn170(); virtual void vfn171(); virtual void vfn172();
    virtual void vfn173(); virtual void vfn174(); virtual void vfn175(); virtual void vfn176();
    virtual void vfn177(); virtual void vfn178(); virtual void vfn179(); virtual void vfn180();
    virtual void vfn181(); virtual void vfn182(); virtual void vfn183(); virtual void vfn184();
    virtual void vfn185(); virtual void vfn186(); virtual void vfn187(); virtual void vfn188();
    virtual void vfn189(); virtual void vfn190(); virtual void vfn191(); virtual void vfn192();
    virtual void vfn193(); virtual void vfn194(); virtual void vfn195(); virtual void vfn196();
    virtual void vfn197(); virtual void vfn198();
    virtual float vfn199(); // +0x638 (199)

    uint8_t unk08[0xB8 - 0x08];
    TESObjectCELL* pParentCell; // +0xB8
    uint8_t unkC0[0xD0 - 0xC0];
    NiPoint3 Location; // +0xD0
};

class Actor : public TESObjectREFR {
public:
    void DisableCollision() const;
};

namespace PowerArmor {

// src: PC_PDB_2019 0x1409d1aa0
void RepositionFurnitureOnExit(Actor& arWearer, TESObjectREFR& arFurniture)
{
    NiPoint3 pos = arWearer.Location;
    arWearer.DisableCollision();
    arFurniture.SetLocationOnReference(pos);
    arFurniture.SetAngleOnReferenceZ(arWearer.vfn199());
    NiAVObject* p3D = arFurniture.Get3D();
    if (p3D) {
        arFurniture.Update3DPosition(true);
        if (static_cast<uint8_t>(p3D->uiFlags >> 14) & 1) {
            NiAVObject* pParent = p3D->vfn06();
            if (pParent) {
                pParent->f1B4 = 1.0f;
                pParent->f1A4 = 1.0f;
                (&pParent->f1A0)[0] = 1.0f;
                pParent->uiFlags |= 0x2000000000ULL;
            }
        }
    }
    TESObjectCELL* pCell = arWearer.pParentCell;
    if (arFurniture.pParentCell != pCell) {
        TESObjectREFR::MoveRefToNewSpace(&arFurniture, pCell, arWearer.GetWorldspace());
    }
}

} // namespace PowerArmor
}   // namespace ns_PowerArmor_RepositionFurnitureOnExit

// @f4 0x1409d1fb0  game/ai/PowerArmor.cpp:741
namespace ns_PowerArmor_lambda_eaddc55d_operator_call {
class KindVisitContext;

// src: reasoned name. A form as seen here: its type byte at +0x1a.
struct TypedForm {
    char unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned name. A visitor holding its context.
struct FormTypeVisitor {
    KindVisitContext* context;  // 00
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(KindVisitContext* context, TypedForm** form);  // handles a form of the type

// src: reasoned name (one instance of a visitor template). Hands forms of type 0x1d to the context; always asks for
// the next one.
uint32_t PowerArmor_lambda_eaddc55d_operator_call(FormTypeVisitor* visitor, TypedForm** arItem)
{
    if ((*arItem)->formType == 0x1d) {
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(visitor->context, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_eaddc55d_operator_call

// @f4 0x1409d1ff0  game/ai/PowerArmor.cpp:749
namespace ns_PowerArmor_lambda_e4c18245_operator_call {
// The inline-buffer array's constructors and teardown.  src: traced callees
extern "C" void BSTArrayBase_ctor(void* arrayBase);
extern "C" void BSTArrayBase_dtor(void* arrayBase);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

// The allocator flags of a small array.  src: RTTI (class key)
struct BSTSmallArrayFlags {
    enum { kInlineBuffer = 0x80000000u };
};

// The inline-buffer allocator of a small array.  src: RTTI
template <class T, uint32_t N>
struct BSTSmallArrayHeapAllocator {
    uint32_t capacityAndFlags;  // 0x00
    uint32_t unknown004;        // 0x04
    union {
        T inlineBuffer[N];  // 0x08
        void* heapBlock;    // 0x08
    };
};

// An array whose first elements live inside the object.  src: reasoned name
template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<T, N> allocator;  // 0x00
    BSTArrayBase base;                           // 0x18

    T* data()
    {
        return (allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0
                   ? allocator.inlineBuffer
                   : static_cast<T*>(allocator.heapBlock);
    }
    T& operator[](uint32_t index) { return data()[index]; }
    uint32_t size() const { return base.size; }
};

// Starts an inline-buffer array: mark the buffer live and reset the count.
template <class T, uint32_t N>
inline void StartSmallArray(BSTSmallArray<T, N>* array)
{
    uint32_t& flags = array->allocator.capacityAndFlags;
    flags &= BSTSmallArrayFlags::kInlineBuffer;
    flags |= BSTSmallArrayFlags::kInlineBuffer;
    BSTArrayBase_ctor(&array->base);
}

// Tears an inline-buffer array down, releasing a heap block when there is one.
template <class T, uint32_t N>
inline void FinishSmallArray(BSTSmallArray<T, N>* array)
{
    if ((array->allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0 ||
        array->allocator.heapBlock != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}

// The reference the transfer applies to.  src: reasoned name
struct TESObjectREFR {
    void** vtable;  // 0x000
};

// The object that owns the reference.  src: reasoned name
struct QuickContainerOwner {
    void* reference;  // +0x000
};

// The source the transfer copies from.  src: reasoned name
struct TransferSource {
    void* entry;  // +0x00
};

// The parameters of one transfer.  src: reasoned name (same shape as the
// sibling HUDQuickContainer transfer)
struct ItemListArgs {
    BSTSmallArray<uint32_t, 4> items;  // 0x00
    void* entry;                       // 0x20
    int32_t value;                     // 0x28
    int32_t mode;                      // 0x2C
    void* unknown030;                  // 0x30
    void* unknown038;                  // 0x38
    void* unknown040;                  // 0x40
};

// Moves one quick-container entry onto the owner's reference.
// src: reasoned name
int PowerArmor_lambda_e4c18245_operator_call(QuickContainerOwner* self, TransferSource* arItem)
{
    ItemListArgs data;
    void* entry = arItem->entry;
    StartSmallArray(&data.items);
    data.entry = entry;

    data.value = 1;
    data.mode = 0;
    data.unknown030 = NULL;
    data.unknown038 = NULL;
    data.unknown040 = NULL;

    TESObjectREFR* ref = static_cast<TESObjectREFR*>(self->reference);
    int32_t ignored;
    reinterpret_cast<void(__fastcall*)(TESObjectREFR*, int32_t*, ItemListArgs*)>(
        ref->vtable[0x368 / sizeof(void*)])(ref, &ignored, &data);

    FinishSmallArray(&data.items);

    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_e4c18245_operator_call

// @f4 0x1409d20a0  game/ai/PowerArmor.cpp:804
namespace ns_PowerArmor_InitializeBatteryValue {
// src: PC_PDB_2019 0x1409d20a0

class TESObjectREFR;
class TESBoundObject;
class ActorValue;


class ActorValue {
public:
    char reserved[0x190];
    uint64_t index;
};

class BGSInventoryList {
public:
    char reserved[0x68];
    uint32_t count;
};

class TESObjectREFR {
public:
    char reserved[0xf8];
    BGSInventoryList* pInventoryList;
};

class TESBoundObject {
};

extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern const float real_bf800000;


class TESForm {
public:
    virtual ~TESForm();
    char reserved[0x50];
};

class ActorValueOwner {
public:
    virtual void unknown0() = 0;
    virtual void GetActorValue() = 0;
    virtual void GetPermanentActorValue() = 0;
    virtual void GetBaseActorValue() = 0;
    virtual void SetBaseActorValue() = 0;
    virtual void ModBaseActorValue() = 0;
    virtual void ModActorValue(int aMode, uint64_t aIndex, float aValue) = 0;
    virtual void GetModifier() = 0;
    virtual void RestoreActorValue() = 0;
    virtual void SetActorValue(uint64_t aIndex, float aValue) = 0;
};

class Actor : public TESForm, public ActorValueOwner {
};

namespace PowerArmor {
    TESBoundObject* GetBatteryObject(TESObjectREFR& aRef);
    const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& aRef, TESBoundObject& aObject);

    void InitializeBatteryValue(Actor& arActor, TESObjectREFR* apArmorFurniture)
    {
        TESBoundObject* pBattery = apArmorFurniture ? GetBatteryObject(*apArmorFurniture) : nullptr;
        float fHealth = 0.0f;
        float fFull = PowerArmor_fNewBatteryCapacity_uValue_str;
        ActorValue& rValue = BSTSingletonImplicit<ActorValue>::QInstance();
        arActor.SetActorValue(rValue.index, fFull);
        if (pBattery) {
            BGSInventoryList* pList = apArmorFurniture->pInventoryList;
            if (pList && pList->count) {
                const ExtraDataList* pExtra = GetInventoryObjectFirstStackExtra(*apArmorFurniture, *pBattery);
                if (pExtra) {
                    fHealth = pExtra->GetHealthPerc();
                    if (fHealth >= 0.0f) {
                        fFull = PowerArmor_fNewBatteryCapacity_uValue_str;
                        ActorValue& rValue2 = BSTSingletonImplicit<ActorValue>::QInstance();
                        arActor.ModActorValue(2, rValue2.index, fFull * fHealth - fFull);
                    }
                }
            }
        } else if (apArmorFurniture) {
            ActorValue& rValue3 = BSTSingletonImplicit<ActorValue>::QInstance();
            arActor.SetActorValue(rValue3.index, real_bf800000);
        }
    }
}
}   // namespace ns_PowerArmor_InitializeBatteryValue

// @f4 0x1409d2880  game/ai/PowerArmor.cpp:1025
namespace ns_PowerArmor_EventHandler_ProcessEvent_TESTriggerEnterEvent {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xe5];
    void* extraList;
};

struct Actor : TESForm {
};

inline Actor* AsActor(TESForm* form) { return form->formType == 0x41 ? static_cast<Actor*>(form) : 0; }

class ConditionCheck {
public:
    virtual void Unk00();
    virtual bool Evaluate(void* context, void* unused);
};

struct TESObjectREFR {
    uint8_t unk00[0x50];
    ConditionCheck check;
};

struct TESTriggerEnterEvent {
    TESObjectREFR* hTrigger;
    TESForm* hActionRef;
};

void* PowerArmor_GetPreventExitTriggerKeyword();
bool PowerArmor_QActorInPowerArmor(Actor* actor);
void ExtraDataList_SetCanExitPowerArmor(void* extraList, void* unused);

// Visitor: refreshes the target actor when the owner's condition passes; always continues.
uint32_t PowerArmor_EventHandler_ProcessEvent(void* unused, TESTriggerEnterEvent* arEvent) {
    TESObjectREFR* owner = arEvent->hTrigger;
    if (owner && arEvent->hActionRef) {
        if (owner->check.Evaluate(PowerArmor_GetPreventExitTriggerKeyword(), 0)) {
            if (AsActor(arEvent->hActionRef) && PowerArmor_QActorInPowerArmor(AsActor(arEvent->hActionRef))) {
                ExtraDataList_SetCanExitPowerArmor(arEvent->hActionRef->extraList, 0);
            }
        }
    }
    return Continue;
}
}   // namespace ns_PowerArmor_EventHandler_ProcessEvent_TESTriggerEnterEvent

// @f4 0x1409d2910  game/ai/PowerArmor.cpp:1038
namespace ns_PowerArmor_EventHandler_ProcessEvent_TESTriggerLeaveEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};





// The form part of a reference: the form type lies at 0x1a.  src: PC_PDB_2019 (TESForm)
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The keyword interface of a reference.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};


// src: PC_PDB_2019 (TESObjectREFR); only the members this function reads
class TESObjectREFR : public Unknown_Form, public IKeywordFormBase {
public:
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* pExtraList;

    // The reference as an actor (form type 0x41), or null.
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : nullptr; }
};

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference leaves a trigger.  src: PC_PDB_2019 (TESTriggerLeaveEvent)
struct TESTriggerLeaveEvent {
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

// The keyword the trigger must carry.
const BGSKeyword* PowerArmor_GetPreventExitTriggerKeyword();

namespace PowerArmor {

bool QActorInPowerArmor(const Actor& arActor);  // src: PC_PDB_2019 0x1409cc980

// src: PC_PDB_2019 (PowerArmor::EventHandler); only the sink this function belongs to is modelled
class EventHandler : public BSTEventSink<TESTriggerLeaveEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*);
};

// Lets an actor in power armor exit it again when it leaves a trigger that carries the keyword.
// src: PC_PDB_2019 0x1409d2910
BSEventNotifyControl EventHandler::ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*)
{
    TESObjectREFR* pTrigger = arEvent.hTrigger.get();
    if (pTrigger && arEvent.hActionRef.get() && pTrigger->HasKeyword(PowerArmor_GetPreventExitTriggerKeyword(), nullptr)
        && arEvent.hActionRef->AsActor() && QActorInPowerArmor(*arEvent.hActionRef->AsActor())) {
        arEvent.hActionRef->pExtraList->SetCanExitPowerArmor(true);
    }
    return BSEventNotify_Continue;
}

}
}   // namespace ns_PowerArmor_EventHandler_ProcessEvent_TESTriggerLeaveEvent

// @f4 0x1409d29a0  game/ai/PowerArmor.cpp:862
namespace ns_PowerArmor_EventHandler_AddListener {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct EventHandler {
    uint8_t sub00[8];
    uint8_t sub08[8];
    uint8_t sub10[8];
    BSSpinLock lock;
    int32_t uiUseCount;
    void AddListener();
};

extern "C" {
void TESObjectREFR_Events_RegisterForHit(void* p);
void TESObjectREFR_Events_RegisterForTriggerEnter(void* p);
void TESObjectREFR_Events_RegisterForTriggerLeave(void* p);
}

void EventHandler::AddListener() {
    LockGuard guard(&lock);
    if (uiUseCount == 0) {
        TESObjectREFR_Events_RegisterForHit(sub00);
        TESObjectREFR_Events_RegisterForTriggerEnter(sub08);
        TESObjectREFR_Events_RegisterForTriggerLeave(sub10);
    }
    ++uiUseCount;
}
}   // namespace ns_PowerArmor_EventHandler_AddListener

// @f4 0x1409d2a20  game/ai/PowerArmor.cpp:878
namespace ns_PowerArmor_EventHandler_RemoveListener {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);
extern "C" void TESObjectREFR_Events_UnregisterForHit(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTriggerEnter(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTriggerLeave(void* self);

struct EventHandler {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    BSSpinLock lock;
    uint32_t uiUseCount;
};

struct RefCount {
    volatile long unk00;
    volatile long refCount;
};

extern "C" void PowerArmor_EventHandler_RemoveListener(EventHandler* self)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);
    if (self->uiUseCount == 1) {
        TESObjectREFR_Events_UnregisterForHit(self);
        TESObjectREFR_Events_UnregisterForTriggerEnter(&self->unk08);
        TESObjectREFR_Events_UnregisterForTriggerLeave(&self->unk10);
    }
    --self->uiUseCount;
    if (lock != nullptr) {
        RefCount* rc = reinterpret_cast<RefCount*>(lock);
        long val = rc->refCount;
        long next = val - 1;
        if (next == 0) {
            rc->unk00 = next;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, next, val);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace ns_PowerArmor_EventHandler_RemoveListener

// @f4 0x1409d2aa0  game/ai/PowerArmor.cpp:897
namespace ns_PowerArmor_ApplyDamageToBatteryItem {
// addr: 0x1409d2aa0
// src: public symbol PC_PDB_2019 0x1409d2aa0
// PowerArmor::ApplyDamageToBatteryItem(arArmorFurniture, afBatteryHealth)

class TESBoundObject;
class TESObjectREFR;

extern TESBoundObject* PowerArmor_GetBatteryObject(TESObjectREFR* refr) throw();
extern bool TESObjectREFR_MakeInventoryChanges(TESObjectREFR* refr) throw();
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(TESObjectREFR* refr, TESBoundObject* item, void* cmp, void* wr, bool (*fn)(void*, void*), bool split) throw();
extern bool CompareObjectFormTypes(void*, void*);

extern const char BGSInventoryItem_CheckStackIDFunctor_vftable;
extern const char BGSInventoryItem_SetHealthFunctor_vftable;

class CheckStackIDFunctor {
public:
    const void* vptr;
    uint32_t stackID;
};

class SetHealthFunctor {
public:
    const void* vptr;
    bool shouldModify;
    bool shouldSplit;
    uint8_t pad0c[4];
    float health;
};

class BGSInventoryList {
public:
    uint8_t pad00[0x68];
    uint32_t count;
};

class TESObjectREFR {
public:
    uint8_t pad00[0xf8];
    BGSInventoryList* list;
};

void PowerArmor_ApplyDamageToBatteryItem(TESObjectREFR* arArmorFurniture, float afBatteryHealth) throw()
{
    TESBoundObject* battery = PowerArmor_GetBatteryObject(arArmorFurniture);
    BGSInventoryList* list = arArmorFurniture->list;
    if (list && list->count != 0 && battery) {
        if (TESObjectREFR_MakeInventoryChanges(arArmorFurniture)) {
            CheckStackIDFunctor findFirstStack;
            SetHealthFunctor setHealthFunctor;
            setHealthFunctor.health = afBatteryHealth;
            findFirstStack.vptr = &BGSInventoryItem_CheckStackIDFunctor_vftable;
            setHealthFunctor.vptr = &BGSInventoryItem_SetHealthFunctor_vftable;
            findFirstStack.stackID = 0;
            setHealthFunctor.shouldModify = true;
            setHealthFunctor.shouldSplit = true;
            TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(arArmorFurniture, battery, &findFirstStack, &setHealthFunctor, CompareObjectFormTypes, true);
        }
    }
}
}   // namespace ns_PowerArmor_ApplyDamageToBatteryItem

// @f4 0x1409d2b50  game/ai/PowerArmor.cpp:1057
namespace ns_GetEquippedObjectExtra {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void InventoryInterface_Handle_ctor_TESBoundObject(void* out, void* a, void* b);
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self, void* key);
extern "C" void BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(void* self, void* out);
extern "C" void InventoryInterface_Handle_dtor(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Key {
    void* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    void* unk10;
    void* unk18;
};

extern "C" void* GetEquippedObjectExtra(void* arActor, void* arg)
{
    void* result = nullptr;
    if (arg != nullptr) {
        uint8_t buf60[8];
        void* rax = TESObjectREFR_GetHandle(arActor, buf60);
        uint8_t key58[8];
        InventoryInterface_Handle_ctor_TESBoundObject(key58, rax, arg);
        void* found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key58);
        Key func;
        func.unk00 = nullptr;
        func.unk08 = 0;
        func.unk10 = arg;
        func.unk18 = nullptr;
        if (found != nullptr) {
            BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(found, &func);
            void* p = func.unk00;
            if (p != nullptr) {
                result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            }
        }
        InventoryInterface_Handle_dtor(key58);
    }
    return result;
}
}   // namespace ns_GetEquippedObjectExtra

// @f4 0x1409d2bf0  game/ai/PowerArmor.cpp:1082
namespace ns_GetEquippedObjectInstanceExtra {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Result;

struct Inner
{
    Result* BaseExtraList_GetExtraData(uint8_t id) throw();
};

struct Data
{
    char pad00[8];
    Inner inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock lock;   // 0x20
};

Data* GetEquippedObjectExtra() throw();

Result* GetEquippedObjectInstanceExtra()
{
    Data* d = GetEquippedObjectExtra();
    if (d)
    {
        Result* result;
        {
            BSAutoWriteLock guard(&d->lock);
            result = d->inner.BaseExtraList_GetExtraData(0x35);
        }
        return result;
    }
    return 0;
}
}   // namespace ns_GetEquippedObjectInstanceExtra

// @f4 0x1409d2d80  game/ai/PowerArmor.cpp:1279
namespace ns_PowerArmor_lambda_8a9b1853_operator_call {
extern "C" bool TESObjectARMO_Protects(void* a, void* b, uint32_t c);
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" bool BGSInventoryItem_Stack_HasKeyword(void* a, void* b, void* c);

struct Cls {
    void** unk00;
    uint32_t* unk08;
    uint8_t* unk10;
};

struct Sub {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" int PowerArmor_lambda_8a9b1853_operator_call(Cls* self, Sub** arItem)
{
    Sub* ptr = *arItem;
    if (ptr != nullptr && ptr->unk1a == 0x1d) {
        void** v = self->unk00;
        if (TESObjectARMO_Protects(ptr, *v, 0)) {
            if (*self->unk08 == 1U) {
                Sub* p = *arItem;
                void* rsi;
                if (p != nullptr) {
                    rsi = BGSKeywordForm_GetFormAsKeywordForm(p);
                } else {
                    rsi = nullptr;
                }
                void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arItem) + 8);
                void* rax = PowerArmor_GetArmorKeyword();
                bool r = BGSInventoryItem_Stack_HasKeyword(rbx, rax, rsi);
                *self->unk10 = r;
                return BSContainer::Stop;
            }
            *self->unk10 = 1;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_8a9b1853_operator_call

// @f4 0x1409d2e30  game/ai/PowerArmor.cpp:1327
namespace ns_LevelFurniture {
struct Matrix { float v0; float v1; float v2; float v3; float v4; float v5; float v6; float v7; float v8; float v9; float v10; float v11; };
struct Object { void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; Matrix matrix; };
struct TESObjectREFR {
    virtual void Method0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Method5();
    virtual void Method6();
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
    virtual void Method50();
    virtual void Method51();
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
    virtual void Method76();
    virtual void Method77();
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
    virtual void Method112();
    virtual void Method113();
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
    virtual void Method139();
    virtual Object* GetObject();
    void* SourceFiles;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* field70;
    void* field78;
    void* pPendingRegistersA_pBuffer;
    void* field88;
    void* field90;
    void* pPendingUnregistersA_pBuffer;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* pParentCell;
    void* fieldC0;
    float data_Angle_z;
};
void NiMatrix3_FromEulerAnglesZXY(Matrix*, float, float, float);
void TESObjectREFR_SetOrientation(TESObjectREFR*, Matrix*);
void LevelFurniture(TESObjectREFR* arFurniture)
{
    Object* object = arFurniture->GetObject();
    if (object) {
        Matrix rot;
        NiMatrix3_FromEulerAnglesZXY(&rot, arFurniture->data_Angle_z, 0.0f, 0.0f);
        object->matrix.v0 = rot.v0;
        object->matrix.v1 = rot.v1;
        object->matrix.v2 = rot.v2;
        object->matrix.v3 = rot.v3;
        object->matrix.v4 = rot.v4;
        object->matrix.v5 = rot.v5;
        object->matrix.v6 = rot.v6;
        object->matrix.v7 = rot.v7;
        object->matrix.v8 = rot.v8;
        object->matrix.v9 = rot.v9;
        object->matrix.v10 = rot.v10;
        object->matrix.v11 = rot.v11;
        TESObjectREFR_SetOrientation(arFurniture, &rot);
    }
}
}   // namespace ns_LevelFurniture

// @f4 0x1409d2f10  game/ai/PowerArmor.cpp:1346
namespace ns_MoveItemToPlayerInventory {
class TESObjectREFR;
class TESBoundObject;

// ITEM_ACQUIRE_TYPE  // src: PDB 1.10.155
enum ITEM_ACQUIRE_TYPE
{
    AQUIRE_TYPE_CONTAINER = 5
};

// ITEM_REMOVE_REASON  // src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_STORE_IN_CONTAINER = 4
};

// BSPointerHandle<TESObjectREFR>  // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int uiHandle;
};

// TESObjectREFR::RemoveItemData  // src: PDB 1.10.155
struct RemoveItemData
{
    // BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
    struct StackData
    {
        unsigned int uiCapacity : 31;            // 0x00
        unsigned int uiUsingInternalBuffer : 1;  // 0x00:31
        union
        {
            void* pExternal;                     // 0x08
            unsigned int uiStack[4];
        };
        BSTArrayBase base;                       // 0x18
    } stackData;                                 // 0x00

    TESBoundObject* pObject;                     // 0x20
    int iNumber;                                 // 0x28
    int eReason;                                 // 0x2c
    TESObjectREFR* pOtherContainer;              // 0x30
    void* pDropLoc;                              // 0x38
    void* pRotate;                               // 0x40
};

struct ScopedInventoryChangeMessageContext;

// PlayerCharacter::ScopedInventoryChangeMessageContext::ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* apThis, bool abFlag, bool abOther);

// PlayerCharacter::ScopedInventoryChangeMessageContext  // src: PDB 1.10.155
struct ScopedInventoryChangeMessageContext
{
    bool bSuppressMessages;
    bool bSuppressAudio;

    ScopedInventoryChangeMessageContext(bool abMessages, bool abAudio)
    {
        PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(this, abMessages, abAudio);
    }
};

// TESObjectREFR  // src: PDB 1.10.155
class TESObjectREFR
{
public:
    virtual void v00() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);  // src: PDB 1.10.155
};

// TESBoundObject  // src: PDB 1.10.155
class TESBoundObject
{
public:
    virtual void v00() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void IsBoundAnimObject() {}
    virtual void GetWaterType() {}
    virtual void IsAutoCalc() {}
    virtual void SetAutoCalc() {}
    virtual void v78() {}
    virtual void UnClone3D() {}
    virtual void IsMarker() {}
    virtual void IsOcclusionMarker() {}
    virtual void v82() {}
    virtual void IncRef() {}
    virtual void DecRef() {}
    virtual void LoadGraphics() {}
    virtual void CreateInstanceData() {}
    virtual void GetBaseInstanceData() {}
    virtual void GetAttachedMarkersVisible() {}
    virtual void SetAttachedMarkersVisible() {}
    virtual void QSupportsCountPerInstance() {}
    virtual void SetObjectVoiceType() {}
    virtual void GetObjectVoiceType() {}
    virtual void GetSoundForTag() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void GetActivateText() {}
    virtual void CalculateDoFavor() {}
    virtual void HandleRemoveItemFromContainer(TESObjectREFR* apFromContainer);  // src: PDB 1.10.155
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct ItemStackAllocatorFunctor
{
    const void* pVftable;
    RemoveItemData::StackData* pAllocator;
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];  // ItemStackAllocatorFunctor vftable  // src: PDB 1.10.155
extern TESObjectREFR* pPlayer_2;         // pPlayer.m_pObject  // src: PDB 1.10.155
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;                   // InventoryUpdateData::bSuppressInventoryUpdateMessages
                                             // src: PDB 1.10.155

// PlayerCharacter::ScopedInventoryChangeMessageContext::~ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* apThis);

// PlayerCharacter::AddPlayerAddItemEvent  // src: PDB 1.10.155
void PlayerCharacter_AddPlayerAddItemEvent(TESObjectREFR* apPlayer, TESBoundObject* apItem, TESObjectREFR* apPlayerAgain,
                   TESObjectREFR* apFromContainer, ITEM_ACQUIRE_TYPE aeAcquireType);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Deallocate(RemoveItemData::StackData* apAllocator);

// MoveItemToPlayerInventory: takes one item out of a container reference and hands it to the player.
// src: PDB 1.10.155
void MoveItemToPlayerInventory(TESObjectREFR* arFromContainerRef, TESBoundObject* arItem, unsigned int auiStackID)
{
    TESObjectREFR* arFromContainerRefa;
    ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, arItem, pPlayer_2, arFromContainerRef, AQUIRE_TYPE_CONTAINER);

    TESObjectREFR* pPlayer = pPlayer_2;   // pPlayer.m_pObject
    RemoveItemData data;

    data.stackData.uiCapacity = 0;
    data.stackData.uiUsingInternalBuffer |= 1;
    BSTArrayBase_ctor(&data.stackData.base);
    data.pOtherContainer = pPlayer;
    data.pObject = arItem;
    data.iNumber = 1;
    data.eReason = IRR_STORE_IN_CONTAINER;
    data.pDropLoc = nullptr;
    data.pRotate = nullptr;

    if (auiStackID != 0xFFFFFFFFu)
    {
        ItemStackAllocatorFunctor arFunctor;
        arFunctor.pVftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        arFunctor.pAllocator = &data.stackData;

        unsigned int uiIndex = data.stackData.base.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
            data.stackData.uiCapacity, sizeof(unsigned int));
        if (uiIndex != 0xFFFFFFFFu)
        {
            unsigned int* pElement = (data.stackData.uiUsingInternalBuffer ? data.stackData.uiStack
                                                                           : static_cast<unsigned int*>(data.stackData.pExternal)) + uiIndex;
            if (pElement != nullptr)
                *pElement = auiStackID;
        }
    }

    arFromContainerRef->RemoveItem(reinterpret_cast<BSPointerHandle*>(&arFromContainerRefa), &data);
    arItem->HandleRemoveItemFromContainer(arFromContainerRef);

    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    if (data.stackData.uiUsingInternalBuffer != 0 || data.stackData.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&data.stackData);
        data.stackData.base.size = 0;
    }
    BSTArrayBase_dtor(&data.stackData.base);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}
}   // namespace ns_MoveItemToPlayerInventory

// @f4 0x1409d3070  game/ai/PowerArmor.cpp:1367
namespace ns_RemoveModGeometry_NiNode {
struct Subject;
struct Entry;
struct VisitContext
{
    Subject** subject;
};

struct EntryArray
{
    void* allocator;
    Entry** entries;
    uint64_t capacity;
    uint32_t count;

    Entry** Iterator(uint32_t index) const
    {
        Entry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

uint32_t PowerArmor_lambda_c8558838_operator_call(VisitContext* context, Entry* entry);

void RemoveModGeometry_NiNode(Subject* apNode, const EntryArray* arMods)
{
    if (!apNode)
        return;

    VisitContext context = { &apNode };
    Entry** begin = arMods->Iterator(0);
    Entry** end = arMods->Iterator(arMods->count);
    for (Entry** entry = begin; entry != end; ++entry)
    {
        if (PowerArmor_lambda_c8558838_operator_call(&context, *entry) != 1)
            break;
    }
}
}   // namespace ns_RemoveModGeometry_NiNode

// @f4 0x1409d3260  game/ai/PowerArmor.cpp:1376
namespace ns_PowerArmor_lambda_0c6a0be4_operator_call {
// src: PC_PDB_2019 0x1409d3260 (declaration types; members are read and written at byte offsets)

extern uint8_t BSConnectPoint_ChildOrigin_TagS[];
uint32_t AddUnique_NiAVObject_BSScrapArrayAllocator(uint8_t*, uint8_t*);
uint8_t* BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint8_t* NiObjectNET_GetExtraData(uint8_t*, uint8_t*);

uint32_t PowerArmor_lambda_0c6a0be4_operator_call(uint64_t self, uint64_t pobj)
{
    uint8_t* a1_in = (uint8_t*)pobj;
    uint64_t v0;
    uint64_t v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint64_t t0;
    uint64_t r1;
    uint8_t* extraData;
    uint32_t t3;
    uint8_t* modFromID;
    uint64_t t5;
    uint32_t bSScrapArrayAllocator;
    uint64_t t7;
    uint64_t t8;
    uint32_t bSScrapArrayAllocator2;
    pobj = (uint64_t)a1_in;
    if (((uint64_t)a1_in != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1_in);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1_in);
        if ((r1 != (uint64_t)0)) {
            extraData = NiObjectNET_GetExtraData(a1_in, BSConnectPoint_ChildOrigin_TagS);
            if (((uint64_t)extraData != (uint64_t)0)) {
                t3 = *(uint32_t*)(extraData + 0x28);
                if ((t3 != 0)) {
                    modFromID = BGSObjectInstanceExtra_GetModFromID(t3);
                    if (((uint64_t)modFromID == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self)))) {
                        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8);
                        bSScrapArrayAllocator = AddUnique_NiAVObject_BSScrapArrayAllocator((uint8_t*)t5, (uint8_t*)&pobj);
                        if ((*(uint8_t*)(extraData + 0x2d) != (uint8_t)0x0)) {
                            t7 = *(uint64_t*)(extraData + 0x20);
                            pobj = t7;
                            if ((t7 != (uint64_t)0)) {
                                t8 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8);
                                bSScrapArrayAllocator2 = AddUnique_NiAVObject_BSScrapArrayAllocator((uint8_t*)t8, (uint8_t*)&pobj);
                                v0 = (uint64_t)bSScrapArrayAllocator2;
                            } else {
                                v0 = (uint64_t)0;
                            }
                            v1 = v0;
                        } else {
                            v1 = (uint64_t)bSScrapArrayAllocator;
                        }
                        v2 = (uint8_t*)v1;
                    } else {
                        v2 = modFromID;
                    }
                    v3 = v2;
                } else {
                    v3 = extraData;
                }
                v4 = extraData;
                v5 = v3;
            } else {
                v4 = 0;
                v5 = 0;
            }
            v6 = v4;
            v7 = v5;
        } else {
            v6 = a1_in;
            v7 = 0;
        }
        v8 = v6;
    } else {
        v8 = 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_0c6a0be4_operator_call

// @f4 0x1409d3310  game/ai/PowerArmor.cpp:1404
namespace ns_PowerArmor_lambda_e17eb040_operator_call {
typedef uint64_t (*MemberCallback_18)(uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t BGSMod_DetachParentsAddedByNode(uint64_t, uint64_t);
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t TaskQueueInterface_pInstance;

uint32_t PowerArmor_lambda_e17eb040_operator_call(uint64_t self, uint64_t apNodeToRemove)
{
    uint64_t spnodeToRemove;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(apNodeToRemove);
    (*reinterpret_cast<const MemberCallback_18*>(value101 + 0x168))(apNodeToRemove, 1);
    spnodeToRemove = apNodeToRemove;
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apNodeToRemove)->value);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value391);
    BGSMod_DetachParentsAddedByNode(reinterpret_cast<uintptr_t>(&spnodeToRemove), value471);
    const uint64_t value551 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueNodeDetach(value551, apNodeToRemove);
    const uint64_t value701 = spnodeToRemove;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<NiRefObject*>(value701)->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_e17eb040_operator_call

// @f4 0x1409d3390  game/ai/PowerArmor.cpp:1426
namespace ns_GetModConstructedByObject {
// src: reasoned name. What the request is given: the subject and where to put the answer.
struct SubjectAnswerContext {
    void* subject;  // 00
    void** answer;  // 08
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // the handler

void TESDataHandler_ForEachFormOfType_lambda_0676c622(void* handler, uint32_t request, SubjectAnswerContext* context);  // runs the request

// src: reasoned name. Runs request 0x8f for the subject and returns its answer (null when none).
void* GetModConstructedByObject(void* subject)
{
    void* answer = 0;
    SubjectAnswerContext context = {subject, &answer};
    TESDataHandler_ForEachFormOfType_lambda_0676c622(BSTSingletonSDMBase_pinstanceS_TESDataHandler, COBJ_ID, &context);
    return answer;
}
}   // namespace ns_GetModConstructedByObject

// @f4 0x1409d34a0  game/ai/PowerArmor.cpp:1510
namespace ns_PowerArmor_lambda_6471e187_operator_call {
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" void BGSObjectInstance_ctor_TESForm(void* out, void* self, uint32_t flags);
extern "C" void ActorEquipManager_EquipObject(void* a, void* b, void* c, uint32_t d, uint32_t e, void* f, uint8_t g, uint8_t h, uint8_t i, uint8_t j, uint8_t k);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct Out {
    uint8_t unk00[8];
    void* ptr;
};

extern "C" int PowerArmor_lambda_6471e187_operator_call(void** self, void** arItem)
{
    void* rsi = *arItem;
    if (rsi != nullptr && *(reinterpret_cast<uint8_t*>(rsi) + 0x1a) == 0x1d) {
        void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x210);
        void* rax = PowerArmor_GetArmorKeyword();
        bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8))(
            reinterpret_cast<uint8_t*>(rsi) + 0x210, rax, 0);
        if (ok) {
            Out out;
            BGSObjectInstance_ctor_TESForm(&out, rsi, 0);
            void* rdx = *self;
            void* rcx = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
            ActorEquipManager_EquipObject(rcx, rdx, &out, 0, 1, nullptr, 0, 0, 1, 0, 0);
            RefCounted* rc = static_cast<RefCounted*>(out.ptr);
            if (rc != nullptr) {
                if (_InterlockedDecrement(&rc->refCount) == 0) {
                    delete reinterpret_cast<BGSKeywordForm*>(rc);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_6471e187_operator_call

// @f4 0x1409d3590  game/ai/PowerArmor.cpp:1536
namespace ns_GetPowerArmorConditionProtectedByArmor {
typedef uint64_t (*Callback0R)(void);
extern uint8_t pModLimbConditionActorValuesA[];
extern uint64_t TESObjectARMO_Protects(uint64_t, uint64_t, uint64_t);
extern uint64_t BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(uint64_t, uint64_t);
extern uint64_t BGSBodyPartData_GetBodyPart_ActorValueInfo(uint64_t, uint64_t);
extern uint64_t TESRace_GetBodyPartData(uint64_t);

int64_t GetPowerArmorConditionProtectedByArmor(int64_t *arWearer,uint64_t arArmor)
{
  char value1;
  uint64_t value2;
  uint64_t bodyPartData;
  int64_t value4;
  int64_t *value5;
  int64_t value6;
  uint32_t index;

  value6 = 0;
  value2 = ((Callback0R)(*(uint64_t *)(*arWearer + 0x488)))();
  value2 = TESRace_GetBodyPartData((uint64_t)(value2));
  bodyPartData = TESRace_GetBodyPartData((uint64_t)(arWearer[0x83]));
  index = 0;
  value5 = (int64_t *)pModLimbConditionActorValuesA;
  do {
    if (value6 != 0) {
      return value6;
    }
    value4 = BGSBodyPartData_GetBodyPart_ActorValueInfo((uint64_t)(value2), (uint64_t)(*value5));
    value4 = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs((uint64_t)(bodyPartData), (uint64_t)(*(uint8_t *)(value4 + 0x115)));
    if ((value4 != 0) &&
       (value1 = (char)(TESObjectARMO_Protects((uint64_t)(arArmor), (uint64_t)(*(uint64_t *)(value4 + 0x100)), (uint64_t)(0))), value1 != '\0')) {
      value6 = *value5;
    }
    index = index + 1;
    value5 = value5 + 1;
  } while (index < 6);
  return value6;
}
}   // namespace ns_GetPowerArmorConditionProtectedByArmor

// @f4 0x1409d3650  game/ai/PowerArmor.cpp:1560
namespace ns_UnloadPowerArmorPreloadData {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct LockTarget {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Obj {
    uint8_t unk00[0x100];
    LockTarget* ptr100;
};

extern "C" void BaseExtraList_RemoveExtra_uchar(void* p, uint8_t flag);

void UnloadPowerArmorPreloadData(Obj* arWearer) {
    {
        LockTarget* t = arWearer->ptr100;
        AutoWriteLock guard(&t->lock20);
        BaseExtraList_RemoveExtra_uchar(t->data08, 0xcd);
    }
    {
        LockTarget* t = arWearer->ptr100;
        AutoWriteLock guard(&t->lock20);
        BaseExtraList_RemoveExtra_uchar(t->data08, 0xce);
    }
}
}   // namespace ns_UnloadPowerArmorPreloadData

// @f4 0x1409d3c20  game/ai/PowerArmor.cpp:1965
namespace ns_PowerArmor_lambda_f59a42b8_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object3* __restrict m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
    void* m20; // +0x20
    Object8* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

unsigned char BGSBipedObjectForm_FillsMatchingBipedSlots(void*, void*);
void* BGSBipedObjectForm_GetFormAsBipedObject(void*, Object2*, void*);
__declspec(noalias) void* BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(Object2*, void*);

int PowerArmor_lambda_f59a42b8_operator_call(Object* apArg1, Object2* arFurnitureItem)
{
    StackObj20 tmp;
    void* value = apArg1->m0;
    apArg1->m0->m0 = (Object4*)arFurnitureItem->m0;
    if (apArg1->m0->m0 != 0 && apArg1->m0->m0->m1a == 0x1d)
    {
        void* result = BGSBipedObjectForm_GetFormAsBipedObject(apArg1->m0->m0, arFurnitureItem, value);
        if (result != 0)
        {
            unsigned char result2 = BGSBipedObjectForm_FillsMatchingBipedSlots(result, apArg1->m8->m0);
            if (result2 != 0)
            {
                if (apArg1->m0->m0->m14 == apArg1->m10->m14)
                {
                    Object7* value4 = apArg1->m18;
                    tmp.m10 = arFurnitureItem;
                    value4->m0 = 0;
                    tmp.m0 = (*(decltype(apArg1->m20)*)((char*)apArg1 + 0x20));
                    tmp.m8 = apArg1->m28;
                    tmp.m18 = apArg1->m18;
                    BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(arFurnitureItem, &tmp);
                    return apArg1->m28->m0;
                }
                apArg1->m18->m0 = 0;
                apArg1->m28->m0 = 0;
            }
        }
    }
    return apArg1->m28->m0;
}
}   // namespace ns_PowerArmor_lambda_f59a42b8_operator_call

// @f4 0x1409d3d10  game/ai/PowerArmor.cpp:1797
namespace ns_PowerArmor_lambda_b13e0143_operator_call {
// src: PC_PDB_2019 0x1409d3d10 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t PowerArmor_lambda_b13e0143_operator_call(uint8_t* self, uint8_t* arMod)
{
    uint64_t l18[2];
    uint64_t t0;
    uint32_t t1;
    uint32_t addUninitialized;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)(arMod + 0x14) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x60) + 0x14))) {
            t0 = *(uint64_t*)(self + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(t0 + (uint64_t)0x18), ((uint8_t*)l18), t1, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8))) = (uint64_t)arMod;
            }
            return BSContainer::Stop;
        } else {
            return BSContainer::Continue;
        }
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_PowerArmor_lambda_b13e0143_operator_call

// @f4 0x1409d3dc0  game/ai/PowerArmor.cpp:1842
namespace ns_PowerArmor_lambda_c7ee205f_operator_call {

// src: PDB 1.10.155
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int aeKeywordType, unsigned short ausIndex);

// src: PDB 1.10.155
struct BGSTypedKeywordValue
{
	unsigned short KeywordIndex;  // 0
};

namespace BGSMod
{
	namespace Attachment
	{
		// src: PDB 1.10.155
		struct Mod
		{
			unsigned char pad00[0xC0];     // 0
			BGSTypedKeywordValue AttachPoint;  // C0
		};
	}
}

// Closure of the attach-point match test run over a mod's attach keywords.
// src: PDB 1.10.155
struct AttachPointMatchFunctor
{
	BGSMod::Attachment::Mod** ppMod;  // 0
	bool* pbAttachesToArmor;          // 8
};

// <lambda_c7ee205f72f55a45f6252b95a8f0b404>::operator(), src: PDB 1.10.155
bool PowerArmor_lambda_c7ee205f_operator_call(AttachPointMatchFunctor* apFunctor, BGSKeyword* apKeyword)
{
	if (apKeyword == BGSKeyword_GetTypedKeywordByIndex(2, (*apFunctor->ppMod)->AttachPoint.KeywordIndex))
		*apFunctor->pbAttachesToArmor = true;
	return !*apFunctor->pbAttachesToArmor;
}
}   // namespace ns_PowerArmor_lambda_c7ee205f_operator_call

// @f4 0x1409d3e50  game/ai/PowerArmor.cpp:1859
namespace ns_PowerArmor_lambda_16dcd331_operator_call {
class TESBoundObject;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// A form; only the form ID is used here.  src: RTTI (class key)
class TESForm {
public:
    uint8_t pad[0x14];
    uint32_t formID;  // 0x14
};

// src: mangled name of PowerArmor::GetItemRequiredToConstructMod
namespace BGSMod {
    namespace Attachment {
        class Mod : public TESForm {
        public:
            uint8_t pad18[0xc0 - 0x18];
            uint16_t attachPointIndex;  // 0xc0
        };
    }
}

// src: modding community
class BGSKeyword {
public:
    enum KeywordType {
        kAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aType, uint16_t aIndex);
};

namespace PowerArmor {
    bool IsPowerArmorBattery(const TESBoundObject* apObject);
    TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& arMod);
}

// `anonymous namespace'::MoveItemToPlayerInventory (PowerArmor.cpp)
void MoveItemToPlayerInventory(TESObjectREFR* apContainer, TESBoundObject* apItem, bool abSilent);

// A BSTArray<const BGSMod::Attachment::Mod*, BSScrapArrayAllocator>.
class BSScrapModArray {
public:
    __forceinline void PushBack(const BGSMod::Attachment::Mod* apMod)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(const BGSMod::Attachment::Mod*));
        new (&((const BGSMod::Attachment::Mod**)allocator.data)[index]) const BGSMod::Attachment::Mod*(apMod);
    }

    BSScrapArrayAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x18
};

// The references captured by the lambda.
struct ModAttachPointLambdaCaptures {
    const BGSMod::Attachment::Mod** ppNewMod;  // 0x00
    bool* pbAttachPointFound;                   // 0x08
    const TESBoundObject* pArmor;               // 0x10
    bool* pbBatteryRequired;                    // 0x18
    TESObjectREFR* pContainer;                  // 0x20
    bool* pbAddNewMod;                          // 0x28
    BSScrapModArray* pRemovedMods;              // 0x30
};

// src: PC_PDB_2019 0x1409d3e50
// <lambda_16dcd3313f3ac4855e74c8d5c7ccc6b5>::operator() (PowerArmor.cpp): for an installed mod on the same attach point as the
// new one, refunds the item that built it (or notes that a battery is needed), and queues it for removal unless it is the new mod.
BSContainer::ForEachResult PowerArmor_lambda_16dcd331_operator_call(const ModAttachPointLambdaCaptures* apCaptures, const BGSMod::Attachment::Mod& arMod, uint8_t)
{
    BGSKeyword* pAttachPoint = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex);
    if (pAttachPoint == BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, (*apCaptures->ppNewMod)->attachPointIndex)) {
        *apCaptures->pbAttachPointFound = true;
        TESBoundObject* pItem = PowerArmor::GetItemRequiredToConstructMod(arMod);
        if (pItem) {
            if (PowerArmor::IsPowerArmorBattery(apCaptures->pArmor))
                *apCaptures->pbBatteryRequired = true;
            else
                MoveItemToPlayerInventory(apCaptures->pContainer, pItem, false);
        }
        if ((*apCaptures->ppNewMod)->formID == arMod.formID)
            *apCaptures->pbAddNewMod = false;
        else
            apCaptures->pRemovedMods->PushBack(&arMod);
    }
    return *apCaptures->pbAttachPointFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_PowerArmor_lambda_16dcd331_operator_call

// @f4 0x1409d3f70  game/ai/PowerArmor.cpp:1977
namespace ns_PowerArmor_lambda_5cdb3bfc_operator_call {
class ExtraDataList
{
public:
    bool CompareListForContainer(const ExtraDataList& arOther) const;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad0[0x18];
        ExtraDataList* pExtra;
        uint32_t uiCount;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;
};

struct StackCountFunctor
{
    ExtraDataList** ppExtra;
    uint32_t* pResult;
    const BGSInventoryItem* pItem;
    uint32_t* pCount;

    uint32_t operator()(const BGSInventoryItem::Stack& arStack) const;
};

// src: PC_PDB_2019 0x1409d3f70
uint32_t StackCountFunctor::operator()(const BGSInventoryItem::Stack& arStack) const
{
    if (*ppExtra && (*ppExtra)->CompareListForContainer(*arStack.pExtra))
        *pResult = 0;
    else if (pItem->GetStackAt(0)->uiCount > 1)
    {
        *pCount = 0;
        *pResult = 0;
    }
    if (*pResult == 1)
        ++*pCount;
    return *pResult;
}
}   // namespace ns_PowerArmor_lambda_5cdb3bfc_operator_call

// @f4 0x1409d3ff0  game/ai/PowerArmor.cpp:2126
namespace ns_PowerArmor_lambda_f1c3714a_operator_call {
// src: PDB 1.10.155 - types and names from PowerArmor.obj
struct TBO_InstanceData;

struct TBO_InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0: first virtual slot (deleting destructor)
    long refCount; // +8: intrusive reference count
};

struct InstanceDataPointer
{
    TBO_InstanceData* pPtr; // +0
};

class TESForm;
struct BGSObjectInstance
{
    TESForm* pObject;                  // +0
    InstanceDataPointer spInstanceData; // +8
};

struct ComponentHolder
{
    void* pad0;    // +0
    Actor* pActor; // +8
};

struct BoundObjectStub
{
    ComponentHolder* pComponent; // +0
};

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

extern "C" void __fastcall BGSObjectInstance_ctor_TESForm(BGSObjectInstance* pInstance, void* pObject, void* pInstanceData);

extern "C" void __fastcall ActorEquipManager_UnequipObject(
    void* pManager,
    Actor* pActor,
    BGSObjectInstance* pObject,
    unsigned int a4,
    void* a5,
    unsigned int a6,
    bool a7,
    bool a8,
    bool a9,
    bool a10,
    void* a11);

// src: PDB 1.10.155 - <lambda>::operator() from PowerArmor.obj
__int64 __fastcall PowerArmor_lambda_f1c3714a_operator_call(void* apObject, void* a2)
{
    BGSObjectInstance arObject;
    BGSObjectInstance_ctor_TESForm(&arObject, a2, nullptr);

    Actor* pActor = ((BoundObjectStub*)apObject)->pComponent->pActor;
    ActorEquipManager_UnequipObject(
        (void*)BSTSingletonSDMBase_pinstanceS_ActorEquipManager,
        pActor,
        &arObject,
        1u,
        nullptr,
        0xFFFFFFFF,
        false,
        true,
        false,
        false,
        nullptr);

    TBO_InstanceData* pPtr = arObject.spInstanceData.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        pPtr->dtr_TBO_InstanceData(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_f1c3714a_operator_call

// @f4 0x1409d4090  game/ai/PowerArmor.cpp:2137
namespace ns_PowerArmor_lambda_f8b318cc_operator_call {
// src: reasoned name. An element: its kind byte at +0x1a, the part used for kind 0x1d at +0x2a8.
struct KindedElement090 {
    char unk000[0x1a];
    uint8_t kind;      // 01A
    char unk01B[0x28d];
    char part[1];      // 2A8
};

void BSTArray_ForEach_QueueAddonsFunctor(void* part, void* context);  // visits the part

// src: reasoned name (one instance of a visitor template). Visits the part of elements of kind 0x1d with the
// visitor's context; asks to continue.
uint32_t PowerArmor_lambda_f8b318cc_operator_call(void* const* visitor, KindedElement090* apObject)
{
    if (apObject->kind == 0x1d) {
        char* part = apObject->part;
        if (part) {
            BSTArray_ForEach_QueueAddonsFunctor(part, *visitor);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_f8b318cc_operator_call

// @f4 0x1409d4680  game/ai/PowerArmor.cpp:2216
namespace ns_PowerArmor_lambda_0d312ab5_operator_call {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void* BaseExtraList_GetExtraData(void* table, uint8_t index);
extern "C" void BGSObjectInstanceExtra_Queue_BSAutoQueuedResourceCollection(void* object, void* first, void* second, bool flag);
extern "C" bool TESObjectARMO_Protects(void* object, void* extra, void* unused);
extern "C" bool PowerArmor_IsPowerArmorBattery(void* object);
extern "C" void* GetModConstructedByObject(void* object);
extern "C" void BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(void* object, void* first, void* second, bool flag);
extern "C" void* TESObjectREFR_pPlayerRefr;

// A visited object; the byte at +0x1a selects the handling path.  src: reasoned name
struct VisitedObject {
    char pad00[0x1a];
    uint8_t type;  // +0x1a
};

// The spin lock that guards a table.  src: reasoned name
struct SpinLock {
    uint32_t owningThread;  // +0x00
    uint32_t count;         // +0x04
};

// The table owner: a table pointer, a bit set and its lock.  src: reasoned name
struct TableOwner {
    void* table;        // +0x00
    char bits[0x18];    // +0x08
    SpinLock lock;      // +0x20
};

// The visitor's per-call data.  src: reasoned name
struct VisitData {
    VisitedObject* object;  // +0x00
    TableOwner* owner;      // +0x08
};

// The state the visitor matches against.  src: reasoned name
struct VisitState {
    void* first;    // +0x00
    void* second;   // +0x08
    void* third;    // +0x10
    void** fourth;  // +0x18
    uint8_t* flag;  // +0x20
};

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(SpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~LockGuard() { if (m_lock != NULL) BSReadWriteLock_UnlockRead(m_lock); }

private:
    SpinLock* m_lock;
};

// The owner reached through the visitor data.  src: reasoned name
struct VisitOwner {
    char pad00[0x18];
    TableOwner* owner;  // +0x18
};

// Compares the visited object with the state.  src: reasoned name
int MatchObject(VisitState* self, VisitData* arItem)
{
    VisitedObject* object = arItem->object;
    if (object == NULL)
        return BSContainer::Continue;

    if (object->type == 0x1d) {
        TableOwner* owner = ((VisitOwner*)arItem->owner)->owner;
        void* found;
        {
            LockGuard guard(owner->lock);
            found = BaseExtraList_GetExtraData(owner->bits, 0x35);
        }
        if (found != NULL)
            BGSObjectInstanceExtra_Queue_BSAutoQueuedResourceCollection(found, self->first, self->second, self->third == TESObjectREFR_pPlayerRefr);

        if (TESObjectARMO_Protects(arItem->object, *self->fourth, NULL))
            *self->flag = 1;
    } else if (PowerArmor_IsPowerArmorBattery(object)) {
        void* thing = GetModConstructedByObject(object);
        if (thing != NULL)
            BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(thing, self->first, self->second, self->third == TESObjectREFR_pPlayerRefr);
    }

    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_0d312ab5_operator_call

// @f4 0x1409d4780  game/ai/PowerArmor.cpp:2275
namespace ns_DemandAndSetTextureDegrade {
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;

    virtual const char* GetModel();
};


struct ArgsType
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char cFlags;
    unsigned char padding[7];
};

struct ModelEntryData
{
    NiNode* m_pObject;
};

struct ModelEntry
{
    unsigned char padding[0x20];
    ModelEntryData Data;
};

struct ModelHandle
{
    ModelEntry* pEntry;
};

struct ModelEntryBucket
{
    ModelEntry* entries[3];
};

struct ModelReleaseQueue
{
    ModelEntryBucket Buckets[512];
    volatile unsigned int uiStep;
};

struct ModelEntryDB
{
    unsigned char padding[0x88700];
    ModelReleaseQueue ReleaseQueue;
};

extern "C" ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
extern "C" int BSFixedString_QLength(BSFixedString* apString);
extern "C" int BSModelDB_Demand_BSResource(const char* apName, ModelHandle* apHandle, ArgsType* apArgs);
extern "C" char BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(ModelEntryBucket* apBucket, ModelEntry* apEntry, int aiIndex);
extern "C" void BSShaderUtil_SetTexturesCanDegrade(NiNode* apNode, bool abDegrade);

namespace
{
    // src: PC_PDB_2019 0x1409d4780
    bool DemandAndSetTextureDegrade(TESModel& arModel, bool abDegrade)
    {
        bool bResult = false;
        if (BSFixedString_QLength(&arModel.cModel) != 0)
        {
            ArgsType argstype;
            argstype.eLODFadeMult = LOD_MULT_ACTORS;
            argstype.uiLoadLevel = ModelLoader_uiTextureLoadLevel;
            argstype.cFlags = (argstype.cFlags & 0xc0) | 0x2c;

            ModelHandle handle;
            const char* modelName = arModel.GetModel();
            handle.pEntry = nullptr;
            if (BSModelDB_Demand_BSResource(modelName, &handle, &argstype) == 0)
            {
                bResult = true;
                ModelEntry* pEntry = handle.pEntry;
                NiNode* pObject = pEntry->Data.m_pObject;
                if (pObject != nullptr)
                {
                    pObject->IncRefCount();
                    BSShaderUtil_SetTexturesCanDegrade(pObject, abDegrade);
                    pObject->DecRefCount();
                }
            }

            ModelEntry* pEntry = handle.pEntry;
            if (pEntry != nullptr)
            {
                ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
                {
                    unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelEntryBucket* buckets = pDB->ReleaseQueue.Buckets;
                    BSResource_EntryQueue_Push_NiNode(buckets + uiIndex, pEntry, uiIndex);
                }
            }
        }
        return bResult;
    }
}
}   // namespace ns_DemandAndSetTextureDegrade

// @f4 0x1409d4b50  game/ai/PowerArmor.cpp:2520
namespace ns_PowerArmor_lambda_2fc8e0af_operator_call {
extern "C" float real_3f800000;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Vtbl {
    void* unk00;
    void* fn08;
    uint8_t unk10[0x20];
    void* fn30;
};

extern "C" uint32_t PowerArmor_lambda_2fc8e0af_operator_call(Cls* self, void* arInfo)
{
    void* obj = self->unk10;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
    float xmm0 = reinterpret_cast<float(*)(void*)>(vtbl->fn08)(reinterpret_cast<uint8_t*>(obj) + 0x58);

    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint32_t* idxPtr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    float* arr = *reinterpret_cast<float**>(base + 8);
    uint32_t idx = *idxPtr;
    arr[idx] = xmm0;

    uint32_t idx2 = *idxPtr;
    float val = arr[idx2];
    if (!(val > 0.0f)) {
        void* obj2 = self->unk10;
        Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(reinterpret_cast<uint8_t*>(obj2) + 0x58);
        float f = real_3f800000 - val;
        reinterpret_cast<void(*)(void*, int, void*, float)>(vtbl2->fn30)(reinterpret_cast<uint8_t*>(obj2) + 0x58, 2, arInfo, f);
    }

    uint32_t* cnt = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    ++*cnt;
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_2fc8e0af_operator_call

// @f4 0x1409d4c00  game/ai/PowerArmor.cpp:2540
namespace ns_PowerArmor_lambda_a360cf6a_operator_call {
struct Item;

// Receiver of per-item values.
class Actor
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void SetValue(uint32_t kind, Item* item, float value);
};

struct ValueOwner
{
    uint8_t pad00[0x58];
    Actor sink;  // 0x58
};

// Array of floats: header word, then the items.
struct FloatList
{
    void* unk00;
    float* values;  // 0x08
};

extern const float real_3f800000;

// Walks items alongside a list of values, reporting each non-positive value (offset) to the owner.
struct ValueVisitor
{
    FloatList* list;
    uint32_t* index;     // 0x08
    ValueOwner* owner;   // 0x10

    uint32_t PowerArmor_lambda_a360cf6a_operator_call(Item* item);
};

uint32_t ValueVisitor::PowerArmor_lambda_a360cf6a_operator_call(Item* arInfo)
{
    float value = list->values[*index];
    if (!(value > 0.0f))
        owner->sink.SetValue(2, arInfo, value - real_3f800000);
    ++*index;
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_a360cf6a_operator_call

// @f4 0x1409d4c70  game/ai/PowerArmor.cpp:2875
namespace ns_PowerArmor_lambda_053df561_operator_call {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& toLock) throw() : lock(&toLock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Target;

// One piece of extra data.
struct BSExtraData {
    void BGSObjectInstanceExtra_Queue_QueueData(Target* target) throw();
};

// The list the extra data is kept in.
struct BaseExtraList {
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) throw();

    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

// Extra data with its lock.  src: modding community (ExtraDataList layout)
struct ExtraDataList {
    // Finds the extra data of a type, or null.
    BSExtraData* GetByType(uint8_t type) throw()
    {
        BSAutoReadLock locker(lock);
        return extraData.BaseExtraList_GetExtraData(type);
    }

    uint64_t unk00;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

struct ObjectPart;

// What the target is told about objects that are not of form type 0x1D.
struct ObjectPart {
    void BGSMod_Attachment_Mod_Queue_BGSMod_Object(void* unk1, void* unk2, uint32_t unk3) throw();
};

// A form that can be held in an inventory.
struct TESBoundObject {
    bool PowerArmor_IsPowerArmorBattery() throw();
    ObjectPart* GetModConstructedByObject() throw();

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    Stack* nextStack;
    ExtraDataList* extra;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    TESBoundObject* object;
    Stack* stackData;
};

// What the visitor passes on.
struct Target {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

// Visits inventory items on behalf of a target.
struct ItemVisitor {
    uint32_t PowerArmor_lambda_053df561_operator_call(BGSInventoryItem& item);

    Target* target;
};

// For an item of form type 0x1D, hands the target to the item's extra data of type 0x35; for other items that
// pass PowerArmor_IsPowerArmorBattery, hands the target's two pointers to the part GetModConstructedByObject gives.  Always answers 1 (go on).
uint32_t ItemVisitor::PowerArmor_lambda_053df561_operator_call(BGSInventoryItem& arItem)
{
    TESBoundObject* object = arItem.object;
    if (object) {
        if (object->formType == 0x1D) {
            BSExtraData* data = arItem.stackData->extra->GetByType(0x35);
            if (data) {
                data->BGSObjectInstanceExtra_Queue_QueueData(target);
            }
        } else if (object->PowerArmor_IsPowerArmorBattery()) {
            ObjectPart* part = object->GetModConstructedByObject();
            if (part) {
                part->BGSMod_Attachment_Mod_Queue_BGSMod_Object(target->unk08, target->unk10, 0);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_053df561_operator_call

// @f4 0x1409d4d40  game/ai/PowerArmor.cpp:2943
namespace ns_PowerArmor_lambda_1574ab7f_operator_call {
// A BSScrapArray of pointers: the allocator first, then the element count.
struct PointerScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects every visited item into an array.
struct ItemCollector {
    PointerScrapArray* items;
};

// Appends item; always asks the visit to continue.
uint32_t PowerArmor_lambda_1574ab7f_operator_call(ItemCollector* collector, void* arMod) {
    PointerScrapArray* items = collector->items;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&items->allocator);
    uint32_t index = items->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(arMod);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_1574ab7f_operator_call

// @f4 0x1409d4e60  game/ai/PowerArmor.cpp:2985
namespace ns_PowerArmor_lambda_fde4714d_operator_call {
// src: PC_PDB_2019 0x1409d4e60
// Original source file: Game/AI/PowerArmor.cpp

struct TESBoundObject {
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct Item {
    TESBoundObject* pobj;
};

struct PowerArmorClosure {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
};

struct VisitContext {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
};

struct Mod;
struct NiNode;
struct BGSObjectInstanceExtra;
struct CullFormGeometryFunctor {
    Mod** pcoreMod;
};

extern "C" void BGSInventoryItem_ForEachStack_lambda_9e61a92d(Item*, VisitContext*);
extern "C" bool PowerArmor_IsPowerArmorBattery(const TESBoundObject*);
extern "C" Mod* GetModConstructedByObject(TESBoundObject*);
extern "C" void BGSMod_Attachment_Mod_TryAttach3DRecurse(Mod*, NiNode*, const char*, const void*);
extern "C" void BGSObjectInstanceExtra_AddMod(BGSObjectInstanceExtra*, const Mod&, int, bool, bool);
extern "C" int NiNode_ForEachChild_lambda_e35733d4(NiNode*, const CullFormGeometryFunctor&);

int PowerArmor_lambda_fde4714d_operator_call(PowerArmorClosure* self, Item* arItem)
{
    TESBoundObject* pobj = arItem->pobj;
    if (!pobj)
        return true;

    if (pobj->formType == 0x1d) {
        void** nodeSlot = (void**)self->field0;
        if (!*nodeSlot)
            return true;
        VisitContext ctx;
        ctx.a = self->field8;
        ctx.b = arItem;
        ctx.c = self->field10;
        ctx.d = &pobj;
        ctx.e = nodeSlot;
        ctx.f = self->field18;
        BGSInventoryItem_ForEachStack_lambda_9e61a92d(arItem, &ctx);
        return true;
    }

    if (PowerArmor_IsPowerArmorBattery(pobj)) {
        Mod* pcoreMod = GetModConstructedByObject(pobj);
        if (pcoreMod) {
            NiNode* node = *(NiNode**)self->field0;
            if (node)
                BGSMod_Attachment_Mod_TryAttach3DRecurse(pcoreMod, node, 0, 0);
            BGSObjectInstanceExtra* extra = *(BGSObjectInstanceExtra**)self->field18;
            BGSObjectInstanceExtra_AddMod(extra, *pcoreMod, 0, true, true);
        }
        NiNode* node2 = *(NiNode**)self->field0;
        if (node2 && *(bool*)self->field20) {
            CullFormGeometryFunctor functor;
            functor.pcoreMod = &pcoreMod;
            NiNode_ForEachChild_lambda_e35733d4(node2, functor);
        }
    }
    return true;
}
}   // namespace ns_PowerArmor_lambda_fde4714d_operator_call

// @f4 0x1409d5130  game/ai/PowerArmor.cpp:3042
namespace ns_PowerArmor_lambda_e35733d4_operator_call {
class NiAVObject;
struct Object;
struct Type2_0;
struct Type3_0;
struct Result1;

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual unsigned __int64 IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char);
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x14];
	unsigned int u14;
};

struct Result1
{
	char pad00[0x28];
	unsigned int u28;
};

extern char BSConnectPoint_ChildOrigin_TagS[];
Result1* NiObjectNET_GetExtraData(NiAVObject*, void*);

unsigned int PowerArmor_lambda_e35733d4_operator_call(Object* apThis, NiAVObject* apObj)
{
	if (apObj)
	{
	unsigned __int64 r0 = apObj->IsGeometry();
	if (r0)
	{
	Result1* extraData = NiObjectNET_GetExtraData(apObj, BSConnectPoint_ChildOrigin_TagS);
	if (extraData)
	{
	Type3_0* v0 = apThis->p0->p0;
	if (extraData->u28 == apThis->p0->p0->u14)
	{
	apObj->SetAppCulled(1);
	}
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_e35733d4_operator_call

// @f4 0x1409d51c0  game/ai/PowerArmor.cpp:3010
namespace ns_PowerArmor_lambda_ce0f86c7_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

struct Type3_10
{
	unsigned __int64 u0;
};

unsigned char BGSMod_Attachment_Mod_TryAttach3DRecurse(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void BGSObjectInstanceExtra_AddMod(unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

unsigned int PowerArmor_lambda_ce0f86c7_operator_call(Object* apThis, unsigned __int64 arMod)
{
	unsigned char r0 = BGSMod_Attachment_Mod_TryAttach3DRecurse(arMod, apThis->p0->u0, 0, apThis->p8->u0);
	if ((unsigned char)r0)
	{
	BGSObjectInstanceExtra_AddMod(apThis->p10->u0, arMod, 0, 1, 1);
	}
	return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_ce0f86c7_operator_call

// @f4 0x1409d5220  game/ai/PowerArmor.cpp:3109
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BipedAnim_RemovePart_BIPED_OBJECT(uint64_t, uint32_t, uint8_t);

void RemoveArmorFromBiped(uint64_t arArmor, uint64_t arspBiped)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arspBiped);
    if (value61 == 0) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arArmor + 0x1e0);
            const uint64_t callResult421 = reinterpret_cast<DispatchInterface_2a*>(arArmor + 0x1e0)->Invoke(loopValue1);
            if (!(static_cast<uint8_t>(callResult421) == 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arspBiped);
                BipedAnim_RemovePart_BIPED_OBJECT(value491, loopValue1, 1);
            }
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < 0x2c) {
                continue;
            } else {
                return;
            }
        }
    }
}

// @f4 0x1409d54e0  game/ai/PowerArmor.cpp:3309
namespace ns_PowerArmor_lambda_9b45627d_operator_call {
struct Form
{
    void* dispatch;
    void* sources;
    uint32_t flags;
    uint32_t id;
    uint16_t state;
    uint8_t type;
};

struct ExtraDataList
{
    void* records;
    BSExtraData* types;
    void* metadata;
};

struct InventoryLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct StackData
{
    void* next;
    ExtraDataList extras;
    InventoryLock lock;
};

struct StackReference
{
    void* inventory;
    void* entry;
    void* metadata;
    StackData* stack;
};

struct InventoryEntry
{
    Form* form;
    StackReference* reference;
};

struct ActorReference
{
    Actor* actor;
};

struct Collection;
struct InventoryVisitor
{
    ActorReference* owner;
    Collection* collection;
    Form** selected;
};

extern const void* BGSInventoryItem_CheckStackIDFunctor_vftable[];
extern const void* RemoveLeveledExtraFunctor_vftable[];
extern char CompareObjects;

struct CheckStackId
{
    const void* dispatch;
    uint32_t stackId;
};

struct RemoveLeveledExtra
{
    const void* dispatch;
    bool remove;
    bool preserve;
};

void BSReadWriteLock_LockForRead(InventoryLock* lock);
void BSReadWriteLock_UnlockRead(InventoryLock* lock);
bool BaseExtraList_HasExtra(const ExtraDataList* extras, uint8_t type);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(Actor* owner, Form* form, CheckStackId* check, RemoveLeveledExtra* action,
                  const void* filter, bool update);
void BSTArray_Add_PowerArmor(Collection* collection, Form* form, StackReference* reference);
bool PowerArmor_IsPowerArmorBattery(Form* form);

struct ExtraDataGuard
{
    InventoryLock* lock;

    void Enter(InventoryLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

uint32_t PowerArmor_lambda_9b45627d_operator_call(InventoryVisitor* visitor, const InventoryEntry& arItem)
{
    Form* form = arItem.form;
    if (form && form->type == 0x1d)
    {
        StackData* stack = arItem.reference->stack;
        ExtraDataGuard guard;
        guard.Enter(&stack->lock);
        const bool hasLeveledExtra = BaseExtraList_HasExtra(&stack->extras, 0x2e);
        guard.Leave();

        if (hasLeveledExtra)
        {
            ActorReference* owner = visitor->owner;
            Form* baseForm = arItem.form;
            CheckStackId findStackFunctor = { BGSInventoryItem_CheckStackIDFunctor_vftable, 0 };
            RemoveLeveledExtra removeExtraFunctor = { RemoveLeveledExtraFunctor_vftable, true, false };
            TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(owner->actor, baseForm, &findStackFunctor, &removeExtraFunctor, &CompareObjects, true);
        }
        BSTArray_Add_PowerArmor(visitor->collection, form, arItem.reference);
    }
    else if (PowerArmor_IsPowerArmorBattery(form))
    {
        *visitor->selected = form;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_9b45627d_operator_call

// @f4 0x1409d5610  game/ai/PowerArmor.cpp:3334
namespace ns_PowerArmor_lambda_53e9ad93_operator_call {
struct ActorData;
struct Inventory;
struct InstanceData;
struct EquipSlot;
struct TBO_InstanceData;
struct ObjB;
struct TESObjectREFR;

class TESFileArray;
struct Actor
{
    ActorData* m0;
    TESFileArray* SourceFiles_pArray;
};

struct ActorData
{
    uint8_t pad0[0xf8];
    Inventory* mf8;
};

struct Inventory
{
    uint8_t pad0[0x78];
    uint8_t lock78;
};

struct InstanceData
{
    void* m0;
};

struct EquipSlot
{
    void* m0;
};

struct TBO_InstanceData
{
    virtual void destroy(int);
    int uiRefCount;
};

struct ObjB
{
    void* m0;
};

struct TESObjectREFR
{
    virtual void v0() {} virtual void GetFormComponentType() {} virtual void InitializeDataComponent() {} virtual void ClearDataComponent() {}
    virtual void InitComponent() {} virtual void v5() {} virtual void v6() {} virtual void InitializeData() {}
    virtual void ClearData() {} virtual void Load() {} virtual void LoadPartial() {} virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {} virtual void AddChange() {} virtual void RemoveChange() {} virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {} virtual void SaveGame() {} virtual void LoadGame() {} virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {} virtual void Revert() {} virtual void InitItemImpl() {} virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {} virtual void GetSavedFormType() {} virtual void GetFormDetailedString() {} virtual void GetKnown() {}
    virtual void GetRandomAnim() {} virtual void GetPlayable() {} virtual void IsHeadingMarker() {} virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {} virtual void QHasCurrents() {} virtual void GetObstacle() {} virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {} virtual void GetMustUpdate() {} virtual void SetOnLocalMap() {} virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {} virtual void SetAltered() {} virtual void SaveObjectBound() {} virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {} virtual void LoadPreviewTransform() {} virtual void IsBoundObject() {} virtual void IsObject() {}
    virtual void IsMagicItem() {} virtual void IsWater() {} virtual void v50() {} virtual void v51() {}
    virtual void GetRefCount() {} virtual void GetTextForParsedSubTag() {} virtual void Copy() {} virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {} virtual void GetFormEditorIDLength() {} virtual void GetFormEditorID() {} virtual void SetFormEditorID() {}
    virtual void IsParentForm() {} virtual void IsParentFormTree() {} virtual void IsFormTypeChild() {} virtual void LoopingActivate() {}
    virtual void Activate() {} virtual void SetFormID() {} virtual void GetObjectTypeName() {} virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {} virtual void GetPreviewTransform() {} virtual void GetSoundTagComponent() {} virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {} virtual void GetDesirability() {} virtual void Predestroy() {} virtual void PreModelLoaderQueueing() {}
    virtual void v76() {} virtual void v77() {} virtual void IsTalking() {} virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {} virtual void UpdateSoundCallBack() {} virtual void SetDialoguewithPlayer() {} virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {} virtual void GetFullLODRef() {} virtual void SetFullLODRef() {} virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {} virtual void GetAllowPromoteToPersistent() {} virtual void DoesFloat() {} virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {} virtual void SetCurrentScene() {} virtual void UpdateInDialogue() {} virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {} virtual void StopCurrentDialogue() {} virtual void FadeCurrentDialogue() {} virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {} virtual void SetActorCause() {} virtual void GetActorCause() {} virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {} virtual void GetStartingAngle() {} virtual void GetStartingLocation() {} virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void call368(void*, void*);
};

struct Functor
{
    void* vt;
    void* alloc;
};

struct ObjInst
{
    void* form;
    void* ref;
};

struct Lambda2
{
    void* pc;
    void* pd;
};

struct Lambda1
{
    void* pa;
    void* pb;
};

struct Low
{
    volatile uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
    void* f0;
    uint32_t f8;
    uint32_t fc;
    void* g0;
    uint64_t g8;
    uint64_t h0;
    uint64_t spare48;
    Low() {}
};

extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSReadWriteLock_UnlockRead(void*);
void BSReadWriteLock_LockForRead(void*);
void* TESObjectREFR_HasContainer(void*) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(void*, void*);
void TESContainer_ForEachContainerObject_lambda_bbf2af62(void*, void*);
void BGSObjectInstance_ctor_TESForm(void*, TESForm*, InstanceData*);
bool ActorEquipManager_EquipObject(void*, void*, void*, int, int, EquipSlot*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

uint32_t PowerArmor_lambda_53e9ad93_operator_call(Actor* apArg1, TESForm** apArg2)
{
    Functor functor;
    ObjInst inst;
    Lambda2 l2;
    Lambda1 l1;
    Low low;
    uint32_t uistackcount;
    void* outparam;
    uint32_t f = low.flags & 0x80000000;
    void* first = apArg1->m0;
    void* form = *apArg2;
    f |= 0x80000000;
    low.flags = f;
    uistackcount = 0;
    BSTArrayBase_ctor(&low.size);
    uint32_t count = low.flags;
    count &= 0x7fffffff;
    functor.vt = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.alloc = &low;
    low.f0 = form;
    low.f8 = 1;
    low.fc = 4;
    low.g0 = first;
    low.g8 = 0;
    low.h0 = 0;
    uint32_t index = BSTArrayBase_AddUninitialized(&low.size, &functor, count, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = (*(uint32_t*)&low.flags & 0x80000000) == 0 ? (uint32_t*)low.data : (uint32_t*)&low.data;
        uint32_t* elem = slot + index;
        if (elem != 0)
        {
            *elem = 0;
        }
    }
    TESObjectREFR* root = *(TESObjectREFR**)apArg1->SourceFiles_pArray;
    root->call368(&outparam, &low);
    ActorData* actor = apArg1->m0;
    l1.pa = apArg2;
    l1.pb = &uistackcount;
    void* inventory = actor->mf8;
    if (inventory != 0)
    {
        void* lock = (uint8_t*)inventory + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40((uint8_t*)inventory + 0x58, &l1);
        if (lock != 0)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    else
    {
        ObjB* scratch = (ObjB*)TESObjectREFR_HasContainer(actor);
        if (scratch != 0)
        {
            void* scratchItem = BGSInventoryItem_GetScratchItem();
            l2.pc = scratchItem;
            l2.pd = &l1;
            TESContainer_ForEachContainerObject_lambda_bbf2af62(scratch, &l2);
        }
    }
    InstanceData* instanceData = 0;
    BGSObjectInstance_ctor_TESForm(&inst, *apArg2, instanceData);
    EquipSlot* slot = 0;
    ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apArg1->m0, &inst, uistackcount, 1, slot, 0, 0, 0, 0, 0);
    TBO_InstanceData* ref = (TBO_InstanceData*)inst.ref;
    if (ref != 0)
    {
        if (_InterlockedDecrement((long*)&ref->uiRefCount) == 0)
        {
            ref->destroy(1);
        }
    }
    if ((*(uint32_t*)&low.flags & 0x80000000) != 0 || low.data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&low);
        low.size = 0;
    }
    BSTArrayBase_dtor(&low.size);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_53e9ad93_operator_call

// @f4 0x1409d5ab0  game/ai/PowerArmor.cpp:3340
namespace ns_PowerArmor_lambda_037cda40_operator_call {
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    Stack* next;
};

struct Source {
    uint64_t unk00;
    void* unk08;
};

struct BGSInventoryItem {
    uint64_t pObject;
    Stack* spStackData;
};

struct Context {
    Source* source;
    uint32_t* counter;
};

bool BGSInventoryItem_Stack_operator_eq(void* source, Stack* node);
uint32_t BGSInventoryItem_GetStackCount(BGSInventoryItem* target);

int PowerArmor_lambda_037cda40_operator_call(Context* context, BGSInventoryItem* arItem)
{
    Source* source = context->source;
    int result = 1;
    if (arItem->pObject == source->unk00)
    {
        Stack* node = arItem->spStackData;
        uint32_t* counter = context->counter;
        while (result == 1)
        {
            if (!node)
                break;
            if (BGSInventoryItem_Stack_operator_eq(source->unk08, node))
                result = 0;
            else
                ++*counter;
            node = node->next;
        }
        if (context->counter[0] >= BGSInventoryItem_GetStackCount(arItem))
            context->counter[0] = 0;
    }
    return result;
}
}   // namespace ns_PowerArmor_lambda_037cda40_operator_call

// @f4 0x1409d5d60  game/ai/PowerArmor.cpp:3345
namespace ns_PowerArmor_lambda_8668ebd2_operator_call {
extern "C" bool BGSInventoryItem_Stack_operator_eq(void* self);

struct PowerArmor_lambda_8668ebd2_operator_call_Struct {
    void* unk00;
    uint32_t* unk08;
    uint32_t* unk10;
};

extern "C" uint32_t PowerArmor_lambda_8668ebd2_operator_call(PowerArmor_lambda_8668ebd2_operator_call_Struct* self)
{
    void* vtable = self->unk00;
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8);
    if (BGSInventoryItem_Stack_operator_eq(obj)) {
        *self->unk08 = 0;
        return *self->unk08;
    }
    ++(*self->unk10);
    return *self->unk08;
}
}   // namespace ns_PowerArmor_lambda_8668ebd2_operator_call

// @f4 0x1409d5db0  game/ai/PowerArmor.cpp:3875
namespace ns_RemoveModComponentItems {
struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

void ExtraDataList_GetPowerArmorHandle(Provider* provider, uint32_t* handle);

struct Callback
{
    SmartPtr* sp;
};

struct Target;
void BSTArray_ForEach_lambda_a24e71df(Target* target, Callback* cb);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Owner
{
    char pad[0x100];
    Provider* provider;       // 0x100

    void RemoveModComponentItems(Target* target);
};

void Owner::RemoveModComponentItems(Target* arMods)
{
    uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
    ExtraDataList_GetPowerArmorHandle(provider, &handle);
    SmartPtr spfurnitureRef;
    spfurnitureRef.ptr = 0;
    ResolveHandle(&handle, spfurnitureRef);
    if (spfurnitureRef.ptr)
    {
        Callback cb;
        cb.sp = &spfurnitureRef;
        BSTArray_ForEach_lambda_a24e71df(arMods, &cb);
    }
    TESObjectREFR* refr = spfurnitureRef.ptr;
    if (refr)
    {
        NiRefObject* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
}
}   // namespace ns_RemoveModComponentItems

// @f4 0x1409d5e50  game/ai/PowerArmor.cpp:3882
namespace ns_PowerArmor_lambda_a24e71df_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct FormArray {
    unsigned char reserved[0xdd0];
    void* data;
    unsigned char gap[8];
    unsigned int size;

    bool empty() const { return size == 0; }
    unsigned long long** begin() const { return empty() ? 0 : static_cast<unsigned long long**>(data); }
    unsigned long long** end() const { return empty() ? 0 : static_cast<unsigned long long**>(data) + size; }
};

struct FormProbe {
    const void** modOut;
    bool* found;
    const void* formVftable;
};

extern "C" int PowerArmor_lambda_5211d430_operator_call(FormProbe* probe, unsigned long long* candidate);

// src: PC_PDB_2019 0x1409d5e50
int PowerArmor_lambda_a24e71df_operator_call(const void** pmod, const void* pmoda)
{
    bool bfound = false;
    FormProbe apForm;
    apForm.modOut = &pmoda;
    apForm.found = &bfound;
    apForm.formVftable = *pmod;

    FormArray* list = reinterpret_cast<FormArray*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    unsigned long long** pBuffer = list->begin();
    unsigned long long** v2 = list->end();
    while (pBuffer != v2) {
        unsigned long long* candidate = *pBuffer;
        if (candidate && PowerArmor_lambda_5211d430_operator_call(&apForm, candidate) == 0)
            break;
        ++pBuffer;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_a24e71df_operator_call

// @f4 0x1409d6080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_lambda_4e3d5fb0_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PowerArmor_lambda_4e3d5fb0_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PowerArmor_lambda_4e3d5fb0_operator_call

// @f4 0x1409d6100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_lambda_b3d464ed_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PowerArmor_lambda_b3d464ed_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PowerArmor_lambda_b3d464ed_operator_call

// @f4 0x1409d6180  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_lambda_74592bea_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PowerArmor_lambda_74592bea_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PowerArmor_lambda_74592bea_operator_call

// @f4 0x1409d6230  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PowerArmor_lambda_2f6b4ae0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1409d6250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_2f6b4ae0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool PowerArmor_lambda_2f6b4ae0_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmor_lambda_2f6b4ae0_helper_func_cdecl

// @f4 0x1409d62a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_564212a7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_lambda_564212a7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_lambda_564212a7_operator_call

// @f4 0x1409d62f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_564212a7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_lambda_564212a7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_lambda_564212a7_helper_func_cdecl

// @f4 0x1409d6350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_79fd7b9c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PowerArmor_lambda_79fd7b9c_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PowerArmor_lambda_79fd7b9c_operator_call

// @f4 0x1409d63a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_lambda_79fd7b9c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_lambda_79fd7b9c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_lambda_79fd7b9c_helper_func_cdecl

// @f4 0x1409d6460  game/ai/AIProcess.h:1441
namespace ns_PowerArmor_lambda_42a971d6_operator_call {
struct SlotRecord {
    uint8_t unknown_00[0x1A];
    uint8_t kind;              // +0x1A
};

struct NodeRecord {
    void*      payload;        // +0x00
    void**     slot;           // +0x08
};

extern void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* value, void* item);

// the second parameter is forwarded to the notification call
int PowerArmor_lambda_42a971d6_operator_call(NodeRecord* node, SlotRecord** arEquippedItem)
{
    unsigned char value = *(unsigned char*)node->payload;
    if ((*arEquippedItem)->kind == value)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*node->slot, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_42a971d6_operator_call

// @f4 0x1409d64a0  game/ai/AIProcess.h:1453
namespace ns_PowerArmor_lambda_725ad6b9_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t PowerArmor_lambda_725ad6b9_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_725ad6b9_operator_call

// @f4 0x1409d64d0  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PowerArmor_lambda_41933b2e_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int PowerArmor_lambda_e1854635_operator_call(void*, void*);
int PowerArmor_lambda_41933b2e_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return PowerArmor_lambda_e1854635_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_41933b2e_operator_call

// @f4 0x1409d6530  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PowerArmor_lambda_cbfb5b95_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int PowerArmor_lambda_24d552ec_operator_call(void*, void*);
int PowerArmor_lambda_cbfb5b95_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return PowerArmor_lambda_24d552ec_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_cbfb5b95_operator_call

// @f4 0x1409d65a0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PowerArmor_lambda_4115239c_operator_call {
struct InventoryForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct QuantityDisplay
{
    uint8_t displayState[0x20];
    uint32_t quantity;
};

struct Selection
{
    InventoryForm* form;
    QuantityDisplay* display;

    void Set(InventoryForm* selected, uint32_t count)
    {
        form = selected;
        if (display)
            display->quantity = count < 1 ? 1 : count;
    }
};

struct Entry
{
    uint32_t count;
    InventoryForm* form;
};

struct SelectionArray;
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(SelectionArray* array, const Selection* selection);

struct SelectionVisitor
{
    Selection* selection;
    SelectionArray** output;

    uint32_t PowerArmor_lambda_4115239c_operator_call(const Entry* entry);
};

uint32_t SelectionVisitor::PowerArmor_lambda_4115239c_operator_call(const Entry* apContObj)
{
    if (apContObj)
    {
        selection->Set(apContObj->form, apContObj->count);
        const Selection* selected = selection;
        if (selected->form->formType == 0x1d)
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(*output, selected);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_4115239c_operator_call

// @f4 0x1409d6620  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PowerArmor_lambda_fdcdf72a_operator_call {
struct BGSInventoryItem; // src: PDB 1.10.155

signed char __fastcall BGSInventoryItem_IsEquipped_uint(BGSInventoryItem* item, __int64 a2); // BGSInventoryItem::IsEquipped // src: PDB 1.10.155
__int64 __fastcall PowerArmor_lambda_8a9b1853_operator_call(const BGSInventoryItem* obj, __int64 a2); // src: PDB 1.10.155

struct BGSInventoryItem // src: PDB 1.10.155
{
    const BGSInventoryItem* pObject; // offset 0x0
};

__int64 __fastcall PowerArmor_lambda_fdcdf72a_operator_call(const BGSInventoryItem* arItem, BGSInventoryItem* a2) // src: PDB 1.10.155
{
    if (BGSInventoryItem_IsEquipped_uint(a2, 0LL)) {
        return PowerArmor_lambda_8a9b1853_operator_call(arItem->pObject, (__int64)a2);
    }
    return 1LL;
}
}   // namespace ns_PowerArmor_lambda_fdcdf72a_operator_call

// @f4 0x1409d6890  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_PowerArmor_lambda_76959bb4_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int FindPowerArmorUnwearablesConditionFunctor_operator_call(void*, void*);
int PowerArmor_lambda_76959bb4_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return FindPowerArmorUnwearablesConditionFunctor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_76959bb4_operator_call

// @f4 0x1409d68f0  game/ai/PowerArmor.cpp:2338
namespace ns_PowerArmor_lambda_d6afe4bd_operator_call {
extern "C" void BGSInventoryItem_ForEachStack_lambda_37ec90b4(void* self, void* out);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t PowerArmor_lambda_d6afe4bd_operator_call(void* self, Node** nodePtr)
{
    Node* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        BGSInventoryItem_ForEachStack_lambda_37ec90b4(nodePtr, out);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_d6afe4bd_operator_call

// @f4 0x1409d6c00  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_PowerArmor_lambda_efda3b11_operator_call {
struct Arg2;
struct Object;
struct Type2_0;
struct Arg1;
struct Type4_8;
struct Type5_8;
struct Type6_0;
struct Type7_10;

struct Arg2
{
	char pad00[0x6];
	unsigned char u6;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type4_8
{
	Type6_0* p0;
	Type5_8* p8;
	Type7_10* p10;
};

struct Type5_8
{
	unsigned __int64 u0;
};

struct Type6_0
{
	unsigned __int64 u0;
};

struct Type7_10
{
	unsigned __int64 u0;
};

unsigned char BGSMod_Attachment_Mod_TryAttach3DRecurse(Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void BGSObjectInstanceExtra_AddMod(unsigned __int64, Arg1*, unsigned int, unsigned char, unsigned char);

unsigned int PowerArmor_lambda_efda3b11_operator_call(Object* apThis, Arg1* arMod, Arg2* arData)
{
	if (!arData->u6)
	{
	if (!apThis->p0->u0 || !((unsigned char)(arMod->u10 >> 7) & 1))
	{
	Type4_8* v0 = apThis->p8;
	unsigned char r0 = BGSMod_Attachment_Mod_TryAttach3DRecurse(arMod, v0->p0->u0, 0, v0->p8->u0);
	if ((unsigned char)r0)
	{
	BGSObjectInstanceExtra_AddMod(v0->p10->u0, arMod, 0, 1, 1);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_efda3b11_operator_call

// @f4 0x1409d6d70  game/ai/PowerArmor.cpp:2338
namespace ns_PowerArmor_lambda_58ed5df1_operator_call {
extern "C" void BGSInventoryItem_ForEachStack_lambda_08bf08a3(void* self, void* out);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t PowerArmor_lambda_58ed5df1_operator_call(void* self, Node** nodePtr)
{
    Node* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        BGSInventoryItem_ForEachStack_lambda_08bf08a3(nodePtr, out);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_58ed5df1_operator_call

// @f4 0x1409d6de0  game/ai/PowerArmor.cpp:2343
namespace ns_PowerArmor_lambda_37ec90b4_operator_call {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* PowerArmor_GetArmorKeyword();

struct BGSKeywordForm
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler
{
    void BSTArray_ForEach_QueueAddonsFunctor(void* apArg);
};

struct Owner
{
    char pad000[0x210];
    BGSKeywordForm checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler handler;     // 0x2A8
};

struct Lambda
{
    Owner** ppOwner;
    void* pArg;

    unsigned int PowerArmor_lambda_37ec90b4_operator_call(const Stack& arStack) const;
};

unsigned int Lambda::PowerArmor_lambda_37ec90b4_operator_call(const Stack& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return BSContainer::Continue;
        if (!*ppOwner)
            return BSContainer::Continue;
        if ((*ppOwner)->checker.Check(PowerArmor_GetArmorKeyword(), 0))
            return BSContainer::Continue;
    }
    if (*ppOwner)
    {
        Handler* handler = &(*ppOwner)->handler;
        if (handler)
            handler->BSTArray_ForEach_QueueAddonsFunctor(pArg);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_37ec90b4_operator_call

// @f4 0x1409d6e90  game/ai/PowerArmor.cpp:2343
namespace ns_PowerArmor_lambda_08bf08a3_operator_call {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* PowerArmor_GetArmorKeyword();

struct BGSKeywordForm
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler
{
    void BSTArray_ForEach_SetAddonTextureDegradeFunctor(void* apArg);
};

struct Owner
{
    char pad000[0x210];
    BGSKeywordForm checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler handler;     // 0x2A8
};

struct Lambda
{
    Owner** ppOwner;
    void* pArg;

    unsigned int PowerArmor_lambda_08bf08a3_operator_call(const Stack& arStack) const;
};

unsigned int Lambda::PowerArmor_lambda_08bf08a3_operator_call(const Stack& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return BSContainer::Continue;
        if (!*ppOwner)
            return BSContainer::Continue;
        if ((*ppOwner)->checker.Check(PowerArmor_GetArmorKeyword(), 0))
            return BSContainer::Continue;
    }
    if (*ppOwner)
    {
        Handler* handler = &(*ppOwner)->handler;
        if (handler)
            handler->BSTArray_ForEach_SetAddonTextureDegradeFunctor(pArg);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_08bf08a3_operator_call

// @f4 0x1409d6f40  game/ai/AIProcess.h:1441
namespace ns_PowerArmor_lambda_85c388a5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PowerArmor_lambda_85c388a5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_85c388a5_operator_call

// @f4 0x1409d6f90  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_PowerArmor_lambda_60a61ec4_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t PowerArmor_lambda_b13e0143_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = PowerArmor_lambda_b13e0143_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t PowerArmor_lambda_60a61ec4_operator_call(const Entry* entry);
};

int32_t EntryVisitor::PowerArmor_lambda_60a61ec4_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_PowerArmor_lambda_60a61ec4_operator_call

// @f4 0x1409d7010  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_PowerArmor_lambda_e8c66abf_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t PowerArmor_lambda_16dcd331_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = PowerArmor_lambda_16dcd331_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t PowerArmor_lambda_e8c66abf_operator_call(const Entry* entry);
};

int32_t EntryVisitor::PowerArmor_lambda_e8c66abf_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_PowerArmor_lambda_e8c66abf_operator_call

// @f4 0x1409d70a0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PowerArmor_lambda_35866f85_operator_call {
struct BaseForm {
    void* vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct CountedItem {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t count;
};

struct VisitParam {
    uint32_t count;
    BaseForm* form;
};

struct VisitContext {
    BaseForm* form;
    CountedItem* item;
};

struct NameHolder {
    void* first;
};

struct VisitClosure {
    VisitContext* context;
    NameHolder* holder;
};

struct ApplyArgs {
    BaseForm** form;
    void* first;
};

void BGSInventoryItem_ForEachStack_lambda_37ec90b4(VisitContext* context, ApplyArgs* args);

// PowerArmor_lambda_35866f85_operator_call: records the visited form and count, and applies it when it is the expected form type.
int32_t PowerArmor_lambda_35866f85_operator_call(VisitClosure* self, VisitParam* param)
{
    if (param) {
        VisitContext* context = self->context;
        BaseForm* paramForm = param->form;
        uint32_t count = param->count;
        context->form = paramForm;
        if (context->item) {
            if (count < 1)
                count = 1;
            context->item->count = count;
        }
        VisitContext* current = self->context;
        BaseForm* form = current->form;
        if (form && form->formType == 0x1d) {
            BaseForm* local = form;
            ApplyArgs args;
            args.first = self->holder->first;
            args.form = &local;
            BGSInventoryItem_ForEachStack_lambda_37ec90b4(current, &args);
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_35866f85_operator_call

// @f4 0x1409d7140  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_PowerArmor_lambda_ae2713e4_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t PowerArmor_lambda_1574ab7f_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = PowerArmor_lambda_1574ab7f_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t PowerArmor_lambda_ae2713e4_operator_call(const Entry* entry);
};

int32_t EntryVisitor::PowerArmor_lambda_ae2713e4_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_PowerArmor_lambda_ae2713e4_operator_call

// @f4 0x1409d71c0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_PowerArmor_lambda_576f6a9b_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int PowerArmor_lambda_efda3b11_operator_call(void* object, void* found, uint32_t* source);

int PowerArmor_lambda_576f6a9b_operator_call(void** object, uint32_t* arData)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (found != NULL)
        return PowerArmor_lambda_efda3b11_operator_call(*object, found, arData);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_576f6a9b_operator_call

// @f4 0x1409d7230  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PowerArmor_lambda_329ee52b_operator_call {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t type;
};

struct ItemSelection
{
    uint32_t quantity;
    Form* form;
};

struct StackData
{
    void* dispatch;
    void* next;
    void* instanceData;
    void* extraData;
    uint32_t quantity;
};

struct SelectedItem
{
    Form* form;
    StackData* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
        {
            stack->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct SelectionContext;
struct ActorVisit
{
    Form* const* actor;
    SelectionContext* context;
};

void BGSInventoryItem_ForEachStack_lambda_08bf08a3(SelectedItem* item, const ActorVisit& visit);

struct ItemVisitor
{
    SelectedItem* item;
    SelectionContext** context;

    uint32_t PowerArmor_lambda_329ee52b_operator_call(const ItemSelection* selection);
};

uint32_t ItemVisitor::PowerArmor_lambda_329ee52b_operator_call(const ItemSelection* selection)
{
    if (selection)
    {
        item->Set(selection->form, selection->quantity);
        SelectedItem* selectedItem = item;
        Form* form = selectedItem->form;
        if (form && form->type == 0x1d)
        {
            SelectionContext** visitContext = context;
            Form* actor = form;
            ActorVisit visit;
            visit.context = *visitContext;
            visit.actor = &actor;
            BGSInventoryItem_ForEachStack_lambda_08bf08a3(selectedItem, visit);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_329ee52b_operator_call

// @f4 0x1409d72b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSMod_Attachment_Mod_BSScrapArrayAllocator {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add_BGSMod_Attachment_Mod_BSScrapArrayAllocator(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_BGSMod_Attachment_Mod_BSScrapArrayAllocator

// @f4 0x1409d7310  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PowerArmor {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BGSInventoryItem_ctor_Stack(void* a1, void* a2, void* a3);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_PowerArmor(void* pThis, void* aP0, void* aP1) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
        if (elem) {
            BGSInventoryItem_ctor_Stack(elem, aP0, aP1);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_PowerArmor

// @f4 0x1409d73a0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TESObjectARMO {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_TESObjectARMO(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_TESObjectARMO(void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_TESObjectARMO

// @f4 0x1409d7410  bscore/bstarrayalg.h:351
namespace ns_AddUnique_NiAVObject_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_NiAVObject_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_NiAVObject_BSScrapArrayAllocator

// @f4 0x1409d7500  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSInventoryItem_PowerArmor {
void BGSInventoryItem_ctor(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems_BGSInventoryItem_PowerArmor(SlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Slot* slot = &array->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
            BGSInventoryItem_ctor(slot, aP0);
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSInventoryItem_PowerArmor

// @f4 0x1409d7580  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BGSInventoryItem_TESBoundObject_PowerArmor {
void BGSInventoryItem_ctor_Stack(void* item, void* arg1, void* arg2);

struct Item16 {
    void* unk00;
    void* unk08;
};

struct ItemArrayOwner {
    Item16* items;
};

void BSTArray_ConstructItems_BGSInventoryItem_TESBoundObject_PowerArmor(ItemArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1)
{
    Item16* item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        if (item != 0) {
            BGSInventoryItem_ctor_Stack(item, aP0, aP1);
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSInventoryItem_TESBoundObject_PowerArmor

// @f4 0x1409d7620  bscore/bstarrayalg.h:197
int32_t Find_NiAVObject_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1409d7670  bscore/bstarrayalg.h:220
namespace ns_Find_NiAVObject_BSScrapArrayAllocator_NiAVObject {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

// Finds the index of the slot whose object pointer matches the key's, or -1.
int Find_NiAVObject_BSScrapArrayAllocator_NiAVObject(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_NiAVObject_BSScrapArrayAllocator_NiAVObject

// @f4 0x1409d76c0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_QueueAddonsFunctor {
struct Visitor;

// A 16-byte entry.
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

uint32_t QueueAddonsFunctor_operator_call(Visitor* visitor, Entry* entry); // 1 to continue

struct List
{
    uint32_t BSTArray_ForEach_QueueAddonsFunctor(Visitor* visitor);

    Entry* begin() { return size == 0 ? NULL : entries; }
    Entry* end() { return size == 0 ? NULL : entries + size; }

    Entry* entries; // 0x00
    uint64_t         unk08;
    uint32_t         size;    // 0x10
};

// Visits every entry until the visitor returns something other than 1, and returns that.
uint32_t List::BSTArray_ForEach_QueueAddonsFunctor(Visitor* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *this)
    {
        result = QueueAddonsFunctor_operator_call(functor, &entry);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_QueueAddonsFunctor

// @f4 0x1409d7730  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SetAddonTextureDegradeFunctor {
// addr: 0x1409d7730
// src: reasoned, PC_PDB_2019 0x1409d7730
// BSTArray<TESObjectARMO::ArmorAddon>::ForEach with SetAddonTextureDegradeFunctor




bool DemandAndSetTextureDegrade(TESModel* apModel, void* apData);

class TESObjectARMA
{
public:
    TESModel* TESObjectARMA_GetBipedTESModel(SEX aeSex);
    TESModel* TESObjectARMA_GetBipedTESModel1stPerson(SEX aeSex);
};

struct LocalArmorAddon
{
    uint16_t usIndex;           // 0x00
    TESObjectARMA* pArmorAddon; // 0x08
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct SetAddonTextureDegradeFunctor
{
    SEX eSex;       // 0x00
    bool bAllResourcesAvailable;   // 0x04

    ForEachResult operator()(const LocalArmorAddon& arAddon)
    {
        TESObjectARMA* pAddon = arAddon.pArmorAddon;
        if (pAddon)
        {
            TESModel* pModel = pAddon->TESObjectARMA_GetBipedTESModel(eSex);
            if (pModel)
                bAllResourcesAvailable = DemandAndSetTextureDegrade(pModel, 0);
            pModel = pAddon->TESObjectARMA_GetBipedTESModel1stPerson(eSex);
            if (pModel)
                bAllResourcesAvailable = DemandAndSetTextureDegrade(pModel, 0);
        }
        return bAllResourcesAvailable ? kContinue : kStop;
    }
};

struct Array
{
    LocalArmorAddon* pData;    // 0x00
    uint32_t uiCapacity;            // 0x08
    uint32_t uiPad;                 // 0x0c
    uint32_t uiSize;                // 0x10

    ForEachResult BSTArray_ForEach_SetAddonTextureDegradeFunctor(SetAddonTextureDegradeFunctor& arFunctor) const;
    bool empty() const { return uiSize == 0; }
    LocalArmorAddon* begin() const { return empty() ? 0 : pData; }
    LocalArmorAddon* end() const { return empty() ? 0 : pData + uiSize; }
};

ForEachResult Array::BSTArray_ForEach_SetAddonTextureDegradeFunctor(SetAddonTextureDegradeFunctor& functor) const
{
    ForEachResult eResult = kContinue;
    LocalArmorAddon* pIter = begin();
    LocalArmorAddon* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_SetAddonTextureDegradeFunctor

// @f4 0x1409d7800  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad00[0x10];
        Stack* pNextStack;
    };

    unsigned int GetStackCount() const;

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = pStackData;
        while (pStack)
        {
            arFunctor(*pStack, eResult);
            pStack = pStack->pNextStack;
            if (eResult == BSContainer::kContinue)
                continue;
            break;
        }
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::Stack::IsUIEqual
bool BGSInventoryItem_Stack_operator_eq(const BGSInventoryItem::Stack* apStack, const BGSInventoryItem::Stack* apOther);

// Counts the stacks before the first one that looks the same in the UI as the reference item's stack.
struct CountStacksBeforeFunctor
{
    __forceinline void operator()(const BGSInventoryItem::Stack& arStack, BSContainer::ForEachResult& arResult) const
    {
        if (BGSInventoryItem_Stack_operator_eq(rItem.pStackData, &arStack))
            arResult = BSContainer::kStop;
        else
            ++ruiCount;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// The lambda in PowerArmor.cpp: finds the stack index of the reference item among the inventory's items of the same form.
struct FindStackIndexFunctor
{
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arItem.pObject == rItem.pObject)
        {
            CountStacksBeforeFunctor kCounter = { rItem, ruiCount };
            eResult = arItem.ForEachStack(kCounter);
            if (ruiCount >= arItem.GetStackCount())
                ruiCount = 0;
        }
        return eResult;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1409d7800
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindStackIndexFunctor>(const FindStackIndexFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40

// @f4 0x1409d78f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_037cda40 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_037cda40

// @f4 0x1409d7940  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_053df561_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_053df561_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561

// @f4 0x1409d79b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_053df561 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(LockedContainer* container, LockedVisitor& visitor) throw();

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
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_053df561

// @f4 0x1409d7a00  bscore/BSTArray.h:700
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_0b2b5b05 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class TESRace;
class EnchantmentItem;
class DestructibleObjectData;
class BGSSoundDescriptorForm;
class BGSMaterialType;
class BGSTransform;

// PowerArmor::GetFrameKeyword (unbound in f4decomp_symbols.json)
extern "C" BGSKeyword* PowerArmor_GetFrameKeyword();

class TESObjectREFR
{
public:
    bool WornHasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};


class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString FullName;
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t usAmountofEnchantment;
    uint16_t usCastingType;
};


class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel
{
};

class TESModelRDT : public TESModel
{
};

class BGSModelMaterialSwap : public TESModelTextureSwap
{
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture
{
};


class TESBipedModelForm : public BaseFormComponent
{
public:
    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT ConstraintTemplate;
};





class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& aFunctor) const
    {
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            if (aFunctor(pKeywordsA[i]) == BSContainer::Stop)
                i = uiNumKeywords;
        }
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};


class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
    };

    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

struct ArmorFindFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO** ppOut;
    bool* pbFound;
};

struct KeywordMatchFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO* pArmor;
    TESObjectARMO** ppOut;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        if (apKeyword != PowerArmor_GetFrameKeyword() && pRef->WornHasKeyword(apKeyword))
        {
            *ppOut = pArmor;
            *pbFound = true;
        }
        return *pbFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1409d7a00
template <>
template <>
BSContainer::ForEachResult BSTArray<TESObjectARMO*, BSScrapArrayAllocator>::ForEach<ArmorFindFunctor>(const ArmorFindFunctor& aFunctor) const
{
    BSContainer::ForEachResult eRes = BSContainer::Continue;
    iterator it = { begin() };
    TESObjectARMO** pEnd = end();
    for (; it.pCur != pEnd; ++it.pCur)
    {
        TESObjectARMO* pArmor = *it.pCur;
        KeywordMatchFunctor kMatch;
        kMatch.pRef = aFunctor.pRef;
        kMatch.pArmor = pArmor;
        kMatch.ppOut = aFunctor.ppOut;
        kMatch.pbFound = aFunctor.pbFound;
        pArmor->ForEachKeyword(kMatch);
        BGSKeyword* pDefault = pArmor->GetDefaultKeyword();
        if (pDefault && pDefault != PowerArmor_GetFrameKeyword() && kMatch.pRef->WornHasKeyword(pDefault))
        {
            *kMatch.ppOut = pArmor;
            *kMatch.pbFound = true;
        }
        eRes = *aFunctor.pbFound ? BSContainer::Stop : BSContainer::Continue;
        if (eRes != BSContainer::Continue)
            break;
    }
    return eRes;
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_0b2b5b05

// @f4 0x1409d7b50  bscore/BSTArray.h:700
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0c015b9e {
struct Element
{
    uint8_t unknown000[0x58];
};

class Visitor
{
public:
    uint32_t PowerArmor_lambda_0c015b9e_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0c015b9e(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0c015b9e(Visitor* functor)
{
    Element* element = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    uint32_t result = 1;
    while (element != end)
    {
        result = functor->PowerArmor_lambda_0c015b9e_operator_call(element);
        if (result != 1)
            break;
        ++element;
    }
    return result;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0c015b9e

// @f4 0x1409d7bc0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6da538b7 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t PowerArmor_lambda_6da538b7_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_6da538b7(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_6da538b7(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->PowerArmor_lambda_6da538b7_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6da538b7

// @f4 0x1409d7c30  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct QueueAddonsFunctor;

void* PowerArmor_GetArmorKeyword();

struct BGSKeywordForm
{
    virtual void unk00();
    virtual bool IsValid(void* apContext, bool abFlag);
};

struct ArmorAddonArray
{
    BSContainer::ForEachResult BSTArray_ForEach_QueueAddonsFunctor(QueueAddonsFunctor& arFunctor) const;
};

struct TESObjectARMO
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x210 - 0x1b];
    BGSKeywordForm kEquipCheck;
    uint8_t unk218[0x2a8 - 0x218];
    ArmorAddonArray kAddons;
};

struct Stack
{
    uint8_t unk00[0x10];
    Stack* pNextStack;
    uint8_t unk18[0x24 - 0x18];
    uint16_t usFlags;

    bool IsEquipped() const { return ((usFlags >> 4) & 1) != 0; }
    bool HasSlotFlags() const { return (usFlags & 7) != 0; }
};

struct BGSInventoryItem
{
    TESObjectARMO* pObject;
    Stack* pStackData;
};

struct QueueArmorAddonsClosure
{
    QueueAddonsFunctor& rFunctor;

    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESObjectARMO* pArmor = arItem.pObject;
        if (pArmor && pArmor->formType == 0x1D)
        {
            QueueAddonsFunctor& rAddonFunctor = rFunctor;
            Stack* pStack = arItem.pStackData;
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            do
            {
                if (!pStack)
                    break;
                if (pStack->IsEquipped() || (pStack->HasSlotFlags() && !pArmor->kEquipCheck.IsValid(PowerArmor_GetArmorKeyword(), false)))
                {
                    ArmorAddonArray* pAddons = &pArmor->kAddons;
                    if (pAddons)
                        pAddons->BSTArray_ForEach_QueueAddonsFunctor(rAddonFunctor);
                }
                eResult = BSContainer::kContinue;
                pStack = pStack->pNextStack;
            } while (eResult == BSContainer::kContinue);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1409d7c30
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<QueueArmorAddonsClosure>(const QueueArmorAddonsClosure& arFunctor) const
{
    for (auto& rItem : *this)
    {
        if (arFunctor(rItem) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd

// @f4 0x1409d7d20  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_d6afe4bd {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d6afe4bd

// @f4 0x1409d7d70  bscore/BSTArray.h:700
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_37cea51c {

struct Item
{
    char pad00[0x208];
    Handler handler;      // 0x208 (address passed on)
};

struct Packet
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
    Item** item;          // 0x18
};

struct Visitor
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
};

void BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(void* handler, Packet* packet) throw();

struct ItemList
{
    char pad00[8];
    Item** data;          // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t size;                  // 0x18

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_37cea51c(Visitor* visitor);
};

int ItemList::BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_37cea51c(Visitor* functor)
{
    Item** it = begin();
    Item** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        Item* item = *it;
        Packet packet = { functor->first, functor->cancel, functor->third, &item };
        BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(&item->handler, &packet);
        result = *functor->cancel == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_37cea51c

// @f4 0x1409d7e30  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c8558838 {
class Item;

class ItemVisitor
{
public:
    uint32_t PowerArmor_lambda_c8558838_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_lambda_c8558838(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_c8558838(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->PowerArmor_lambda_c8558838_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c8558838

// @f4 0x1409d7ea0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_53e9ad93 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_53e9ad93_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_53e9ad93(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_53e9ad93_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_53e9ad93

// @f4 0x1409d7f10  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_6471e187_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_6471e187_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187

// @f4 0x1409d7f80  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_6471e187 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(LockedContainer* container, LockedVisitor& visitor) throw();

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
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6471e187

// @f4 0x1409d7fd0  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a {
struct ItemForm;
struct InventoryManager;

struct TBO_InstanceData
{
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct ObjectInstance
{
    ItemForm* form;
    TBO_InstanceData* data;
};

struct ItemIterator
{
    ItemForm** position;

    explicit ItemIterator(ItemForm** start) : position(start) {}
    ItemForm*& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const ItemIterator& end) const { return position != end.position; }
};

struct ItemArray
{
    void* dispatch;
    ItemForm** entries;
    uint64_t capacity;
    uint32_t count;
};

struct FindPowerArmorUnwearablesConditionFunctor
{
    void* dispatch;
    Actor* actor;
};

struct Visitor
{
    FindPowerArmorUnwearablesConditionFunctor* target;
};

extern InventoryManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
void BGSObjectInstance_ctor_TESForm(ObjectInstance* instance, ItemForm* form, TBO_InstanceData* data);
void ActorEquipManager_UnequipObject(InventoryManager* manager, Actor* actor, ObjectInstance* instance, uint32_t count,
                  void* extra, int32_t slot, bool silent, bool force, bool playSound, bool defer, void* request);

uint32_t BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a(const ItemArray* items, Visitor* functor)
{
    const uint32_t count = items->count;
    ItemForm** begin = 0;
    if (count)
        begin = items->entries;
    ItemIterator current(begin);
    ItemIterator end(count == 0 ? 0 : items->entries + count);

    for (; current != end; ++current)
    {
        ItemIterator& cursor = current;
        ObjectInstance instance;
        BGSObjectInstance_ctor_TESForm(&instance, *cursor, 0);
        ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, functor->target->actor, &instance, 1,
                     0, -1, false, true, false, false, 0);
        TBO_InstanceData* data = instance.data;
        if (data && !_InterlockedDecrement(&data->uiRefCount))
            data->DeleteThis(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a

// @f4 0x1409d80e0  shared/tesforms/world/BGSLoadedReferenceCollection.h:58
namespace ns_LoadedReferenceMap_ForEach_lambda_8b84efe2 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_8b84efe2(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_8b84efe2(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_8b84efe2((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_8b84efe2

// @f4 0x1409d81e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_41933b2e {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int PowerArmor_lambda_e1854635_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return PowerArmor_lambda_e1854635_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_41933b2e(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_41933b2e

// @f4 0x1409d8270  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_41933b2e {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_41933b2e(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_41933b2e(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_41933b2e

// @f4 0x1409d82c0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d {
// One inventory entry: the object and its stack of extra data.  src: PDB 1.10.155
class TESBoundObject;

// The visitor a caller hands to the array iteration.  src: PDB 1.10.155
struct InventoryItemVisitor;

// The visitor's operator(): returns 1 to keep iterating, anything else to stop.  src: PDB 1.10.155
int PowerArmor_lambda_9b45627d_operator_call(__int64 visitor, __int64 item);

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>: the heap block first, then the element count.
// src: PDB 1.10.155
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Visits every inventory entry until the visitor asks to stop; returns the visitor's last answer.
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach  src: PDB 1.10.155
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(const InventoryItemArray& items, const InventoryItemVisitor& functor)
{
    unsigned int count = items.size;
    BGSInventoryItem* itemEnd = nullptr;
    BGSInventoryItem* item = nullptr;
    if (count != 0) {
        item = (BGSInventoryItem*)items.data;
        itemEnd = item + count;
    }
    int result = 1;
    while (item != itemEnd) {
        result = PowerArmor_lambda_9b45627d_operator_call((__int64)&functor, (__int64)item);
        if (result != 1)
            break;
        ++item;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d

// @f4 0x1409d8330  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_9b45627d {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_9b45627d

// @f4 0x1409d8380  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class ExtraDataList;

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESFormLayout
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20, flags at 0x24)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
        // Stack flag 5.
        bool QFlag5() const { return bFlag5; }

        unsigned short usFlagsLow : 5;
        unsigned short bFlag5 : 1;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Remembers the first armor stack with stack flag 5 set (bit 5 of its flags).
struct FlaggedStackMatcher
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.QFlag5())
        {
            rpItem = pCurrentItem;
            rpStack = &arStack;
        }
        return rpItem ? BSContainer::Stop : BSContainer::Continue;
    }

    const BGSInventoryItem*& rpItem;
    const BGSInventoryItem::Stack*& rpStack;
    const BGSInventoryItem* pCurrentItem;
};

// The lambda in PowerArmor.cpp that finds the power armor piece whose stack has flag 5.
class lambda_9fb7a8de59feceedd84ebf62bb0fc349
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const TESFormLayout* pObject = reinterpret_cast<const TESFormLayout*>(arItem.pObject);
        if (pObject && pObject->cFormType == 0x1d)
        {
            const FlaggedStackMatcher kMatcher = { rpItem, rpStack, &arItem };
            arItem.ForEachStack(kMatcher);
        }
        return BSContainer::Continue;
    }

    const BGSInventoryItem*& rpItem;
    const BGSInventoryItem::Stack*& rpStack;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1409d8380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_9fb7a8de59feceedd84ebf62bb0fc349>(const lambda_9fb7a8de59feceedd84ebf62bb0fc349& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de

// @f4 0x1409d83f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_9fb7a8de {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_9fb7a8de

// @f4 0x1409d8440  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_76959bb4 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool BGSInventoryItem_IsEquipped_uint(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t FindPowerArmorUnwearablesConditionFunctor_operator_call(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (BGSInventoryItem_IsEquipped_uint(item, 0)) {
        return FindPowerArmorUnwearablesConditionFunctor_operator_call(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_76959bb4(HeapItem10Array* array, HeapItem10Visitor** functor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_76959bb4

// @f4 0x1409d84d0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_76959bb4 {
struct Registry;

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_76959bb4(Registry* registry, void* entry);

struct BGSInventoryList
{
    uint8_t reserved[0x58];
    uint64_t DataA_pBuffer;
    uint8_t reserved2[0x18];
    BSReadWriteLock RWLock;

    void BGSInventoryList_ForEach_lambda_76959bb4(void* entry);
};

// Holds a lock for the duration of a scope.
struct LockHolder
{
    BSReadWriteLock* held;

    void Enter(BSReadWriteLock* target)
    {
        held = target;
        BSReadWriteLock_LockForRead(target);
    }
    void Leave()
    {
        if (held)
        {
            BSReadWriteLock_UnlockRead(held);
        }
    }
};

// Passes the entry to the registry while holding the owner's lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_76959bb4(void* arFunctor)
{
    LockHolder holder;
    holder.Enter(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_76959bb4(reinterpret_cast<Registry*>(&DataA_pBuffer), arFunctor);
    holder.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_76959bb4

// @f4 0x1409d8520  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cbfb5b95 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool BGSInventoryItem_IsEquipped_uint(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t PowerArmor_lambda_24d552ec_operator_call(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (BGSInventoryItem_IsEquipped_uint(item, 0)) {
        return PowerArmor_lambda_24d552ec_operator_call(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cbfb5b95(HeapItem10Array* array, HeapItem10Visitor** functor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cbfb5b95

// @f4 0x1409d85b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_cbfb5b95 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cbfb5b95(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cbfb5b95(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_cbfb5b95

// @f4 0x1409d8600  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct SetAddonTextureDegradeFunctor;

void* PowerArmor_GetArmorKeyword();

struct BGSKeywordForm
{
    virtual void unk00();
    virtual bool IsValid(void* apContext, bool abFlag);
};

struct ArmorAddonArray
{
    BSContainer::ForEachResult BSTArray_ForEach_SetAddonTextureDegradeFunctor(SetAddonTextureDegradeFunctor& arFunctor) const;
};

struct TESObjectARMO
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x210 - 0x1b];
    BGSKeywordForm kEquipCheck;
    uint8_t unk218[0x2a8 - 0x218];
    ArmorAddonArray kAddons;
};

struct Stack
{
    uint8_t unk00[0x10];
    Stack* pNextStack;
    uint8_t unk18[0x24 - 0x18];
    uint16_t usFlags;

    bool IsEquipped() const { return ((usFlags >> 4) & 1) != 0; }
    bool HasSlotFlags() const { return (usFlags & 7) != 0; }
};

struct BGSInventoryItem
{
    TESObjectARMO* pObject;
    Stack* pStackData;
};

struct ReequipArmorAddonsClosure
{
    SetAddonTextureDegradeFunctor& rFunctor;

    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESObjectARMO* pArmor = arItem.pObject;
        if (pArmor && pArmor->formType == 0x1D)
        {
            SetAddonTextureDegradeFunctor& rAddonFunctor = rFunctor;
            Stack* pStack = arItem.pStackData;
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            do
            {
                if (!pStack)
                    break;
                if (pStack->IsEquipped() || (pStack->HasSlotFlags() && !pArmor->kEquipCheck.IsValid(PowerArmor_GetArmorKeyword(), false)))
                {
                    ArmorAddonArray* pAddons = &pArmor->kAddons;
                    if (pAddons)
                        pAddons->BSTArray_ForEach_SetAddonTextureDegradeFunctor(rAddonFunctor);
                }
                eResult = BSContainer::kContinue;
                pStack = pStack->pNextStack;
            } while (eResult == BSContainer::kContinue);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1409d8600
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ReequipArmorAddonsClosure>(const ReequipArmorAddonsClosure& arFunctor) const
{
    for (auto& rItem : *this)
    {
        if (arFunctor(rItem) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1

// @f4 0x1409d86f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_58ed5df1 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_58ed5df1

// @f4 0x1409d8740  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a24e71df {


template <class T, class Allocator = BSTArrayHeapAllocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class TESDataHandler
{
public:
    uint8_t ucUnknown00[0xdd0];
    LocalBSTArray<TESForm*> pFormArrayA[2];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct LambdaContext
{
    TESForm** ppCurrent;
    bool* pbFlag;
    void* pContext;
};

int PowerArmor_lambda_5211d430_operator_call(LambdaContext* apContext, TESForm* apForm) throw();

struct FormList
{
    uint64_t uiUnknown00;
    LocalBSTArray<TESForm*> kForms;
};

int BSTArray_ForEach_lambda_a24e71df(FormList* apList, void** functor)
{
    LocalBSTArray<TESForm*>::iterator it = apList->kForms.begin();
    LocalBSTArray<TESForm*>::iterator end = apList->kForms.end();
    for (; it != end; ++it) {
        TESForm* pCurrent = *it;
        bool bFlag = false;
        LambdaContext kContext = { &pCurrent, &bFlag, *functor };
        LocalBSTArray<TESForm*>& kAll = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[0];
        LocalBSTArray<TESForm*>::iterator jt = kAll.begin();
        LocalBSTArray<TESForm*>::iterator jend = kAll.end();
        for (; jt != jend; ++jt) {
            if (*jt && !PowerArmor_lambda_5211d430_operator_call(&kContext, *jt))
                break;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_a24e71df

// @f4 0x1409d8830  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc {
template <class T>
struct ArrayIterator {
    T* ptr;
    ArrayIterator(T* p) : ptr(p) {}
    bool operator!=(const ArrayIterator& other) const { return ptr != other.ptr; }
    ArrayIterator& operator++() { ++ptr; return *this; }
    T& operator*() const { return *ptr; }
};

// Minimal view of the engine's dynamic array: heap block, then the element count.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }


    template <class Functor>
    void ForEach(Functor& functor)
    {
        ArrayIterator<T> it(begin());
        ArrayIterator<T> last(end());
        for (; it != last; ++it) {
            if (functor.QueueAddonsFunctor_operator_call(*it) != 1)
                break;
        }
    }
};

struct BGSAddonEntry {
    void* addon;
    uint64_t unk08;
};

struct QueueAddonsFunctor {
    int QueueAddonsFunctor_operator_call(BGSAddonEntry& entry);
};

struct AddonHolder {
    BSTArray<BGSAddonEntry> addons;
};

struct FormBase {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

struct AddonForm : FormBase {
    uint8_t unk1b;
    uint8_t unk1c[0x284];
};

struct AddonFormFull : AddonForm, AddonHolder {
};

struct FormFunctor {
    QueueAddonsFunctor* functor;
    int operator()(FormBase* form)
    {
        if (form->formType == 0x1d) {
            AddonHolder* holder = static_cast<AddonFormFull*>(form);
            if (holder)
                holder->addons.ForEach(*functor);
        }
        return 1;
    }
};

struct FormList {
    uint64_t unk00;
    BSTArray<FormBase*> forms;
};

// Runs the addon-queueing functor over the addon list of every form of type 0x1d in the list.
int BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc(FormList* list, FormFunctor* functor)
{
    ArrayIterator<FormBase*> it(list->forms.begin());
    ArrayIterator<FormBase*> last(list->forms.end());
    for (; it != last; ++it) {
        if ((*functor)(*it) != 1)
            break;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc

// @f4 0x1409d88f0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_0d312ab5_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_0d312ab5_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5

// @f4 0x1409d8960  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_0d312ab5 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0d312ab5

// @f4 0x1409d89b0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4c18245 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_e4c18245_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4c18245(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_e4c18245_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4c18245

// @f4 0x1409d8af0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_eaddc55d {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_eaddc55d

// @f4 0x1409d8b40  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_f59a42b8_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_f59a42b8_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8

// @f4 0x1409d8bb0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_f59a42b8 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_f59a42b8

// @f4 0x1409d8c00  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a {
struct Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a { void* a; void* b; };

bool BGSInventoryItem_IsEquipped_uint(Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* item, void* arg);
int PowerArmor_lambda_8a9b1853_operator_call(void* context, Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* item);

struct Visitor_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a
{
    void* context;

    int operator()(Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* item)
    {
        if (BGSInventoryItem_IsEquipped_uint(item, 0))
            return PowerArmor_lambda_8a9b1853_operator_call(context, item);
        return 1;
    }
};

struct ItemArray_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a
{
    Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* begin() { return size == 0 ? 0 : data; }
    Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a(Visitor_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a& visit);
};

int ItemArray_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a(Visitor_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a& functor)
{
    Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* it = begin();
    Item16_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = functor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a

// @f4 0x1409d8c90  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_fdcdf72a {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fdcdf72a(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_fdcdf72a

// @f4 0x1409d8ce0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmor_lambda_fde4714d_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmor_lambda_fde4714d_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d

// @f4 0x1409d8d50  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_fde4714d {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock RWLock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_fde4714d

// @f4 0x1409d8da0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_PowerArmor {
struct Keyword;

struct BGSKeywordForm
{
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const Keyword* keyword, void* context);
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;

    BGSKeywordForm* ArmorKeywords()
    {
        const size_t keywordsOffset = 0x210;
        return reinterpret_cast<BGSKeywordForm*>(reinterpret_cast<char*>(this) + keywordsOffset);
    }
};

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    Form** Begin() const { return !size ? 0 : entries; }
    Form** End() const { return !size ? 0 : entries + size; }
};

enum VisitResult { Stop, Continue };

struct CheckOutfitKeywordFunctor
{
    const Keyword* pKeyword;
    bool bfound;

    VisitResult Visit(Form* form)
    {
        if (form->formType == 0x1d && form->ArmorKeywords()->HasKeyword(pKeyword, 0))
            bfound = true;
        return bfound ? Stop : Continue;
    }
};

VisitResult BSTArray_ForEach_PowerArmor(const FormArray* forms, CheckOutfitKeywordFunctor& functor)
{
    Form** current = forms->Begin();
    Form** end = forms->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = functor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_PowerArmor

// @f4 0x1409d8e40  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_a360cf6a {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void RestoreActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

class Actor
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

// The saved value of every actor value, in actor value order.
struct SavedActorValues
{
    uint64_t uiHeader;
    float* pValues;
};

// Restores each actor value of an actor whose saved value is not positive.
struct RestoreSavedValueFunctor
{
    void operator()(const ActorValueInfo& arInfo) const
    {
        const float fSaved = rSaved.pValues[rIndex];
        if (!(fSaved > 0.0f))
            pActor->kActorValueOwner.RestoreActorValue(2, arInfo, fSaved - 1.0f);
        ++rIndex;
    }

    SavedActorValues& rSaved;
    uint32_t& rIndex;
    Actor* pActor;
};

// Calls the functor for each actor value form of the requested type.
struct ForEachFormOfTypeFunctor
{
    const int* pType;
    const RestoreSavedValueFunctor* pFunctor;
};

class TESDataHandler
{
public:
    void ForEachFormOfType(int aeFormType, const ForEachFormOfTypeFunctor& arFunctor);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static void ForEachActorValue(const RestoreSavedValueFunctor& arFunctor, int aeType);

    ActorValueInfo* pNamedValues[0x87];
    BSTArray<ActorValueInfo*> kIndexedValues;
};

// Type 5 walks the indexed actor value list; any other type walks the actor value forms of that type.
void ActorValue::ForEachActorValue(const RestoreSavedValueFunctor& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        for (ActorValueInfo* pInfo : QInstance().kIndexedValues)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ForEachFormOfTypeFunctor kVisitor = { &aeType, &arFunctor };
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(AVIF_ID, kVisitor);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_a360cf6a

// @f4 0x1409d8f30  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_2fc8e0af {
// ActorValue_ForEachActorValue_lambda_2fc8e0af: hands the actor values of one type to PowerArmor_lambda_2fc8e0af_operator_call with the visitor until it answers 0. For the
// condition type the list is ActorValue's condition values; otherwise every actor value form of that type (or of any
// type for 10), leaving out those with flag bit 1. Names after CommonLibF4 (ActorValueInfo.h, TESDataHandler.h,
// TESForms.h); the classes are private stand-ins (untouched ranges by offset), BSTArray from include/.


class TESForm
{
};

class ActorValueInfo : public TESForm
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint8_t unknown000[0x16c];
    uint32_t flags;
    int32_t avType;
};

template <class T>
struct PointerArray
{
    bool empty() const { return base.size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(allocator.data); }
    T** end() { return empty() ? 0 : static_cast<T**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ActorValue
{
public:
    uint8_t unknown000[0x438];
    PointerArray<ActorValueInfo> conditionActorValues;
};

const uint32_t kAVIF = 0x62;   // the actor value form type (CommonLibF4 TESForms.h)

class TESDataHandler
{
public:
    uint8_t unknown000[0x68];
    PointerArray<TESForm> formArrays[kAVIF + 1];
};

const int32_t kCondition = 5;   // AVType (CommonLibF4 ActorValueInfo.h)
const int32_t kAnyType = 10;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();          // ActorValue::GetSingleton (src: CommonLibF4 id 405390)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // TESDataHandler::singleton (src: CommonLibF4 id 711558)
int PowerArmor_lambda_2fc8e0af_operator_call(Visitor* visitor, ActorValueInfo* info);

void ActorValue_ForEachActorValue_lambda_2fc8e0af(Visitor* arFunctor, int32_t aeType)
{
    if (aeType == kCondition)
    {
        for (ActorValueInfo* info : BSTSingletonImplicit_ActorValue_QInstance()->conditionActorValues)
        {
            if (info && !PowerArmor_lambda_2fc8e0af_operator_call(arFunctor, info))
                return;
        }
    }
    else
    {
        for (TESForm* form : BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[kAVIF])
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(form);
            if (info && (aeType == kAnyType || info->avType == aeType) && !info->IsFlagSet(1))
            {
                if (!PowerArmor_lambda_2fc8e0af_operator_call(arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_2fc8e0af

// @f4 0x1409d9010  game/ai/PowerArmor.cpp:2336
namespace ns_ForEachArmorAddonToBeReequipped_QueueAddonsFunctor {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_35866f85(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void ForEachArmorAddonToBeReequipped_QueueAddonsFunctor(uint64_t arWearer, uint64_t functor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arWearer + 0xf8);
    localState2 = functor;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_35866f85(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace ns_ForEachArmorAddonToBeReequipped_QueueAddonsFunctor

// @f4 0x1409d90a0  game/ai/PowerArmor.cpp:2336
namespace ns_ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_329ee52b(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor(uint64_t arWearer, uint64_t functor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arWearer + 0xf8);
    localState2 = functor;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_329ee52b(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace ns_ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor

// @f4 0x1409d9130  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_1574ab7f {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_1574ab7f(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_1574ab7f

// @f4 0x1409d9160  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_16dcd331 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_16dcd331(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_16dcd331

// @f4 0x1409d9190  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_b13e0143 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_b13e0143(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_b13e0143

// @f4 0x1409d91c0  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_ce0f86c7 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_ce0f86c7(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_ce0f86c7

// @f4 0x1409d91f0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_0c6a0be4 {
class NiAVObject;
// addr: 0x1409d91f0
// src: PC_PDB_2019 0x1409d91f0
// src: public symbol name NiNode::ForEachChild, PC_PDB_2019 0x1409d91f0

class LocalBSFixedString
{
public:
    const char* data;
};


enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};

// Extra data naming the mod a part of the model came from.
class ModPartExtraData
{
public:
    void* __vftable;
    char m_pad[0x18];
    class NiAVObject* pAttachedObject;    // +0x20
    unsigned int uiModID;                   // +0x28
    char m_pad2C;
    bool bHasAttachedObject;                // +0x2d
};

// Vtable up to the slot this function calls.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

ModPartExtraData* NiObjectNET_GetExtraData(const NiAVObject* apObject, const LocalBSFixedString& arName);

class Mod;
Mod* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);

class ObjectArray;
unsigned int AddUnique_NiAVObject_BSScrapArrayAllocator(ObjectArray& arArray, NiAVObject* const& arItem);

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

extern LocalBSFixedString BSConnectPoint_ChildOrigin_TagS;

// Collects every geometry child, and its attached object, that came from the captured mod.
struct CollectModGeometryFunctor
{
    Mod* const& rpMod;
    ObjectArray& rObjects;

    ForEachResult operator()(NiAVObject* apChild) const
    {
        NiAVObject* pObject = apChild;
        if (apChild->IsGeometry())
        {
            const ModPartExtraData* pExtra = NiObjectNET_GetExtraData(apChild, BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->uiModID && BGSObjectInstanceExtra_GetModFromID(pExtra->uiModID) == rpMod)
            {
                AddUnique_NiAVObject_BSScrapArrayAllocator(rObjects, pObject);
                if (pExtra->bHasAttachedObject)
                {
                    pObject = pExtra->pAttachedObject;
                    if (pObject)
                    {
                        AddUnique_NiAVObject_BSScrapArrayAllocator(rObjects, pObject);
                    }
                }
            }
        }
        return FER_CONTINUE;
    }
};

class NiNode : public NiAVObject
{
public:
    ForEachResult NiNode_ForEachChild_lambda_0c6a0be4(const CollectModGeometryFunctor& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

ForEachResult NiNode::NiNode_ForEachChild_lambda_0c6a0be4(const CollectModGeometryFunctor& aFunctor) const
{
    ForEachResult eResult = FER_CONTINUE;
    for (unsigned int i = 0; eResult == FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiPointer<NiAVObject> spChild = m_kChildren.GetAt(i);
        if (spChild)
            eResult = aFunctor(spChild);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_0c6a0be4

// @f4 0x1409d92c0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_e35733d4 {

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Vtable of NiObject/NiAVObject up to the slots this function calls; the other slots are not named here.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled);
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET
{
};


template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class TESForm
{
public:
    void* __vftable;
    char m_pad08[0x14 - 0x08];
    unsigned int formID;  // +0x14
};

// Extra data that tags a geometry with the form it belongs to.
class FormIDExtraData
{
public:
    char m_pad[0x28];
    unsigned int formID;  // +0x28
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;  // extra data name

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x1409d92c0
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
        {
            eResult = aFunctor(pChild);
        }
    }
    return eResult;
    return BSContainer::FER_CONTINUE;
}

// The lambda: culls every geometry child whose extra data names the captured form.
struct CullFormGeometryFunctor
{
    TESForm* const& pForm;

    BSContainer::ForEachResult operator()(NiAVObject* pChild) const
    {
        if (pChild->IsGeometry())
        {
            const FormIDExtraData* pExtra = (const FormIDExtraData*)pChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->formID == pForm->formID)
            {
                pChild->SetAppCulled(true);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

template BSContainer::ForEachResult NiNode::ForEachChild<CullFormGeometryFunctor>(const CullFormGeometryFunctor&) const;
}   // namespace ns_NiNode_ForEachChild_lambda_e35733d4

// @f4 0x1409d9360  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_4115239c {
struct TESBoundObject
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
    uint8_t pad1b[5];
};

struct Stack
{
    uint8_t pad00[0x20];
    uint32_t count;
};

// src: PDB 1.10.155
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject
{
    int32_t i_count;
    uint8_t pad04[4];
    TESBoundObject* pObj;
};

struct TESContainer
{
    uint8_t pad00[8];
    ContainerObject** pContainerObjectsA;
    int32_t uiNumContainerObjects;
    uint8_t pad14[4];
};

struct InventoryState
{
    BGSInventoryItem* ritem;
    void** output;
};

extern "C" BGSInventoryItem* BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(void* array, const BGSInventoryItem* item);

// src: PDB 1.10.155
uint32_t TESContainer_ForEachContainerObject_lambda_4115239c(TESContainer* list, InventoryState* arFunc)
{
    uint32_t index = 0;
    uint32_t next = 1;
    if (static_cast<uint32_t>(list->uiNumContainerObjects) > index)
    {
        next = index + 1;
        do
        {
            ContainerObject* entry = list->pContainerObjectsA[index];
            if (entry != nullptr)
            {
                int32_t itemIndex = entry->i_count;
                BGSInventoryItem* ritem = arFunc->ritem;
                ritem->pObject = entry->pObj;
                Stack* stack = ritem->spStackData;
                if (stack != nullptr)
                {
                    if (static_cast<uint32_t>(itemIndex) < next)
                        itemIndex = static_cast<int32_t>(next);
                    stack->count = static_cast<uint32_t>(itemIndex);
                }
                if (arFunc->ritem->pObject->cFormType == 0x1d)
                    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(*arFunc->output, arFunc->ritem);
            }
            ++index;
        } while (index < static_cast<uint32_t>(list->uiNumContainerObjects));
        return next;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_4115239c

// @f4 0x1409d9400  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_329ee52b {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};





class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};



class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};




class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct SetAddonTextureDegradeFunctor;
}

BGSKeyword* PowerArmor_GetArmorKeyword();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetAddonTextureDegradeFunctor>
void BSTArray_ForEach_SetAddonTextureDegradeFunctor(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const SetAddonTextureDegradeFunctor& arFunctor);


class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    template<class F> BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// Visitor and capture names below are guesses from their use.
struct StackTextureDegradeVisitor {
    TESObjectARMO*& rArmor;
    const SetAddonTextureDegradeFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            BSTArray_ForEach_SetAddonTextureDegradeFunctor(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemTextureDegradeVisitor {
    const SetAddonTextureDegradeFunctor& rFunctor;
};

struct ContainerTextureDegradeVisitor {
    BGSInventoryItem& item;
    ItemTextureDegradeVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackTextureDegradeVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1409d9400
// src: reasoned capture names for the current armor-addon visitor
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTextureDegradeVisitor>(const ContainerTextureDegradeVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_329ee52b

// @f4 0x1409d9530  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_4ddb5175 {

struct ContainerObject
{
    uint32_t quantity;
    Form* form;
};

struct Stack
{
    const void* methods;
    uint32_t references;
    Stack* next;
    void* extraData;
    uint32_t quantity;

    uint32_t& Quantity()
    {
        return quantity;
    }
};

struct BGSInventoryItem
{
    Form* form;
    Stack* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
            stack->Quantity() = quantity < 1 ? 1 : quantity;
    }
};

struct VisitContext;

enum VisitStatus
{
    Stop,
    Continue
};

VisitStatus PowerArmor_lambda_053df561_operator_call(VisitContext*, BGSInventoryItem*);

struct EntryVisitor
{
    BGSInventoryItem* selection;
    VisitContext* context;

    static VisitStatus Visit(const ContainerObject* entry, EntryVisitor* visitor)
    {
        VisitStatus status = Continue;
        if (entry)
        {
            visitor->selection->Set(entry->form, entry->quantity);
            status = PowerArmor_lambda_053df561_operator_call(visitor->context, visitor->selection);
        }
        return status;
    }
};

struct TESContainer
{
    void* allocator;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    VisitStatus ForEachContainerObject(EntryVisitor* visitor);
};

VisitStatus TESContainer::ForEachContainerObject(EntryVisitor* arFunc)
{
    VisitStatus status = Continue;
    for (uint32_t index = 0; index < uiNumContainerObjects; ++index)
    {
        status = EntryVisitor::Visit(pContainerObjectsA[index], arFunc);
        if (status != Continue)
            index = uiNumContainerObjects;
    }
    return status;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_4ddb5175

// @f4 0x1409d95c0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_50683bdc {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t PowerArmor_lambda_6471e187_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = PowerArmor_lambda_6471e187_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_50683bdc(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_50683bdc

// @f4 0x1409d9650  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_79eb443c {
struct Stack
{
    uint8_t unk00[0x20];
    uint32_t count;
};

class TESBoundObject;
struct ContainerObject
{
    uint32_t count;
    void* node;
};

struct BGSInventoryItem
{
    void* node;
    Stack* target;

    void Set(void* newNode, uint32_t newCount)
    {
        node = newNode;
        if (target)
            target->count = newCount < 1 ? 1 : newCount;
    }
};

struct NodeVisitor;
int PowerArmor_lambda_fde4714d_operator_call(NodeVisitor* visitor, BGSInventoryItem* cursor);

struct VisitClosure
{
    BGSInventoryItem* cursor;
    NodeVisitor* visitor;

    int operator()(ContainerObject* entry) const
    {
        int result = 1;
        if (entry)
        {
            cursor->Set(entry->node, entry->count);
            result = PowerArmor_lambda_fde4714d_operator_call(visitor, cursor);
        }
        return result;
    }
};

struct TESContainer
{
    void* unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    int TESContainer_ForEachContainerObject_lambda_79eb443c(VisitClosure& closure);
};

// Points the cursor at each entry's node in turn and runs the visitor on it until the visitor stops.
int TESContainer::TESContainer_ForEachContainerObject_lambda_79eb443c(VisitClosure& arFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_79eb443c

// @f4 0x1409d96e0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_126c710e {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t PowerArmor_lambda_0d312ab5_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = PowerArmor_lambda_0d312ab5_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_126c710e(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_126c710e

// @f4 0x1409d9770  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_99958991 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t PowerArmor_lambda_f59a42b8_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = PowerArmor_lambda_f59a42b8_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_99958991(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_99958991

// @f4 0x1409d9800  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_bbf2af62 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t PowerArmor_lambda_037cda40_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = PowerArmor_lambda_037cda40_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_bbf2af62(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_bbf2af62

// @f4 0x1409d9890  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_35866f85 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};





class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};



class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};




class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct QueueAddonsFunctor;
}

BGSKeyword* PowerArmor_GetArmorKeyword();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::QueueAddonsFunctor>
void BSTArray_ForEach_QueueAddonsFunctor(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const QueueAddonsFunctor& arFunctor);


class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visitor and capture names below are guesses from their use.
struct StackAddonVisitor {
    TESObjectARMO*& rArmor;
    const QueueAddonsFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            BSTArray_ForEach_QueueAddonsFunctor(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemAddonVisitor {
    const QueueAddonsFunctor& rFunctor;
};

struct ContainerItemVisitor {
    BGSInventoryItem& item;
    ItemAddonVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackAddonVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: reasoned; TESContainer walk that queues the armor addons of every armor (form type 0x1d) item
BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_35866f85(TESContainer& arContainer, const ContainerItemVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < arContainer.uiNumContainerObjects; ++i) {
        result = arFunc(arContainer.pContainerObjectsA[i]);
        if (result != kContinue)
            i = arContainer.uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_35866f85

// @f4 0x1409d99c0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c3f739a5 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;


struct Holder {
    Target* target;
    void* owner;
};

uint32_t PowerArmor_lambda_9b45627d_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = PowerArmor_lambda_9b45627d_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_c3f739a5(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c3f739a5

// @f4 0x1409d9a50  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c8ab5a56 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class TESBoundObject:public TESForm {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source lambda and its reference captures.
struct FindFlaggedArmorStack {
 BGSInventoryItem*& foundItem;BGSInventoryItem::Stack*& foundStack;
 BSContainer::ForEachResult operator()(BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x1d) {
   BGSInventoryItem*& itemOutput=foundItem;
   BGSInventoryItem::Stack*& stackOutput=foundStack;
   BGSInventoryItem::Stack* current=item.spStackData.get();
   do {
    if(!current)break;
    if(current->HasFlagBit(5)) {itemOutput=&item;stackOutput=current;}
    current=current->spNextStack.get();
   }while(itemOutput==0);
  }
  return BSContainer::kContinue;
 }
};
struct ContainerArmorStackVisitor {
 BGSInventoryItem& item;FindFlaggedArmorStack& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1409d9a50
// src: reasoned names for the armor stack visitor and its captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorStackVisitor>(const ContainerArmorStackVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c8ab5a56

// @f4 0x1409d9e10  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_24d552ec {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t PowerArmor_lambda_24d552ec_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (PowerArmor_lambda_24d552ec_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_24d552ec

// @f4 0x1409d9ec0  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_8a9b1853 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t PowerArmor_lambda_8a9b1853_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (PowerArmor_lambda_8a9b1853_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_8a9b1853

// @f4 0x1409d9f70  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_e1854635 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t PowerArmor_lambda_e1854635_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (PowerArmor_lambda_e1854635_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_e1854635

// @f4 0x1409da020  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_FindPowerArmorUnwearablesConditionFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t FindPowerArmorUnwearablesConditionFunctor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (FindPowerArmorUnwearablesConditionFunctor_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindPowerArmorUnwearablesConditionFunctor

// @f4 0x1409da0d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_0676c622 {
// addr: 0x1409da0d0
// src: public symbol PC_PDB_2019 0x1409da0d0
// TESDataHandler::ForEachFormOfType with a lambda taking TESForm*

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

template <class T>
struct Array
{
    T* pData;            // 0x00
    uint32_t uiCapacity; // 0x08
    uint32_t uiPad;      // 0x0c
    uint32_t uiSize;     // 0x10

    bool empty() const { return uiSize == 0; }
    struct Iterator
    {
        T* pCur;

        Iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
    };

    Iterator begin() { return Iterator(empty() ? 0 : pData); }
    Iterator end() { return Iterator(empty() ? 0 : pData + uiSize); }
};

struct LocalTESForm;

struct Pair
{
    LocalTESForm* pKey; // 0x00
    void* pValue;            // 0x08
};

struct LocalTESForm
{
    char pad00[0x10];
    uint32_t uiFlags;  // 0x10
    uint32_t uiFormID; // 0x14
    char pad18[2];
    uint8_t ucFormType; // 0x1a
    char pad1b[0x35];
    Array<Pair>* pList; // 0x50
    char pad58[8];
    LocalTESForm* pLinked; // 0x60

    bool IsDeleted() const { return (uiFlags >> 5) & 1; }
};

struct Lambda
{
    LocalTESForm* pKeyword;
    LocalTESForm** ppOut;

    ForEachResult operator()(LocalTESForm* apForm) const
    {
        LocalTESForm* pForm = apForm;
        if (pForm->ucFormType == 0x8f && !pForm->IsDeleted())
        {
            Array<Pair>* pList = pForm->pList;
            if (pList)
            {
                Array<Pair>::Iterator kIter = pList->begin();
                if (kIter != pList->end())
                {
                    LocalTESForm* pKey = (*kIter).pKey;
                    if (pKey && pKey->uiFormID == pKeyword->uiFormID)
                    {
                        LocalTESForm* pLinked = pForm->pLinked;
                        if (pLinked && pLinked->ucFormType == 0x90)
                            *ppOut = pLinked;
                    }
                }
            }
        }
        return static_cast<ForEachResult>(*ppOut == 0);
    }
};

class TESDataHandler
{
public:
    char pad00[0x68];
    Array<LocalTESForm*> kFormArrays[1];

    void TESDataHandler_ForEachFormOfType_lambda_0676c622(int aeType, Lambda& arFunc);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_0676c622(int aeType, Lambda& arFunc)
{
    for (LocalTESForm* pForm : kFormArrays[aeType])
    {
        ForEachResult eResult = kContinue;
        if (pForm)
            eResult = arFunc(pForm);
        if (eResult == kStop)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0676c622

// @f4 0x1409da1b0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_14c69e20 {
struct ListItem;

struct ListItemVisitor {
    int PowerArmor_lambda_14c69e20_operator_call(ListItem* item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct TESDataHandler {
    void TESDataHandler_ForEachFormOfType_lambda_14c69e20(int list, ListItemVisitor* visitor);

    void* mLock;
    void* pSinksA_pBuffer;
    void* unk10;
    void* unk18;
    void* pPendingRegistersA_pBuffer;
    void* unk28;
    void* unk30;
    void* pPendingUnregistersA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* pObjectList;
    ItemArray lists[1];
};

// Visits every non-null item of one list until the visitor returns 0.
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_14c69e20(int aeType, ListItemVisitor* arFunc)
{
    ItemArray& a = lists[aeType];
    ListItem** it = 0;
    if (a.size) {
        it = (ListItem**)a.data;
    }
    ListItem** end = 0;
    if (a.size) {
        end = (ListItem**)a.data + a.size;
    }
    for (; it != end; ++it) {
        if (*it && !arFunc->PowerArmor_lambda_14c69e20_operator_call(*it)) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_14c69e20

// @f4 0x1409da220  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_5211d430 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int PowerArmor_lambda_5211d430_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && PowerArmor_lambda_5211d430_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_5211d430

// @f4 0x1409da290  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2bab55ca {
struct Item;
int PowerArmor_lambda_2bab55ca_operator_call(void* visitor, Item* item);

struct ItemList
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

struct TESDataHandler
{
    char pad000[0x68];
    ItemList lists[1];    // 0x68, stride 0x18
    void ForEachFormOfType(int listIndex, void* visitor);
};

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{
    ItemList& list = lists[aeType];
    Item** it = list.begin();
    Item** last = list.end();
    for (; it != last; ++it)
    {
        if (*it && !PowerArmor_lambda_2bab55ca_operator_call(arFunc, *it))
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2bab55ca

// @f4 0x1409da300  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_6ab38106 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int PowerArmor_lambda_2fc8e0af_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_6ab38106(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (PowerArmor_lambda_2fc8e0af_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_6ab38106

// @f4 0x1409da390  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b9aee67 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

enum ENUM_FORM_ID
{
    FORM_TYPE_OBJECT_MOD = 0x90,   // 'OMOD'
};

// One required item of a recipe (the form and its count).  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>)
struct RequiredItem
{
    TESForm* pForm;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50, its created item at 0x60)
class BGSConstructibleObject : public TESForm
{
public:
    char cCOBJ[0x50 - sizeof(TESForm)];
    BSTArray<RequiredItem>* pRequiredItems;
    TESConditionItem* pConditions;
    TESForm* pCreatedItem;
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

// The lambda in PowerArmor.cpp that finds the mod a recipe makes from the given item (its first required item).
class lambda_9b9aee67d2484279ab02a0f5cf121028
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (!apForm->IsDeleted())
        {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
            BSTArray<RequiredItem>* pItems = pRecipe->pRequiredItems;
            if (pItems)
            {
                BSTArray<RequiredItem>::const_iterator it = pItems->begin();
                if (it != pItems->end() && it->pForm && it->pForm->iFormID == rpItem->iFormID)
                {
                    TESForm* pCreated = pRecipe->pCreatedItem;
                    if (pCreated && pCreated->cFormType == FORM_TYPE_OBJECT_MOD)
                        rpMod = pCreated;
                }
            }
        }
        return rpMod ? BSContainer::Stop : BSContainer::Continue;
    }

    TESForm* const& rpItem;
    TESForm*& rpMod;
};

// Skips the empty entries of a form array.
template <class F>
struct NonNullFormVisitor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
            return rFunctor(apForm);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Calls the functor for each form of a type until it stops.
// src: PC_PDB_2019 0x1409da390
template <class F>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    const NonNullFormVisitor<F> kVisitor = { arFunc };
    const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
    {
        if (kVisitor(*it) == BSContainer::Stop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<lambda_9b9aee67d2484279ab02a0f5cf121028>(ENUM_FORM_ID aeType,
                                                                                       const lambda_9b9aee67d2484279ab02a0f5cf121028& arFunc);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b9aee67

// @f4 0x1409da460  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_af355c13 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:
 unsigned char FormType()const{return *(reinterpret_cast<const char*>(this)+26);}
 unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}
 bool TestFlag(unsigned bit)const{
  // src: PC_PDB_2019 TESForm::iFormFlags16; L0521 measured byte-truncated test.
  unsigned flags=*reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+16);
  unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;
 }
};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace PowerArmor {TESForm* GetFirstRequiredItem(BGSConstructibleObject&);}
class RequiredItemFinder {public:const TESForm*search;TESForm*&found;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(this+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1409da460
// lambda_af355c13c65c76f03114d427f24dce2f capture equivalent RequiredItemFinder.
template<>void TESDataHandler::ForEachFormOfType<RequiredItemFinder>(ENUM_FORM_ID type,const RequiredItemFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f&&!form->TestFlag(5)){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created&&created->FormID()==functor.search->FormID()){
     TESForm*required=PowerArmor::GetFirstRequiredItem(*recipe);if(required)functor.found=required;
    }
   }
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_af355c13

// @f4 0x1409da510  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9 {
struct Element {
    char pad000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct Embedded {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30(int amount, Element* element, float value);
};

struct Actor {
    char pad000[0x58];
    Embedded sub58;
};

struct Holder {
    uint64_t unk00;
    float* values;
};

struct Source {
    Holder* holder;
    uint32_t* index;
    Actor* target;
};

struct Criteria {
    uint32_t code;
};

struct Context {
    Criteria* criteria;
    Source* source;
};

struct Entry {
    Element** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
    Element** begin() const { return !size ? 0 : data; }
    Element** end() const { return !size ? 0 : data + size; }
};

struct TESDataHandler {
    char pad000[0x68];
    Entry entries[1];
    void ForEachFormOfType(int index, Context* context);
};

// src: PC_PDB_2019 0x1409da510
void TESDataHandler::ForEachFormOfType(int aeType, Context* arFunc)
{
    const Entry& rArray = entries[aeType];
    Element** begin = rArray.begin();
    Element** end = rArray.end();


    for (Element** current = begin; current != end; ++current) {
        Element* element = *current;
        if (element == 0)
            continue;

        uint32_t code = arFunc->criteria->code;
        if (code != 10 && element->kind != code)
            continue;
        if ((bool)((element->flags >> 1) & 1))
            continue;

        Source* source = arFunc->source;
        uint32_t position = *source->index;
        float value = source->holder->values[position];
        if (!(value > 0.0f))
            source->target->sub58.unk30(2, element, value - 1.0f);
        ++*source->index;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9

// @f4 0x1409da600  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b84efe2 {
// Scatter table entry: 0x10 bytes // src: reasoned
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

// Scatter table base // src: PDB 1.10.155
struct ScatterTable {
    char pad_00[4];
    uint32_t uiSize;       // +0x04 (number of buckets)
    char pad_08[0x18];
    ScatterEntry* pTable;  // +0x20
};

// Lambda functor (callee) // src: PDB 1.10.155
struct Lambda_Functor;

// Lambda operator() returns int, takes (functor*, key, out_value_ptr) // src: reasoned
int __fastcall PowerArmor_lambda_8b84efe2_operator_call(Lambda_Functor* aFunctor, uint32_t aKey, uint32_t* apValue);

void __fastcall BSTScatterTableBase_ForEachImpl_lambda_8b84efe2(ScatterTable* self, const Lambda_Functor* aFunctor) {
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = self->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    int result;

    if (entries != nullptr) {
        current = entries;
        scanEnd = &entries[self->uiSize];
        while (current < scanEnd ? current->next == end : false) {
            ++current;
        }
    }
    if (self->pTable != nullptr) {
        end = &self->pTable[self->uiSize];
    }

    result = 1;
    while (current != end) {
        if (result != 1) {
            break;
        }
        uint32_t key = current->key;
        uint32_t value = current->value;
        result = PowerArmor_lambda_8b84efe2_operator_call(const_cast<Lambda_Functor*>(aFunctor), key, &value);
        do {
            ++current;
        } while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b84efe2

// @f4 0x1409da980  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9fb7a8de {
// The lambda of PowerArmor::SwitchToPowerArmor passed in by the caller.  src: PDB 1.10.155
struct SwitchToPowerArmorItemFunctor;

// BGSInventoryItem as this unit only passes its pointer around.  src: PDB 1.10.155
struct BGSInventoryItem;

// The plain container of a reference without an inventory list.  src: PDB 1.10.155
struct TESContainer;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>, the item array of an inventory list.  src: PDB 1.10.155
struct InventoryItemArray {
    void* items;
    uint32_t capacity;
    uint32_t size;
    char pad70[0x10];
};

// The members of BGSInventoryList this function touches.  src: PDB 1.10.155
struct BGSInventoryList {
    char pad58[0x58];
    InventoryItemArray DataA;  // +0x58
    BSSpinLock RWLock;         // +0x78
};

// The members of TESObjectREFR this function touches.  src: PDB 1.10.155
struct TESObjectREFR {
    char padF8[0xF8];
    BGSInventoryList* pInventoryList;  // +0xF8
    void ForEachInventoryItem(const SwitchToPowerArmorItemFunctor* arFunctor, bool abSkipIfOriginalContainer);
};

// The lambda installed over a plain container: the scratch item plus the caller's functor.
struct ContainerItemFunctor {
    BGSInventoryItem* ritem;                            // the item the container list is visited with
    const SwitchToPowerArmorItemFunctor* arFunctor;     // forwarded to the array visit
};

BGSInventoryItem* BGSInventoryItem_GetScratchItem();  // BGSInventoryItem::GetScratchItem  // src: PDB 1.10.155
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRefr);  // TESObjectREFR::HasContainer  // src: PDB 1.10.155
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de(InventoryItemArray* apItems, const SwitchToPowerArmorItemFunctor* apFunctor);
// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SwitchToPowerArmor lambda>  // src: PDB 1.10.155
void TESContainer_ForEachContainerObject_lambda_c8ab5a56(TESContainer* apContainer, ContainerItemFunctor* apFunctor);
// TESContainer::ForEachContainerObject<ForEachInventoryItem lambda>  // src: PDB 1.10.155
void BSReadWriteLock_LockForRead(BSSpinLock* apLock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void BSReadWriteLock_UnlockRead(BSSpinLock* apLock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// Visits every inventory item of a reference: the real inventory list under a read lock, or the scratch
// item of the plain container as one entry.  // src: PDB 1.10.155
void TESObjectREFR::ForEachInventoryItem(const SwitchToPowerArmorItemFunctor* arFunctor,
                   bool abSkipIfOriginalContainer)
{
    BGSInventoryList* pInventoryList = this->pInventoryList;
    if (pInventoryList != nullptr) {
        BSSpinLock* pRWLock = &pInventoryList->RWLock;
        BSReadWriteLock_LockForRead(pRWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9fb7a8de(&pInventoryList->DataA, arFunctor);
        if (pRWLock != nullptr) {
            BSReadWriteLock_UnlockRead(pRWLock);
        }
    } else if (!abSkipIfOriginalContainer) {
        TESContainer* pContainer = TESObjectREFR_HasContainer(this);
        if (pContainer != nullptr) {
            ContainerItemFunctor arFunc;
            arFunc.ritem = BGSInventoryItem_GetScratchItem();
            arFunc.arFunctor = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c8ab5a56(pContainer, &arFunc);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9fb7a8de

// @f4 0x1409dacf0  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_0eff4c80 {

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm : public BaseFormComponent
{
public:
    unsigned char pad08[0x12];
    unsigned char formType;  // 0x1a
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& arFunc) const;

    BGSKeyword** pKeywordsA;     // 0x10
    unsigned int uiNumKeywords;  // 0x18
};

class TESObjectARMO : public TESForm
{
public:
    unsigned char pad20[0x1e8];
    BGSKeywordForm keywordForm;  // 0x208
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> outfitItems;  // 0x20
};

// The lambda in PowerArmor.cpp: looks for an outfit armor that has the keyword and returns the frame armor if one does.
struct FindFrameArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        const BSTArray<TESForm*, BSTArrayHeapAllocator>* pItems = &poutfit->outfitItems;
        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), itEnd = pItems->end(); it != itEnd; ++it)
        {
            TESForm* pItem = *it;
            if (pItem->formType == 0x1d && static_cast<TESObjectARMO*>(pItem)->keywordForm.HasKeyword(apKeyword, 0))
            {
                bFound = true;
                break;
            }
        }
        bfoundFrame = bFound;
        if (bfoundFrame)
            preturnArmor = apFrameArmor;
        return bfoundFrame ? BSContainer::kStop : BSContainer::kContinue;
    }

    BGSOutfit*& poutfit;
    bool& bfoundFrame;
    TESObjectARMO*& preturnArmor;
    TESObjectARMO*& apFrameArmor;
};

// src: PC_PDB_2019 0x1409dacf0
template <>
void BGSKeywordForm::ForEachKeyword<FindFrameArmorFunctor>(const FindFrameArmorFunctor& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == BSContainer::kStop)
            i = uiNumKeywords;
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_0eff4c80

// @f4 0x1409dae60  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_310473cb {

struct Context {
    void* outPtr;
    void** srcPtr;
    void** flagPtr;
    uint8_t* flag;
};

void* PowerArmor_GetFrameKeyword();
bool TESObjectREFR_WornHasKeyword(void* a, void* b);

void BGSKeywordForm_ForEachKeyword_lambda_310473cb(BGSKeywordForm* container, Context* arFunc)
{
    for (uint32_t i = 0; i < container->uiNumKeywords; ++i) {
        void* item = container->pKeywordsA[i];
        if (item != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(arFunc->outPtr, item)) {
            *arFunc->srcPtr = *arFunc->flagPtr;
            *arFunc->flag = 1;
        }
        if (*arFunc->flag)
            i = container->uiNumKeywords;
    }

    void* current = container->GetDefaultKeyword();
    if (current != 0 && current != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(arFunc->outPtr, current)) {
        *arFunc->srcPtr = *arFunc->flagPtr;
        *arFunc->flag = 1;
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_310473cb

// @f4 0x1409daf20  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f {
extern "C" uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint16_t b);

struct Cls {
    uint16_t* data;
    uint32_t unk08;
};

struct Cls_b {
    void* unk00;
    uint8_t* flag;
};

struct Cls_c {
    uint8_t unk00[0xc0];
    uint16_t unk_c0;
};

extern "C" void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(Cls* self, Cls_b* aFunc)
{
    uint32_t i = 0;
    if (self->unk08 <= i) {
        return;
    }
    do {
        uint16_t* data = self->data;
        uint16_t v = data[i];
        uint64_t rdi = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, v);
        Cls_c* p = *reinterpret_cast<Cls_c**>(aFunc->unk00);
        uint64_t rax = BGSKeyword_GetTypedKeywordByIndex(2, p->unk_c0);
        if (rdi == rax) {
            *aFunc->flag = 1;
        }
        if (*aFunc->flag != 0) {
            break;
        }
        ++i;
    } while (i < self->unk08);
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f

// @f4 0x1409dafa0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_098d265c {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_098d265c(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_098d265c

// @f4 0x1409dafc0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_1bb09c1e {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_1bb09c1e(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_1bb09c1e

// @f4 0x1409dafe0  shared/extradata/BGSObjectInstanceExtra.h:162
struct MaterialData;
struct MaterialVisitor;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(MaterialData* data, MaterialVisitor* const& visitor);

void BGSObjectInstanceExtra_ForEachMod_lambda_1f7c5a07(MaterialData* data, MaterialVisitor* visitor)
{
    MaterialVisitor* activeVisitor = visitor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(data, activeVisitor);
}

// @f4 0x1409db000  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_efda3b11 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_efda3b11(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_efda3b11

// @f4 0x1409db020  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct TableEntry {
    uint32_t formId;
    uint16_t unk04;
    uint8_t unk06;
    uint8_t unk07;
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t unk1a;
};

struct Inner {
    void** unk00;
    void** unk08;
    void** unk10;
};

struct Context {
    uint8_t* unk00;
    Inner* unk08;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

bool BGSMod_Attachment_Mod_TryAttach3DRecurse(FormRecord* record, void* a, int c, void* b);
void BGSObjectInstanceExtra_AddMod(void* a, FormRecord* record, int b, uint8_t c, uint8_t d);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Context** context = (Context**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;

        Context* ctx = *context;
        if (entry->unk06 != 0)
            continue;
        if (*ctx->unk00 != 0)
        {
            uint32_t flags = record->flags;
            if ((uint8_t)(flags >> 7) & 1)
                continue;
        }

        Inner* inner = ctx->unk08;
        if (BGSMod_Attachment_Mod_TryAttach3DRecurse(record, *inner->unk00, 0, *inner->unk08))
        {
            BGSObjectInstanceExtra_AddMod(*inner->unk10, record, 0, 1, 1);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b

// @f4 0x1409db130  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int PowerArmor_lambda_b13e0143_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!PowerArmor_lambda_b13e0143_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4

// @f4 0x1409db220  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4 {
// The target's name is unknown; no RTTI or string in the executable identifies it.
// BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4 (standards Q9).

namespace {

struct Record {
    uint32_t data;
};

struct Entry {
    uint32_t id;
    uint8_t type;
    uint8_t reserved0;
    uint8_t flags;
    uint8_t reserved1;
};

struct Table {
    uint8_t* data;
    uint32_t first;
};

struct Inner {
    uint8_t enabled;
};

struct Holder {
    Inner* inner;
    void* sink;
};

struct Flags {
    uint8_t padding[0x10];
    uint32_t bits;
};

} // namespace

extern "C" {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
uint32_t PowerArmor_lambda_1574ab7f_operator_call(void* sink, void* object, uint8_t type);
}

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(void* owner, void* arFunctor)
{
    Table* table = *reinterpret_cast<Table**>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    if (!table)
        return;

    uint8_t* base = table->data;
    uint32_t count;
    uint8_t* entries;

    if (base)
    {
        uint8_t* rec = base + table->first;
        if (rec)
        {
            uint32_t total = 0;
            uint32_t seen = 0;
            while (seen < 1)
            {
                const Record* r = reinterpret_cast<const Record*>(rec);
                uint8_t marker = reinterpret_cast<const uint8_t*>(r)[3];
                if (marker == 0)
                {
                    entries = base + total;
                    count = (r->data >> 3) & 0x1fffff;
                    goto found;
                }
                if (marker == 0xff)
                    break;
                total += r->data & 0xffffff;
                ++seen;
                rec += 4;
            }
        }
    }
    entries = 0;
    count = 0;

found:
    for (uint32_t i = 0; i < count; ++i)
    {
        const Entry* e = reinterpret_cast<const Entry*>(entries) + i;
        void* object = BGSObjectInstanceExtra_GetModFromID(e->id);
        if (!object)
            continue;
        Holder* holder = *reinterpret_cast<Holder**>(arFunctor);
        if (e->flags != 0)
            continue;
        if (holder->inner->enabled)
        {
            uint8_t bit = (uint8_t)(reinterpret_cast<const Flags*>(object)->bits >> 7);
            if ((bit & 1) != 0) continue;
        }
        uint8_t type = e->type;
        if (!PowerArmor_lambda_1574ab7f_operator_call(holder->sink, object, type))
            break;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4

// @f4 0x1409db310  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int PowerArmor_lambda_16dcd331_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!PowerArmor_lambda_16dcd331_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf

// @f4 0x1409db430  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f1e13723 {

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t ui;
        int32_t i;
        float f;
    };
}

template <typename T1, typename T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct FormValueAccumulator
{
    TESForm* const& targetForm;
    float& totalValue;
    bool& foundMatch;

    BSContainer::ForEachResult operator()(const TESForm* apForm, BGSTypedFormValuePair::SharedVal aVal) const
    {
        if (targetForm == apForm)
        {
            totalValue += static_cast<float>(aVal.ui);
            foundMatch = true;
        }
        return foundMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <typename T>
struct BSTArray
{
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ptr = 0) : p(ptr) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    T* pData;
    uint32_t uiAllocSize;
    uint32_t uiReserved;
    uint32_t uiSize;

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

namespace BGSTypedFormValuePair
{
    // src: PC_PDB_2019 0x1409db430
    void ForEachPair(
        const FormValueAccumulator& arFunc,
        const BSTArray<BSTTuple<TESForm*, SharedVal> >* apPairs)
    {
        if (apPairs)
        {
            for (const auto& rPair : *apPairs)
            {
                if (arFunc(rPair.first, rPair.second) == BSContainer::kStop)
                {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f1e13723

// @f4 0x1409db540  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_7d25e776 {
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    Stack* next; // +0x10
    uint64_t unk18;
    uint32_t unk20;
    uint8_t flags; // +0x24
};

struct BGSInventoryItem {
    uint64_t pObject;
    Stack* spStackData; // +0x08
    int ForEachStack(int** counter);
};

// Walks a chain of nodes, counting those whose low flag bits are clear
// until a node with one of those bits set is reached or the chain ends.
int BGSInventoryItem::ForEachStack(int** arFunctor) {
    int result = 1;
    Stack* node = spStackData;
    do {
        if (!node) break;
        bool b = (node->flags & 7) != 0;
        if (!b) {
            ++**arFunctor;
        }
        node = node->next;
        result = !b;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_7d25e776

// @f4 0x1409db580  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_5cdb3bfc {
// addr: 0x1409db580
// src: reasoned from the lambda body and the inventory stack list layout

struct Stack
{
    char pad0[0x10];
    Stack* next;      // +0x10
    void* extra;               // +0x18
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;    // +8
};

struct Lambda
{
    void** pList;              // +0
    int* pFlag;                // +8
    BGSInventoryItem* item;       // +0x10
    int* pCount;               // +0x18
};

extern "C" bool ExtraDataList_CompareListForContainer(void*, void*);
extern "C" char* BGSInventoryItem_GetStackAt(BGSInventoryItem*, unsigned int);

int BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(BGSInventoryItem* self, Lambda* arFunctor)
{
    int r = 1;
    Stack* s = self->spStackData;
    do
    {
        if (!s)
            break;
        if (*arFunctor->pList && ExtraDataList_CompareListForContainer(*arFunctor->pList, s->extra))
        {
            *arFunctor->pFlag = 0;
        }
        else
        {
            char* st = BGSInventoryItem_GetStackAt(arFunctor->item, 0);
            if (*(unsigned int*)(st + 0x20) > 1)
            {
                *arFunctor->pCount = 0;
                *arFunctor->pFlag = 0;
            }
        }
        if (*arFunctor->pFlag == 1)
            ++*arFunctor->pCount;
        r = *arFunctor->pFlag;
        s = s->next;
    } while (r == 1);
    return r;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_5cdb3bfc

// @f4 0x1409db610  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_37ec90b4 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over QueueAddonsFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct QueueAddonsFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over QueueAddonsFunctor has
// no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<QueueAddonsFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult ForEach(QueueAddonsFunctor& functor) const;
};

class TBO_InstanceData;


// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};


class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};


class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};




// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};


// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* PowerArmor_GetArmorKeyword();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonQueuer
{
    ReequipAddonQueuer(TESObjectARMO*& parmor, QueueAddonsFunctor& functor) : parmor(parmor), functor(functor) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->ForEach(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    QueueAddonsFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonQueuer>(const ReequipAddonQueuer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_37ec90b4

// @f4 0x1409dba70  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_8668ebd2 {
// src: PDB 1.10.155 (BGSInventoryItem, BGSInventoryItem::Stack)
struct Stack;

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

class TESBoundObject;
struct BGSInventoryItem {
	TESBoundObject* pObject;                       // +0x00
	Stack* spStackData; // +0x08 (BSTSmartPointer pPtr)
};

// src: PDB 1.10.155 (lambda functor layout from pseudocode)
struct BGSInventoryItem_ForEachStack_lambda_8668ebd2_Functor {
	BGSInventoryItem* arMovedItem; // +0x00
	uint32_t* containerResult;     // +0x08
	uint32_t* uistackcount;        // +0x10
};

// src: PDB 1.10.155 (BGSInventoryItem::Stack::operator==)
extern "C" bool BGSInventoryItem_Stack_operator_eq(Stack* left, Stack* right);

// src: PDB 1.10.155 (BGSInventoryItem::ForEachStack<<lambda_8668ebd2aa7400067419c532a6b8e0de>>)
__int64 BGSInventoryItem_ForEachStack_lambda_8668ebd2(BGSInventoryItem* self, BGSInventoryItem_ForEachStack_lambda_8668ebd2_Functor* arFunctor)
{
	Stack* pStack = self->spStackData;
	__int64 result = 1;

	do {
		if (pStack == nullptr) {
			break;
		}
		Stack* movedStack = arFunctor->arMovedItem->spStackData;
		if (BGSInventoryItem_Stack_operator_eq(movedStack, pStack)) {
			*arFunctor->containerResult = BSContainer::Stop;
		} else {
			++*arFunctor->uistackcount;
		}
		pStack = pStack->spNextStack;
		result = *arFunctor->containerResult;
	} while ((unsigned int)result == 1);

	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_8668ebd2

// @f4 0x1409dbb30  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_08bf08a3 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over SetAddonTextureDegradeFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct SetAddonTextureDegradeFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over
// SetAddonTextureDegradeFunctor has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<SetAddonTextureDegradeFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult ForEach(SetAddonTextureDegradeFunctor& functor) const;
};

class TBO_InstanceData;


// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};


class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};


class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};




// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};


// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* PowerArmor_GetArmorKeyword();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonDegradeSetter
{
    ReequipAddonDegradeSetter(TESObjectARMO*& parmor, SetAddonTextureDegradeFunctor& functor)
        : parmor(parmor), functor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->ForEach(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    SetAddonTextureDegradeFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonDegradeSetter>(
    const ReequipAddonDegradeSetter& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_08bf08a3

// @f4 0x1409dbbd0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_9e61a92d {
class BGSMod;


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    BSExtraData* pHead;
    void* pTail;
    void* pFlags;
};

enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};


class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct LocalLambda {
    BSContainer::ForEachResult operator()(Stack& arStack) const;
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};


__forceinline BSContainer::ForEachResult LocalLambda::operator()(Stack& arStack) const
{
    BGSObjectInstance* pInstance = rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &rIgnoredInstance || rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { rModList, pInstanceData, rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_9e61a92d(BGSInventoryItem* apItem, const LocalLambda& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    Stack* pStack = apItem->spStackData;
    while (eResult == BSContainer::FER_CONTINUE && pStack) {
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_9e61a92d

// @f4 0x1409dbd10  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_float_ctor_PowerArmor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_float_ctor_PowerArmor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_float_ctor_PowerArmor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_float_ctor_PowerArmor

// @f4 0x1409dbd40  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_TESForm_ctor_uint {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_TESForm_ctor_uint(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_TESForm_ctor_uint

// @f4 0x1409dbdb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_TESObjectARMO_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_TESObjectARMO_ctor(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_TESObjectARMO_ctor

// @f4 0x1409dbe20  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_ctor {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_ctor(ScrapArray10* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x10);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_ctor

// @f4 0x1409dbe90  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_PowerArmor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_float_BSScrapArrayAllocator_ctor_PowerArmor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_float_BSScrapArrayAllocator_ctor_PowerArmor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_PowerArmor

// @f4 0x1409dbec0  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_ctor_uint {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_TESForm_BSScrapArrayAllocator_ctor_uint(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_ctor_uint

// @f4 0x1409dbf30  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_TESObjectARMO_BSScrapArrayAllocator_ctor(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_ctor

// @f4 0x1409dbfa0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_ctor {
// BSTArrayBase constructor (zeroes the size).
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
// Allocates room for the first count items through the functor (does nothing for zero).
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// One 16-byte element.
struct ScrapArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapEntryArray* BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_ctor(uint32_t count);
};

// Constructs an empty scrap-heap array with room reserved for count entries.
ScrapEntryArray* ScrapEntryArray::BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(ScrapArrayEntry));
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x1409dc010  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ctor_uint {
// A BSTArray of 16-byte entries: the heap block, its capacity and the element count.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Constructs the array, then reserves room for capacity entries of 16 bytes.
EntryArray* BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ctor_uint(EntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InitialReserve(&array->size, &allocator, aiReserveSize, 16);
    return array;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1409dc150  game/ai/PowerArmor.cpp:2091
namespace ns_FindPowerArmorUnwearablesConditionFunctor_ctor {
class Actor;
class ActorValueInfo;
void BSTArrayBase_ctor(void* member); // constructor

struct FindPowerArmorUnwearablesConditionFunctor
{
    FindPowerArmorUnwearablesConditionFunctor* FindPowerArmorUnwearablesConditionFunctor_ctor(void* a, void* b, bool flag); // constructor

    void*    a;      // 0x00
    void*    b;      // 0x08
    struct Range
    {
        void Clear()
        {
            first = NULL;
            last = NULL;
            count = 0;
        }
        void*    first; // 0x10
        void*    last;  // 0x18
        uint32_t count; // 0x20
    } range;
    uint8_t  member[8]; // 0x28
    bool     flag;   // 0x30
};

FindPowerArmorUnwearablesConditionFunctor* FindPowerArmorUnwearablesConditionFunctor::FindPowerArmorUnwearablesConditionFunctor_ctor(void* apCondition, void* apActor, bool abNot)
{
    a = apCondition;
    b = apActor;
    range.Clear();
    BSTArrayBase_ctor(member);
    flag = abNot;
    return this;
}
}   // namespace ns_FindPowerArmorUnwearablesConditionFunctor_ctor

// @f4 0x1409dc190  game/ai/PowerArmor.cpp:138
namespace ns_LoadWatcher_ctor {
extern void* LoadWatcher_vftable[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** LoadWatcher_ctor(void** apThis)
{
	*apThis = LoadWatcher_vftable;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_LoadWatcher_ctor

// @f4 0x1409dc260
namespace ns_BSScrapArray_TESObjectARMO_dtor {
struct TESObjectARMO;  // TESObjectARMO
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectARMO*, BSScrapArrayAllocator>
struct TESObjectARMOPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectARMO_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectARMOPtrArrayScrap::BSScrapArray_TESObjectARMO_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectARMO_dtor

// @f4 0x1409dc290
namespace ns_BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_dtor {

// A BSTArray on the scrap heap allocator.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray* array);  // frees the allocator's block
void BSTArrayBase_dtor(BSTArrayBase* base);    // BSTArrayBase destructor

// src: reasoned name (BSTArray destructor: frees the block, clears the size, destroys the base)
void BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_dtor(BSScrapArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESObjectARMO_unsigned_int_dtor

// @f4 0x1409dc2c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESObjectARMO_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectARMO_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_dtor

// @f4 0x1409dc2f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x1409dc3d0
namespace ns_FindPowerArmorUnwearablesConditionFunctor_dtor {

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct FindPowerArmorUnwearablesConditionFunctor {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void FindPowerArmorUnwearablesConditionFunctor_dtor(FindPowerArmorUnwearablesConditionFunctor* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_FindPowerArmorUnwearablesConditionFunctor_dtor

// @f4 0x1409dc400  game/ai/PowerArmor.cpp:143
namespace ns_LoadWatcher_dtor {
extern void* LoadWatcher_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void LoadWatcher_dtor(void** apThis)
{
	*apThis = LoadWatcher_vftable;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_LoadWatcher_dtor

// @f4 0x1409dc560  game/ai/PowerArmor.cpp:509
class FormMatchContext;

// src: reasoned name. The form's matcher at +0x210 (virtual slot 1).
class FormMatcher {
public:
    virtual void Unk00();
    virtual bool Matches(FormMatchContext* context, void* extra);  // 01 (reasoned name)
};

// src: reasoned name. A form as seen here: its type byte at +0x1a and its matcher at +0x210.
struct MatchedForm {
    char unk000[0x1a];
    uint8_t formType;   // 01A
    char unk01B[0x1f5];
    FormMatcher matcher;  // 210
};

// src: reasoned name. A visitor: the context and whether a match was found.
struct FormMatchVisitor {
    FormMatchContext* context;  // 00
    bool found;                 // 08
};

// src: reasoned name (one instance of a visitor template). Marks a match for a type-0x1d form whose matcher accepts
// the context; asks for the next form until one is found.
bool PowerArmor_CheckOutfitKeywordFunctor_operator_call(FormMatchVisitor* visitor, MatchedForm* form)
{
    if (form->formType == 0x1d && form->matcher.Matches(visitor->context, 0)) {
        visitor->found = true;
    }
    return visitor->found == false;
}

// @f4 0x1409dc5a0  game/ai/PowerArmor.cpp:2098
namespace ns_FindPowerArmorUnwearablesConditionFunctor_operator_call {
class ActorValueInfo;

// src: reasoned names (the form type values of armor and weapon forms)
enum
{
    ARMO_ID = 0x1d,
    WEAP_ID = 0x2b
};

// src: reasoned names (the weapon types this function accepts)
enum
{
    WEAPON_TYPE_NONE = -1,
    WEAPON_TYPE_HAND_TO_HAND_MELEE = 0
};

class TBO_InstanceData
{
};

// Only the virtual this function calls is named: slots 74-86 are placeholders.
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)
};

class TESObjectARMO : public TESBoundObject
{
public:
    bool Protects(const ActorValueInfo& arActorValue, bool abCheckAddons) const;
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        char unk000[0x137];
        signed char eType;   // 0x137
    };
};

// src: reasoned name (downcast checked by form type)
inline TESObjectWEAP* AsWeapon(TESForm* apForm)
{
    return apForm->cFormType == WEAP_ID ? static_cast<TESObjectWEAP*>(apForm) : 0;
}

class BGSInventoryItem
{
public:
    class Stack;

    // src: reasoned name (the function reads the object through an accessor: the value is taken before the array grows)
    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

namespace BSContainer
{
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// Only the member this function uses: the game's Add for a temporary (its kept copies do not test the new index).
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        ::new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

namespace
{
// Collects the worn items that fit a power armor condition value: built from (value, actor, flag) and run over the
// actor's equipped items.
class FindPowerArmorUnwearablesConditionFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const ActorValueInfo* pActorValue;      // 0x00
    Actor* pActor;                          // 0x08
    BSScrapArray<TESBoundObject*> Found;    // 0x10
    bool bFindUnprotecting;                 // 0x30
};

// With the flag clear it keeps the armor that protects the value. With the flag set it keeps the armor that does not,
// and the weapons whose type is none or hand to hand.
// src: PC_PDB_2019 0x1409dc5a0
BSContainer::ForEachResult FindPowerArmorUnwearablesConditionFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.QObject())
    {
        if (arItem.QObject()->cFormType == ARMO_ID)
        {
            const bool bProtects = static_cast<TESObjectARMO*>(arItem.QObject())->Protects(*pActorValue, false);
            if ((bProtects && !bFindUnprotecting) || (!bProtects && bFindUnprotecting))
            {
                Found.Add(arItem.QObject());
            }
        }
        else if (bFindUnprotecting && arItem.QObject()->cFormType == WEAP_ID)
        {
            const TESObjectWEAP::InstanceData* pData =
                static_cast<const TESObjectWEAP::InstanceData*>(AsWeapon(arItem.QObject())->GetBaseInstanceData());
            if (pData && (pData->eType == WEAPON_TYPE_NONE || pData->eType == WEAPON_TYPE_HAND_TO_HAND_MELEE))
            {
                Found.Add(arItem.QObject());
            }
        }
    }
    return BSContainer::CONTINUE;
}
}
}   // namespace ns_FindPowerArmorUnwearablesConditionFunctor_operator_call

// @f4 0x1409dc680  game/ai/PowerArmor.cpp:2053
namespace ns_QueueAddonsFunctor_operator_call {
class TESModel;
class TESObjectARMA;
class TESQueuedHandles;
class QueuedResourceCollection;

struct ArmorAddon
{
    void* armor;
    TESObjectARMA* addon;
};

struct QueuedHandlesPointer
{
    TESQueuedHandles* handles;
};

struct ArgsType
{
    uint32_t contextLow;
    uint32_t contextHigh;
    uint8_t flags;
};

QueuedHandlesPointer* BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(QueuedResourceCollection*);
void TESModelDB_TESQueuedHandles_AddRequest(TESQueuedHandles*, TESModel*, const ArgsType&);
TESModel* TESObjectARMA_GetBipedTESModel(TESObjectARMA*, int);
TESModel* TESObjectARMA_GetBipedTESModel1stPerson(TESObjectARMA*, int);
TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA*, int);

struct QueueAddonsFunctor
{
    QueuedResourceCollection* resources;
    int sex;
    uint8_t queueFirstPerson;

    int QueueAddonsFunctor_operator_call(const ArmorAddon& arArmorAddon);
};

int QueueAddonsFunctor::QueueAddonsFunctor_operator_call(const ArmorAddon& arArmorAddon)
{
    ArgsType args;
    TESObjectARMA* addon = arArmorAddon.addon;
    if (addon)
    {
        TESModel* model = TESObjectARMA_GetBipedTESModel(addon, sex);
        uint32_t empty = 0;
        if (model)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(resources);
            TESModelDB_TESQueuedHandles_AddRequest(queued->handles, model, args);
        }
        if (queueFirstPerson != static_cast<uint8_t>(empty))
        {
            TESModel* firstPerson = TESObjectARMA_GetBipedTESModel1stPerson(addon, sex);
            if (firstPerson)
            {
                QueuedResourceCollection* collection = resources;
                args.contextLow = empty;
                args.contextHigh = empty;
                args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
                QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(collection);
                TESModelDB_TESQueuedHandles_AddRequest(queued->handles, firstPerson, args);
            }
        }
        TESModel* facebones = TESObjectARMA_GetFacebonesTESModel(addon, sex);
        if (facebones)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_operator_arrow_TESModelDB(resources);
            TESModelDB_TESQueuedHandles_AddRequest(queued->handles, facebones, args);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_QueueAddonsFunctor_operator_call

// @f4 0x1409dc7a0  game/ai/PowerArmor.cpp:2306
namespace ns_SetAddonTextureDegradeFunctor_operator_call {
uint64_t TESObjectARMA_GetBipedTESModel(uint64_t, uint32_t);
uint64_t TESObjectARMA_GetBipedTESModel1stPerson(uint64_t, uint32_t);
uint64_t DemandAndSetTextureDegrade(uint64_t, uint32_t);

bool SetAddonTextureDegradeFunctor_operator_call(uint64_t arg1, uint64_t arArmorAddon)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arArmorAddon + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult271 = TESObjectARMA_GetBipedTESModel(value101, value221);
        if (!(callResult271 == 0)) {
            const uint64_t callResult421 = DemandAndSetTextureDegrade(callResult271, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult421);
        }
        const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult551 = TESObjectARMA_GetBipedTESModel1stPerson(value101, value501);
        if (!(callResult551 == 0)) {
            const uint64_t callResult701 = DemandAndSetTextureDegrade(callResult551, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult701);
        }
    }
    const uint8_t value801 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    return value801 != static_cast<uint8_t>(0);
}
}   // namespace ns_SetAddonTextureDegradeFunctor_operator_call

// @f4 0x1409dc820
namespace ns_BSTEventSink_TESTriggerEnterEvent_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const BSTEventSink_TESTriggerEnterEvent_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTEventSink_TESTriggerEnterEvent_scalar_deleting_dtor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = BSTEventSink_TESTriggerEnterEvent_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESTriggerEnterEvent_scalar_deleting_dtor

// @f4 0x1409dc870
namespace ns_BSTEventSink_TESTriggerLeaveEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTriggerLeaveEvent;

// src: RTTI (BSTEventSink<TESTriggerLeaveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESTriggerLeaveEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESTriggerLeaveEvent>::BSTEventSink_TESTriggerLeaveEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESTriggerLeaveEvent_scalar_deleting_dtor

// @f4 0x1409dc8c0
namespace ns_BSTEventSink_TESHitEvent_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESHitEvent>* BSTEventSink_TESHitEvent_scalar_deleting_dtor(BSTEventSink<TESHitEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESHitEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESHitEvent_scalar_deleting_dtor

// @f4 0x1409dc910
namespace ns_PowerArmor_EventHandler_scalar_deleting_dtor {
struct EventHandler;

struct EventHandler
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_TESHitEvent_vftable[];
extern unsigned char BSTEventSink_TESTriggerEnterEvent_vftable[];
extern unsigned char BSTEventSink_TESTriggerLeaveEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PowerArmor_EventHandler_scalar_deleting_dtor(EventHandler* apArg1, unsigned char apArg2)
{
    apArg1->m10 = BSTEventSink_TESTriggerLeaveEvent_vftable;
    apArg1->m8 = BSTEventSink_TESTriggerEnterEvent_vftable;
    apArg1->m0 = BSTEventSink_TESHitEvent_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PowerArmor_EventHandler_scalar_deleting_dtor

// @f4 0x1409dc980
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char LoadWatcher_vftable[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct LoadWatcher_scalar_deleting_dtor {
    void* vptr;

    LoadWatcher_scalar_deleting_dtor(int flag);
};

LoadWatcher_scalar_deleting_dtor::LoadWatcher_scalar_deleting_dtor(int flag)
{
    vptr = LoadWatcher_vftable;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x1409dc9f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESObjectARMO_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_Add

// @f4 0x1409dca50  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_PowerArmor {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};

unsigned int BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_PowerArmor(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	}
	return r0;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_PowerArmor

// @f4 0x1409dcab0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" void BGSInventoryItem_ctor(void* self, void* src);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add(LocalBSTArray* self, void* aValue)
{
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->size, &functor, self->capacity, 0x10);
    functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFU) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 4);
        if (p != nullptr) {
            BGSInventoryItem_ctor(p, aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Add

// @f4 0x1409dcb30  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_TESObjectARMO_BSScrapArrayAllocator_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1409dcb70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectARMO {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_TESObjectARMO(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectARMO

// @f4 0x1409dcbb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESObjectARMO_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESObjectARMO_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_Clear

// @f4 0x1409dcbe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x1409dcc40  shared/tesforms/world/BGSLoadedReferenceCollection.h:55
namespace ns_LoadedReferenceMap_GetCount {

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR>, BSTDefaultScatterTable>
struct LocalReferenceMap
{
    uint32_t size() const { return uiCapacity - uiFree; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;            // 0x0c
    uint32_t uiFree;                // 0x10
    uint32_t pad14;
    char pad18[0x18];
};

class LoadedReferenceMap
{
public:
    unsigned int GetCount();

    BSReadWriteLock Lock;           // 0x00
    LocalReferenceMap ReferenceMap;   // 0x08
};

// src: PC_PDB_2019 0x1409dcc40
unsigned int LoadedReferenceMap::GetCount()
{
    BSAutoReadLock guard(&Lock);
    return ReferenceMap.size();
}
}   // namespace ns_LoadedReferenceMap_GetCount

// @f4 0x1409dcc80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESForm_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESForm_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_InitialReserve

// @f4 0x1409dccc0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESObjectARMO_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESObjectARMO_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESObjectARMO_BSScrapArrayAllocator_InitialReserve

// @f4 0x1409dcd00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_TESObjectARMO {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_TESObjectARMO(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_TESObjectARMO(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_TESObjectARMO

// @f4 0x1409dcd40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_InitialReserve: reserves storage for a 16-byte-element BSTArray by allocating
// through a temporary allocator functor.  src: reasoned from the vtable store.

extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t count, uint32_t itemSize);

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_InitialReserve(BSTArrayHeapAllocator* p, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(p);
    BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(p + 1), functor, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1409dcd80  game/ai/PowerArmor.cpp:149
namespace ns_LoadWatcher_ProcessEvent {
struct StateChangeEvent {
    uint32_t state;
};

void PowerArmor_ResetModLimbConditionActorValues(void* sink);

// src: reasoned name (event sink: refreshes when the event's state is 2, then continues dispatch)
uint32_t ProcessStateChangeEvent(void* sink, const StateChangeEvent* akEvent)
{
    if (akEvent->state == 2)
        PowerArmor_ResetModLimbConditionActorValues(sink);
    return Continue;
}
}   // namespace ns_LoadWatcher_ProcessEvent

// @f4 0x1409dce40  shared/ai/ActorValue.h:241
namespace ns_ActorValue_QPOWER_ARMOR_BATTERY {
// src: reasoned name. The object whose pointer at +0x190 is returned.
struct ProvidedState {
    char unk000[0x190];
    void* value;  // 190
};

ProvidedState* BSTSingletonImplicit_ActorValue_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x190.
void* ActorValue_QPOWER_ARMOR_BATTERY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_BATTERY

// @f4 0x1409dce60  shared/ai/ActorValue.h:242
namespace ns_ActorValue_QPOWER_ARMOR_HEAD_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x198 is wanted.
struct GotRecord198 {
    char unk00[0x198];
    void* field;  // 198
};

GotRecord198* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x198 of the source's record.
void* ActorValue_QPOWER_ARMOR_HEAD_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_HEAD_CONDITION

// @f4 0x1409dce80  shared/ai/ActorValue.h:244
namespace ns_ActorValue_QPOWER_ARMOR_LEFT_ARM_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x1a8 is wanted.
struct GotRecord1a8 {
    char unk00[0x1a8];
    void* field;  // 1a8
};

GotRecord1a8* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a8 of the source's record.
void* ActorValue_QPOWER_ARMOR_LEFT_ARM_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_LEFT_ARM_CONDITION

// @f4 0x1409dcea0  shared/ai/ActorValue.h:246
namespace ns_ActorValue_QPOWER_ARMOR_LEFT_LEG_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x1b8 is wanted.
struct GotRecord1b8 {
    char unk00[0x1b8];
    void* field;  // 1b8
};

GotRecord1b8* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b8 of the source's record.
void* ActorValue_QPOWER_ARMOR_LEFT_LEG_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_LEFT_LEG_CONDITION

// @f4 0x1409dcec0  shared/ai/ActorValue.h:245
namespace ns_ActorValue_QPOWER_ARMOR_RIGHT_ARM_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x1b0 is wanted.
struct GotRecord1b0 {
    char unk00[0x1b0];
    void* field;  // 1b0
};

GotRecord1b0* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b0 of the source's record.
void* ActorValue_QPOWER_ARMOR_RIGHT_ARM_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_RIGHT_ARM_CONDITION

// @f4 0x1409dcee0  shared/ai/ActorValue.h:247
namespace ns_ActorValue_QPOWER_ARMOR_RIGHT_LEG_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x1c0 is wanted.
struct GotRecord1c0 {
    char unk00[0x1c0];
    void* field;  // 1c0
};

GotRecord1c0* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1c0 of the source's record.
void* ActorValue_QPOWER_ARMOR_RIGHT_LEG_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_RIGHT_LEG_CONDITION

// @f4 0x1409dcf00  shared/ai/ActorValue.h:243
namespace ns_ActorValue_QPOWER_ARMOR_TORSO_CONDITION {
// src: reasoned name. What the getter returns: a record whose word at +0x1a0 is wanted.
struct GotRecord1a0 {
    char unk00[0x1a0];
    void* field;  // 1a0
};

GotRecord1a0* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a0 of the source's record.
void* ActorValue_QPOWER_ARMOR_TORSO_CONDITION(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QPOWER_ARMOR_TORSO_CONDITION

// @f4 0x1409dcf70  game/ai/PowerArmor.cpp:2135
namespace ns_FindPowerArmorUnwearablesConditionFunctor_QueueAllFound {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct FindPowerArmorUnwearablesConditionFunctor {
    char unknown000[0x10];
    Member FoundDataA;

    void FindPowerArmorUnwearablesConditionFunctor_QueueAllFound(Arg* arg);
};

void BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void FindPowerArmorUnwearablesConditionFunctor::FindPowerArmorUnwearablesConditionFunctor_QueueAllFound(Arg* arQueueFunctor)
{
    Arg* copy = arQueueFunctor;
    BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f8b318cc(&FoundDataA, &copy);
}
}   // namespace ns_FindPowerArmorUnwearablesConditionFunctor_QueueAllFound

// @f4 0x1409dcfa0  bscore/BSTArray.inl:380
namespace ns_BSTArray_float_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArrayScrap::SetSize(uint32_t aiNewSize)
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
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 4  /* sizeof(float) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_SetSize

// @f4 0x1409dd040  game/ai/PowerArmor.cpp:2124
namespace ns_FindPowerArmorUnwearablesConditionFunctor_UnequipAllFound {
void* BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a(void* part, void** object);

// src: reasoned; BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a on the +0x10 part with the address of a copy of the object pointer. Name unknown.
void* FindPowerArmorUnwearablesConditionFunctor_UnequipAllFound(char* object)
{
    void* self = object;
    return BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_f1c3714a(object + 0x10, &self);
}
}   // namespace ns_FindPowerArmorUnwearablesConditionFunctor_UnequipAllFound

// @f4 0x1409dd060  game/ai/PowerArmor.cpp:2498
namespace ns_RemoveLeveledExtraFunctor_WriteDataImpl {
// RemoveLeveledExtraFunctor_WriteDataImpl: 9 bytes, `anonymous namespace'::RemoveLeveledExtraFunctor, virtual function slot 0.
// Tails the extra-data removal over the ExtraDataList held at offset 0x18 of the third argument.
class ExtraDataList;

// The argument block that carries an ExtraDataList pointer at offset 0x18.
struct Stack {
    void* unk00;
    void* unk08;
    void* spNextStack;
    ExtraDataList* spExtra;
};

// The extra-data removal this functor tails into.
bool ExtraDataList_RemoveLevelItemExtra(ExtraDataList*);

bool RemoveLeveledExtraFunctor_WriteDataImpl(void* a, void* b, Stack* arStack) {
    return ExtraDataList_RemoveLevelItemExtra(arStack->spExtra);
}
}   // namespace ns_RemoveLeveledExtraFunctor_WriteDataImpl

// @f4 0x1409dd070  bscore/BSTArray.inl:286

extern "C" uint64_t* BSTArray_TESObjectARMO_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x1409dd090  bscore/BSTArray.inl:286

extern "C" uint64_t* BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x1409dd0b0  bscore/BSTArray.inl:276
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_begin

// @f4 0x1409dd0d0  bscore/BSTArray.inl:308
// Private stand-in type for BSTArray_TESObjectARMO_BSScrapArrayAllocator_end (Q5 debt until shared headers land).
struct Container {
    char pad0000[8];
    void** items;              // 0x08
    char pad0010[8];
    unsigned int count;        // 0x18
};

// Copies a pointer to the selected element slot (or null when the container
// is empty) into the caller's slot, and returns that slot.
void** BSTArray_TESObjectARMO_BSScrapArrayAllocator_end(Container* self, void** out)
{
    if (self->count == 0) {
        *out = NULL;
        return out;
    }

    *out = self->items + self->count;
    return out;
}

// @f4 0x1409dd100  bscore/BSTArray.inl:308
// 16-byte array element.
struct PairEntry
{
    uint64_t first;
    uint64_t second;
};

// Iterator over the entries.
struct PairIterator
{
    PairIterator(PairEntry* entry) : entry(entry) {}

    PairEntry* entry;
};

// Array of entries held after a header.
struct PairArray
{
    uint64_t header;
    PairEntry* data;  // 0x08
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;    // 0x18

    PairIterator BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_end() const;
};

// Returns the end iterator; an empty array yields a null one.
PairIterator PairArray::BSTArray_BSTTuple_TESObjectARMO_unsigned_int_BSScrapArrayAllocator_end() const
{
    return PairIterator(size == 0 ? 0 : data + size);
}

// @f4 0x1409dd130  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}

// @f4 0x1409dd160  VC/limits:437
char std_numeric_limits_unsigned_char_max()
{
    return -1;
}

// @f4 0x142a74240  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor

// @f4 0x142a74270  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PowerArmor()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a74280  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a742d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor

// @f4 0x142a742e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor

// @f4 0x142a742f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor);
}

// @f4 0x142a74300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor

// @f4 0x142a74310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor

// @f4 0x142a74320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor

// @f4 0x142a74330  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PowerArmor {
extern float DEG_1_PowerArmor;
extern float real_41700000;
extern float DEG_15_PowerArmor;

void init_DEG_15_PowerArmor()
{
	DEG_15_PowerArmor = real_41700000 * DEG_1_PowerArmor;
}
}   // namespace ns_init_DEG_15_PowerArmor

// @f4 0x142a74350  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PowerArmor {
extern float DEG_TO_RAD_PowerArmor;
extern float DEG_1_PowerArmor;

void init_DEG_1_PowerArmor()
{
    DEG_1_PowerArmor = DEG_TO_RAD_PowerArmor;
}
}   // namespace ns_init_DEG_1_PowerArmor

// @f4 0x142a74370  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PowerArmor[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PowerArmor()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PowerArmor, 0);
}

// @f4 0x142a74380  game/ai/PowerArmor.cpp:1046
namespace ns_init_PowerArmor_EventHandlerInstance {
extern volatile uint32_t PowerArmor_EventHandlerInstance_SpinLock_uiLockCount;
extern volatile uint64_t PowerArmor_EventHandlerInstance_SpinLock_OwningThread;
extern uint32_t PowerArmor_EventHandlerInstance_uiUseCount;
extern "C" void __cdecl atexit_PowerArmor_EventHandlerInstance();
extern "C" int __cdecl atexit(void (__cdecl* callback)());

// src: PC_PDB_2019 0x142a74380
// Initializes the PowerArmor event handler instance.
void init_PowerArmor_EventHandlerInstance()
{
    PowerArmor_EventHandlerInstance_SpinLock_uiLockCount = 0;
    (void)PowerArmor_EventHandlerInstance_SpinLock_OwningThread;
    PowerArmor_EventHandlerInstance_uiUseCount = 0;
    atexit(atexit_PowerArmor_EventHandlerInstance);
}
}   // namespace ns_init_PowerArmor_EventHandlerInstance

// @f4 0x142a743b0  game/ai/PowerArmor.cpp:156
namespace ns_init_LoadWatcher {
extern unsigned char LoadWatcher[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_atonexit(void (*)());
void atexit_LoadWatcher();

void init_LoadWatcher()
{
    MainStatus_RegisterForStageEvents(LoadWatcher);
    atexit_atonexit(atexit_LoadWatcher);
}
}   // namespace ns_init_LoadWatcher

// @f4 0x142a743d0  game/ai/PowerArmor.cpp:128
namespace ns_init_PowerArmor_bPreloadPAEnter {
extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // game-settings collection pointer
extern unsigned char PowerArmor_bPreloadPAEnter[];                 // bPreloadPAEnter setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the game-settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_PowerArmor_bPreloadPAEnter();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the power-armor preload-enter setting with the INI collection. // src: PDB 1.10.155
__int64 init_PowerArmor_bPreloadPAEnter()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, PowerArmor_bPreloadPAEnter);

    etMemContextS = savedGuard;

    return atexit_atonexit((__int64)atexit_PowerArmor_bPreloadPAEnter);
}
}   // namespace ns_init_PowerArmor_bPreloadPAEnter

// @f4 0x142a74430  game/ai/PowerArmor.cpp:129
namespace ns_init_PowerArmor_bPreloadPAExit {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting PowerArmor_bPreloadPAExit;   // INISetting "bPreloadPAExit:GamePlay"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_PowerArmor_bPreloadPAExit();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreloadPAExit:GamePlay": registers it with the INISettingCollection.
// src: STRING "bPreloadPAExit:GamePlay" (the key of the setting at PowerArmor_bPreloadPAExit)
void InitINISetting_bPreloadPAExit_GamePlay()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&PowerArmor_bPreloadPAExit);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_PowerArmor_bPreloadPAExit);
}
}   // namespace ns_init_PowerArmor_bPreloadPAExit

// @f4 0x142a74490  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PowerArmor {
extern float fHk2BSScaleSC_PowerArmor;
extern float fBS2HkScaleSC_PowerArmor;

float init_bhkConvert_fBS2HkScaleSC_PowerArmor()
{
    fBS2HkScaleSC_PowerArmor = 1.0f / fHk2BSScaleSC_PowerArmor;
    return 1.0f / fHk2BSScaleSC_PowerArmor;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PowerArmor

// @f4 0x142a744b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor {
extern float DEG_15_PowerArmor;
extern float fMaxAngleToConsiderForwardC_PowerArmor;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor()
{
    fMaxAngleToConsiderForwardC_PowerArmor = DEG_15_PowerArmor;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor

// @f4 0x142a744d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PowerArmor {
extern float DEG_15_PowerArmor;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PowerArmor;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PowerArmor()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PowerArmor = DEG_15_PowerArmor;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PowerArmor

// @f4 0x142a74800  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmor {
extern float DEG_1_PowerArmor;
extern float fSmallAngleS_PowerArmor;

void init_Movement_Constants_fSmallAngleS_PowerArmor()
{
    fSmallAngleS_PowerArmor = DEG_1_PowerArmor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmor

// @f4 0x142a74820  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PowerArmor {
extern float DEG_1_PowerArmor;
extern float fSmallAngleSpeedS_PowerArmor;

void init_Movement_Constants_fSmallAngleSpeedS_PowerArmor()
{
    fSmallAngleSpeedS_PowerArmor = DEG_1_PowerArmor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PowerArmor

// @f4 0x142a74840  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PowerArmor {
extern float fBS2HkScaleSC_PowerArmor;
extern float vBS2HkScaleSC_PowerArmor;
extern float vBS2HkScaleSC_m128_f32_1_PowerArmor;
extern float vBS2HkScaleSC_m128_f32_2_PowerArmor;

void init_bhkConvert_vBS2HkScaleSC_PowerArmor()
{
	vBS2HkScaleSC_PowerArmor = fBS2HkScaleSC_PowerArmor;
	vBS2HkScaleSC_m128_f32_1_PowerArmor = fBS2HkScaleSC_PowerArmor;
	vBS2HkScaleSC_m128_f32_2_PowerArmor = fBS2HkScaleSC_PowerArmor;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PowerArmor

// @f4 0x142a74870  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PowerArmor;
extern float vHk2BSScaleSC_PowerArmor;
extern float vHk2BSScaleSC_m128_f32_1_PowerArmor;
extern float vHk2BSScaleSC_m128_f32_2_PowerArmor;

void init_bhkConvert_vHk2BSScaleSC_PowerArmor()
{
	vHk2BSScaleSC_PowerArmor = fHk2BSScaleSC_PowerArmor;
	vHk2BSScaleSC_m128_f32_1_PowerArmor = fHk2BSScaleSC_PowerArmor;
	vHk2BSScaleSC_m128_f32_2_PowerArmor = fHk2BSScaleSC_PowerArmor;
}

// @f4 0x142bc63c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor {
class NiRefObject {
public:
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor_Slot {
    NiRefObject* object;
    void* reserved;
};

extern atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor_Slot BSTSingletonSDMBase_pinstanceS_Pathing[1];

// Exit-time destructor of a global array of two million smart pointers, released from the last element to the first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor()
{
    int index = 0x1fffff;
    atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor_Slot* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    do {
        --slot;
        NiRefObject* object = slot->object;
        if (object && (_InterlockedDecrement((long*)&object->m_uiRefCount) & 0x3ff) == 0) {
            object->Destroy();
        }
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PowerArmor

// @f4 0x142bc6420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor

// @f4 0x142bc6430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PowerArmor

// @f4 0x142bc6440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor

// @f4 0x142bc6450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PowerArmor

// @f4 0x142bc6460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PowerArmor

// @f4 0x142bc6470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor

// @f4 0x142bc6480
namespace ns_atexit_PowerArmor_EventHandlerInstance {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSTEventSink_TESHitEvent_vftable[];
extern unsigned char BSTEventSink_TESTriggerEnterEvent_vftable[];
extern unsigned char BSTEventSink_TESTriggerLeaveEvent_vftable[];
extern void* PowerArmor_EventHandlerInstance;
extern void* PowerArmor_EventHandlerInstance_at_8;
extern void* PowerArmor_EventHandlerInstance_at_10;

void* atexit_PowerArmor_EventHandlerInstance()
{
    PowerArmor_EventHandlerInstance_at_10 = BSTEventSink_TESTriggerLeaveEvent_vftable;
    PowerArmor_EventHandlerInstance_at_8 = BSTEventSink_TESTriggerEnterEvent_vftable;
    PowerArmor_EventHandlerInstance = BSTEventSink_TESHitEvent_vftable;
    return BSTEventSink_TESHitEvent_vftable;
}
}   // namespace ns_atexit_PowerArmor_EventHandlerInstance

// @f4 0x142bc64b0
namespace ns_atexit_LoadWatcher {
extern void* LoadWatcher;
extern void* LoadWatcher_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_LoadWatcher()
{
	LoadWatcher = LoadWatcher_vftable;
	MainStatus_UnregisterForStageEvents(&LoadWatcher);
	LoadWatcher = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_LoadWatcher

// @f4 0x142bc64f0
namespace ns_atexit_PowerArmor_bPreloadPAEnter {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPreloadPAEnter:GamePlay".
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAEnter;

// Exit-time destructor of the INI setting "bPreloadPAEnter:GamePlay".  src: STRING "bPreloadPAEnter:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAEnter_GamePlay()
{
    PowerArmor_bPreloadPAEnter.~SettingT();
}
}   // namespace ns_atexit_PowerArmor_bPreloadPAEnter

// @f4 0x142bc6530
namespace ns_atexit_PowerArmor_bPreloadPAExit {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPreloadPAExit:GamePlay".
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAExit;

// Exit-time destructor of the INI setting "bPreloadPAExit:GamePlay".  src: STRING "bPreloadPAExit:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAExit_GamePlay()
{
    PowerArmor_bPreloadPAExit.~SettingT();
}
}   // namespace ns_atexit_PowerArmor_bPreloadPAExit

// @f4 0x142bc6570
namespace ns_atexit_PowerArmor_SwitchToPowerArmor_camTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_PowerArmor;
void BSFixedString_dtor(void *object);

void atexit_PowerArmor_SwitchToPowerArmor_camTarget() { BSFixedString_dtor(&camTarget_PowerArmor); }
}   // namespace ns_atexit_PowerArmor_SwitchToPowerArmor_camTarget

// @f4 0x142bc6580
namespace ns_atexit_PowerArmor_SwitchToPowerArmor_camTarget_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_PowerArmor_2;
void BSFixedString_dtor(void *object);

void atexit_PowerArmor_SwitchToPowerArmor_camTarget_2() { BSFixedString_dtor(&camTarget_PowerArmor_2); }
}   // namespace ns_atexit_PowerArmor_SwitchToPowerArmor_camTarget_2

// @f4 0x142bc6590
namespace ns_atexit_fPowerArmorLimbArmorBase {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorBase".
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorBase;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorBase".  src: STRING "fPowerArmorLimbArmorBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorBase()
{
    fPowerArmorLimbArmorBase.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbArmorBase

// @f4 0x142bc65d0
namespace ns_atexit_fPowerArmorLimbArmorDmgReductionExp {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorDmgReductionExp".
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorDmgReductionExp".  src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
    fPowerArmorLimbArmorDmgReductionExp.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbArmorDmgReductionExp

// @f4 0x142bc6610
namespace ns_atexit_fPowerArmorLimbArmorFactor {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorFactor".
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorFactor".  src: STRING "fPowerArmorLimbArmorFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorFactor()
{
    fPowerArmorLimbArmorFactor.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbArmorFactor

// @f4 0x142bc6650
namespace ns_atexit_fPowerArmorLimbDamageBase {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbDamageBase".
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageBase;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageBase".  src: STRING "fPowerArmorLimbDamageBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageBase()
{
    fPowerArmorLimbDamageBase.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbDamageBase

// @f4 0x142bc6690
namespace ns_atexit_fPowerArmorLimbDamageFactor {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbDamageFactor".
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageFactor".  src: STRING "fPowerArmorLimbDamageFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageFactor()
{
    fPowerArmorLimbDamageFactor.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbDamageFactor

// @f4 0x142bc66d0
namespace ns_atexit_fPowerArmorLimbMaxDamageReduction {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbMaxDamageReduction".
extern SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction;

// Exit-time destructor of the game setting "fPowerArmorLimbMaxDamageReduction".  src: STRING "fPowerArmorLimbMaxDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMaxDamageReduction()
{
    fPowerArmorLimbMaxDamageReduction.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbMaxDamageReduction

// @f4 0x142bc6710
namespace ns_atexit_fPowerArmorLimbMinDamageReduction {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbMinDamageReduction".
extern SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction;

// Exit-time destructor of the game setting "fPowerArmorLimbMinDamageReduction".  src: STRING "fPowerArmorLimbMinDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMinDamageReduction()
{
    fPowerArmorLimbMinDamageReduction.~SettingT();
}
}   // namespace ns_atexit_fPowerArmorLimbMinDamageReduction
