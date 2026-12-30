// Functions of game/ai/combat/CombatInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <atomic>
#include <type_traits>
#include "Setting.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/Collector.h"
#include "shared/CombatObjectBase.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/FunctorObject.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/Member28_Object.h"
#include "shared/Member38_Object.h"
#include "shared/Member40_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/RefCountedObject.h"
#include "shared/Registrant.h"
#include "shared/Shared.h"
#include "fields/CombatInventoryItem.h"
#include "fields/CombatInventoryItemShield.h"
#include "fields/CombatInventoryItemThrown.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/TESWaterForm.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSSoundDescriptorForm.h"
#include "BSFixedString.h"
#include "types/TBO_InstanceData.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "shared/BSStringT.h"
#include "shared/BGSObjectInstanceT.h"
#include "NiPointer.h"
#include "types/EffectItem.h"
#include "shared/Form.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/TESCombatStyle.h"
#include "shared/BGSObjectInstance.h"
#include "types/CombatInventoryItemSlot.h"
#include "types/CombatMagicEffectData.h"
#include "enums/BSContainer.h"

// @f4 0x14104d810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatInventoryItem_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatInventoryItem_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatInventoryItem_lambda_3917b636_operator_call

// @f4 0x14104d860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatInventoryItem_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatInventoryItem_lambda_4b841932_operator_call

// @f4 0x14104d8b0  game/ai/combat/CombatInventoryItem.cpp:138
struct CombatInventoryItemSlot_GetSlotCount_Object;
uint32_t BGSEquipSlot_GetBaseSlotCount(CombatInventoryItemSlot_GetSlotCount_Object* object);

// Reasoned: BGSEquipSlot_GetBaseSlotCount of the held object, or 0.
struct CombatInventoryItemSlot_GetSlotCount_Ref
{
    CombatInventoryItemSlot_GetSlotCount_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotCount() const;
};

uint32_t CombatInventoryItemSlot_GetSlotCount_Ref::CombatInventoryItemSlot_GetSlotCount() const
{
    return object ? BGSEquipSlot_GetBaseSlotCount(object) : 0;
}

// @f4 0x14104d8d0  game/ai/combat/CombatInventoryItem.cpp:146
struct CombatInventoryItemSlot_GetSlotIndex_Object;
uint32_t BGSEquipSlot_GetBaseSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* object, CombatInventoryItemSlot_GetSlotIndex_Object* other);

// Reasoned: BGSEquipSlot_GetBaseSlotIndex of the held object and another, unless they are the same (or there is none).
struct CombatInventoryItemSlot_GetSlotIndex_Ref
{
    CombatInventoryItemSlot_GetSlotIndex_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* other) const;
};

uint32_t CombatInventoryItemSlot_GetSlotIndex_Ref::CombatInventoryItemSlot_GetSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* other) const
{
    CombatInventoryItemSlot_GetSlotIndex_Object* o = object;
    if (o && o != other)
        return BGSEquipSlot_GetBaseSlotIndex(o, other);
    return 0;
}

// @f4 0x14104d8f0  game/ai/combat/CombatInventoryItem.cpp:153
namespace ns_CombatInventoryItemSlot_SaveGame {
// Writes an item's used and required slot counts into the save buffer.
// 0x14104d8f0  CombatInventoryItemSlot::SaveGame  // src: PDB 1.10.155





struct CombatInventoryItemSlot
{
  struct Slots
  {
    unsigned short usUsedSlots;
    unsigned short usRequiredSlots;
  };

  const BGSEquipSlot* pEquipSlot;
  Slots Slot;

  void __fastcall SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

void __fastcall BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* apBuffer, const BGSEquipSlot* apEquipSlot, unsigned int uiFormID);
void __fastcall BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int uiSize);

void __fastcall CombatInventoryItemSlot::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pEquipSlot, 0);

  unsigned short usUsedSlots = Slot.usUsedSlots;
  unsigned int uiUsedSlotsEnd = apSaveGameBuffer->iBufferPosition + 2;
  if (uiUsedSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiUsedSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usUsedSlots;
  apSaveGameBuffer->iBufferPosition = uiUsedSlotsEnd;

  unsigned short usRequiredSlots = Slot.usRequiredSlots;
  unsigned int uiRequiredSlotsEnd = uiUsedSlotsEnd + 2;
  if (uiRequiredSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiRequiredSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usRequiredSlots;
  apSaveGameBuffer->iBufferPosition = uiRequiredSlotsEnd;
}
}   // namespace ns_CombatInventoryItemSlot_SaveGame

// @f4 0x14104d980  game/ai/combat/CombatInventoryItem.cpp:162
namespace ns_CombatInventoryItemSlot_LoadGame {

class BGSLoadFormBuffer;

void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);


struct EquipSlotData
{
    BGSEquipSlot* slot;  // 00
    uint16_t unk08;      // 08
    uint16_t unk0A;      // 0A

    void CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* buffer);
};

// Reads the equip slot form id and the two 16-bit values from the save buffer.
void EquipSlotData::CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        slot = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formID));
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &unk08, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &unk0A, 2, 2);
}
}   // namespace ns_CombatInventoryItemSlot_LoadGame

// @f4 0x14104da80  game/ai/combat/CombatInventoryItem.cpp:183
namespace ns_CombatInventoryItem_ctor {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatInventoryItem_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm(uint64_t, uint64_t, uint64_t);
void BGSObjectInstance_operator_assign(uint64_t, uint64_t);

uint64_t * CombatInventoryItem_ctor(uint64_t *self,int64_t arItem)

{
  *self = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(self + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *self = (uint64_t)CombatInventoryItem_vftable;
  BGSObjectInstance_ctor_TESForm((uint64_t)(self + 2),(uint64_t)(0),(uint64_t)(0));
  *(uint32_t *)&((fields::CombatInventoryItem *)self)->Flags_Flags = 0;
  self[5] = 0;
  *(uint32_t *)(self + 6) = 0;
  BGSObjectInstance_operator_assign((uint64_t)(self + 2),(uint64_t)(arItem + 0x10));
  *(uint32_t *)(self + 4) = *(uint32_t *)(arItem + 0x20);
  self[5] = *(uint64_t *)(arItem + 0x28);
  self[6] = *(uint64_t *)(arItem + 0x30);
  return self;
}
}   // namespace ns_CombatInventoryItem_ctor

// @f4 0x14104db20  game/ai/combat/CombatInventoryItem.cpp:192
class DispatchInterface_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint32_t CombatInventoryItem_Initialize(uint64_t self, uint64_t arSlot)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arSlot);
    *reinterpret_cast<uint64_t*>(self + 0x28) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arSlot + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = value3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1b*>(self)->Invoke();
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) & 0xfffffff0u);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) | static_cast<uint32_t>(callResult1));
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2e*>(self)->Invoke();
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) & 0xffffff0fu);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) | (static_cast<uint32_t>(callResult2) << 4));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_49*>(self)->Invoke(0);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) & 0xfffff0ffu);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) | (static_cast<uint32_t>(callResult3) << 8));
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_67*>(self)->Invoke(1);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) & 0xffff0fffu);
    *reinterpret_cast<uint32_t*>(self + 0x24) = (*reinterpret_cast<const uint32_t*>(self + 0x24) | (static_cast<uint32_t>(callResult4) << 12));
    return (static_cast<uint32_t>(callResult4) << 12);
}

// @f4 0x14104dbb0  game/ai/combat/CombatInventoryItem.cpp:68
float CombatInventoryItem_GetMinRange()
{
    return 0.0f;
}

// @f4 0x14104dbc0  game/ai/combat/CombatInventoryItem.cpp:69
float CombatInventoryItem_GetMaxRange()
{
    return 0.0f;
}

// @f4 0x14104dbd0  game/ai/combat/CombatInventoryItem.cpp:70
float CombatInventoryItem_GetOptimalRange()
{
    return 0.0f;
}

// @f4 0x14104dbe0  game/ai/combat/CombatInventoryItem.cpp:71
extern "C" float real_7f7fffff;

// src: reasoned — getter for a global float
float CombatInventoryItem_GetEquipRange()
{
    return real_7f7fffff;
}

// @f4 0x14104dbf0  game/ai/combat/CombatInventoryItem.cpp:205
extern "C" {
    extern void* pCombatInventoryItemMinEquipTimeArray[];
}

float CombatInventoryItem_GetMinEquipTime(void* rcx) {
    struct Input {
        uint8_t unk00[0x24];
        uint32_t val24;
    };
    struct Target {
        uint64_t unk00;
        float val;
    };

    Input* input = (Input*)rcx;
    int32_t val = (int32_t)input->val24;
    void* ptr = pCombatInventoryItemMinEquipTimeArray[(val >> 4) & 0xF];
    Target* target = (Target*)ptr;
    return target->val;
}

// @f4 0x14104dc20  game/ai/combat/CombatInventoryItem.cpp:74
namespace ns_CombatInventoryItem_CheckBusy {
class CombatInventoryItem;

bool CombatInventoryItem_CheckBusy(const CombatInventoryItem*)
{
    return false;
}
}   // namespace ns_CombatInventoryItem_CheckBusy

// @f4 0x14104dc30  game/ai/combat/CombatInventoryItem.cpp:75
uint8_t CombatController_IsFleeing(void*);

bool CombatInventoryItem_CheckShouldEquip(void*, void* object)
{
    return CombatController_IsFleeing(object) == 0;
}

// @f4 0x14104dc50  game/ai/combat/CombatInventoryItem.cpp:76
namespace ns_CombatInventoryItem_GetResource {
class CombatInventoryItem;

bool CombatInventoryItem_GetResource(const CombatInventoryItem*)
{
    return false;
}
}   // namespace ns_CombatInventoryItem_GetResource

// @f4 0x14104dc60  game/ai/combat/CombatInventoryItem.cpp:77
namespace ns_CombatInventoryItem_Equip {
class CombatInventoryItem;

// src: RTTI (slot 14 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Equip(CombatInventoryItem* object)
{
}
}   // namespace ns_CombatInventoryItem_Equip

// @f4 0x14104dc70  game/ai/combat/CombatInventoryItem.cpp:78
namespace ns_CombatInventoryItem_Unequip {
class CombatInventoryItem;

// src: RTTI (slot 15 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Unequip(CombatInventoryItem* object)
{
}
}   // namespace ns_CombatInventoryItem_Unequip

// @f4 0x14104dc80  game/ai/combat/CombatInventoryItem.cpp:79
namespace ns_CombatInventoryItem_IsValid {
// CombatInventoryItem_IsValid: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
class TESForm;
struct CombatInventoryItem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    TESForm*    Item_pObject;  // 10

    bool CombatInventoryItem_IsValid();
};

bool CombatInventoryItem::CombatInventoryItem_IsValid()
{
    return Item_pObject != 0;
}
}   // namespace ns_CombatInventoryItem_IsValid

// @f4 0x14104dc90  game/ai/combat/CombatInventoryItem.cpp:236
namespace ns_CombatInventoryItem_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct BGSSaveFormBuffer {
    void* vtable;
    char* Buffer;         // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void InventoryItemWrite(BGSSaveFormBuffer* buffer, T value)
{
    uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

void BGSObjectInstance_SaveGame_BGSSaveFormBuffer(void* value, BGSSaveFormBuffer* buffer);  // saves the item's member at +0x10
void CombatInventoryItemSlot_SaveGame(void* value, BGSSaveFormBuffer* buffer);  // saves the item's member at +0x28
void CombatFlagsT_int_SaveGame(void* value, BGSSaveFormBuffer* buffer);  // saves the item's member at +0x24

// src: RTTI (.?AVCombatInventoryItem@@, a CombatObject); fields from this function
struct CombatInventoryItem {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float fScore;          // 20
    uint32_t Flags;       // 24
    uint8_t unk28[8];     // 28
};

void CombatObjectT_SaveGame_CombatFormObject(CombatInventoryItem* item, BGSSaveFormBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatInventoryItem's vtable); the function's name is not known. Saves the base object, the
// member at +0x10, the float at +0x20, then the members at +0x28 and +0x24.
void CombatInventoryItem_SaveGame(CombatInventoryItem* item, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatFormObject(item, apSaveGameBuffer);
    BGSObjectInstance_SaveGame_BGSSaveFormBuffer(item->unk10, apSaveGameBuffer);
    InventoryItemWrite(apSaveGameBuffer, item->fScore);
    CombatInventoryItemSlot_SaveGame(item->unk28, apSaveGameBuffer);
    CombatFlagsT_int_SaveGame(&item->Flags, apSaveGameBuffer);
}
}   // namespace ns_CombatInventoryItem_SaveGame

// @f4 0x14104dd20  game/ai/combat/CombatInventoryItem.cpp:248
namespace ns_CombatInventoryItem_LoadGame {
struct CombatInventoryItem;

struct BGSObjectInstance
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct CombatInventoryItem
{
	char pad00[0x10];
	BGSObjectInstance Item;
	Member20_Object k20;
	Member24_Object Flags;
	Member28_Object k28;
};

void CombatObjectT_LoadGame_CombatFormObject();
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);

void CombatInventoryItem_LoadGame(CombatInventoryItem* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatObjectT_LoadGame_CombatFormObject();
	BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&apThis->Item, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->k28, apLoadGameBuffer);
	CombatFlagsT_int_LoadGame(&apThis->Flags, apLoadGameBuffer);
}
}   // namespace ns_CombatInventoryItem_LoadGame

// @f4 0x14104dd80  game/ai/combat/CombatInventoryItem.cpp:228
namespace ns_CombatInventoryItem_GetDescription {
// Describes the item into a buffer: the item form's editor ID.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESBoundObject;
class BGSVoiceType;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}


// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESFileArray;

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase); the item form is named by its offset
class CombatInventoryItem : public NiRefObject
{
public:
    void GetDescription(char* buffer, uint32_t length) const;

    TESForm* Item_pObject;   // 010
};

void CombatInventoryItem::GetDescription(char* apBuffer, uint32_t auiBufferSize) const
{
    strcpy_s(apBuffer, auiBufferSize, Item_pObject->GetFormEditorID());
}
}   // namespace ns_CombatInventoryItem_GetDescription

// @f4 0x14104ddc0  game/ai/combat/CombatInventoryItem.cpp:72
namespace ns_CombatInventoryItem_GetType {
class CombatInventoryItem;

int CombatInventoryItem_GetType(const CombatInventoryItem*)
{
    return 0;
}
}   // namespace ns_CombatInventoryItem_GetType

// @f4 0x14104ddd0  game/ai/combat/CombatInventoryItem.cpp:73
namespace ns_CombatInventoryItem_GetEquipType {
struct CombatInventoryItem;

struct CombatInventoryItem
{
	char pad00[0x24];
	unsigned int Flags;
};

unsigned int CombatInventoryItem_GetEquipType(CombatInventoryItem* apThis)
{

	return ((int)apThis->Flags >> 4) & 0xf;
}
}   // namespace ns_CombatInventoryItem_GetEquipType

// @f4 0x14104dde0  game/ai/combat/CombatInventoryItem.cpp:80
namespace ns_CombatInventoryItemComposite_IsValid {
// Whether a composite item is valid: both of its items are set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class TESForm;
class CombatInventoryItem : public NiRefObject
{
public:
    TESForm* Item_pObject;   // 010
};

// src: RTTI (CombatInventoryItemComposite)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    bool IsValid() const;

    unsigned char unknown018[0x20];
    TESForm* pSecondaryItem;   // 038
};

bool CombatInventoryItemComposite::IsValid() const
{
    return Item_pObject && pSecondaryItem;
}
}   // namespace ns_CombatInventoryItemComposite_IsValid

// @f4 0x14104de00  game/ai/combat/CombatInventoryItem.cpp:276
namespace ns_CombatInventoryItemComposite_SaveGame {
class BGSSaveFormBuffer;
// src: RTTI
class TESForm;
class CombatInventoryItemComposite
{
public:
    void SaveGame(BGSSaveFormBuffer* target);
    void CombatInventoryItem_SaveGame(void* target);

    uint8_t unk00[0x38];
    TESForm*   item; // 0x38
};

void BGSSaveGameBuffer_SaveFormID_TESForm(void* target, void* item, int flags);

// Virtual slot 3: updates the composite, then hands its item to the target.
void CombatInventoryItemComposite::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatInventoryItem_SaveGame(apSaveGameBuffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, item, 0);
}
}   // namespace ns_CombatInventoryItemComposite_SaveGame

// @f4 0x14104de40  game/ai/combat/CombatInventoryItem.cpp:285
namespace ns_CombatInventoryItemComposite_LoadGame {
class CompositeLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(CompositeLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_int_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x24
void BGSLoadGameBuffer_LoadFormID(CompositeLoadBuffer* buffer, uint32_t* formID);                              // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                            // TESForm::GetFormByID

// src: RTTI (.?AVCombatInventoryItemComposite@@, a CombatInventoryItem); fields from this function
class TESForm;
struct CombatInventoryItemComposite {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float fScore;          // 20
    uint32_t Flags;       // 24
    uint8_t unk28[0x10];  // 28
    void* pSecondaryItem;          // 38 (a form)
};

void CombatObjectT_LoadGame_CombatFormObject(CombatInventoryItemComposite* item, CompositeLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemComposite's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the form at +0x38 (read as an ID).
void CombatInventoryItemComposite_LoadGame(CombatInventoryItemComposite* item, CompositeLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatFormObject(item, apLoadGameBuffer);
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(item->unk10, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &item->fScore, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, apLoadGameBuffer);
    CombatFlagsT_int_LoadGame(&item->Flags, apLoadGameBuffer);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
    item->pSecondaryItem = TESForm_GetFormByNumericID(formID);
}
}   // namespace ns_CombatInventoryItemComposite_LoadGame

// @f4 0x14104ded0  game/ai/combat/CombatInventoryItem.cpp:265
namespace ns_CombatInventoryItemComposite_GetDescription {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" const char str_s_s_7[];
extern "C" void* imp_strcpy_s;

struct CombatInventoryItemComposite {
    uint8_t unk00[0x10];
    TESForm* Item_pObject;
    uint8_t unk18[0x20];
    TESForm* pSecondaryItem;
};

extern "C" int CombatInventoryItemComposite_GetDescription(CombatInventoryItemComposite* self, char* apBuffer, uint32_t auiBufferSize, int a4)
{
    void* r9 = self->pSecondaryItem;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        void* rbx = self->Item_pObject;
        const char* s1 = reinterpret_cast<TESForm*>(r9)->GetFormEditorID();
        const char* s2 = reinterpret_cast<TESForm*>(rbx)->GetFormEditorID();
        return BSsprintf_char_uint64(apBuffer, auiBufferSize, str_s_s_7, s2, s1);
    }
    void* rcx = self->Item_pObject;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    const char* s = reinterpret_cast<TESForm*>(rcx)->GetFormEditorID();
    return reinterpret_cast<int(*)(char*, size_t, const char*)>(imp_strcpy_s)(apBuffer, auiBufferSize, s);
}
}   // namespace ns_CombatInventoryItemComposite_GetDescription

// @f4 0x14104df70  game/ai/combat/CombatInventoryItem.cpp:300
namespace ns_CombatInventoryItemMelee_ctor_BGSObjectInstance {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct BGSObjectInstance
{
    BGSObjectInstance(void* a) throw();
    char pad[0x10];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(void* a) throw() : member(a) {}
    virtual ~CombatInventoryItem() throw();

    BGSObjectInstance member;    // 0x10
};

struct Count
{
    Count() : value(0) {}
    uint32_t value;
};

struct MeleeData
{
    MeleeData(float f1, float f2) throw() : v20(f1), v28(0), v30(0), v38(f2) {}

    float v20;
    Count v24;
    void* v28;
    uint32_t v30;
    uint32_t pad34;
    float v38;
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem, public MeleeData
{
public:
    CombatInventoryItemMelee(void* a, float f1, float f2) throw();
    virtual ~CombatInventoryItemMelee() throw();
};

CombatInventoryItemMelee::CombatInventoryItemMelee(void* arItem, float afScore, float afMaxRange) throw()
    : CombatInventoryItem(arItem), MeleeData(afScore, afMaxRange)
{
}
}   // namespace ns_CombatInventoryItemMelee_ctor_BGSObjectInstance

// @f4 0x14104e000  game/ai/combat/CombatInventoryItem.cpp:81
namespace ns_CombatInventoryItemMelee_GetMaxRange {
struct CombatInventoryItemMelee {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float fMaxRange;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemMelee_GetMaxRange(const CombatInventoryItemMelee* self)
{
    return self->fMaxRange;
}
}   // namespace ns_CombatInventoryItemMelee_GetMaxRange

// @f4 0x14104e010  game/ai/combat/CombatInventoryItem.cpp:82
namespace ns_CombatInventoryItemMelee_GetOptimalRange {
// The optimal range of the item: the value at +0x38 scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // a scale factor

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class TESForm;
class CombatInventoryItem : public NiRefObject
{
public:
    TESForm* Item_pObject;   // 010
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    float GetOptimalRange();

    unsigned char unknown018[0x20];
    float fMaxRange;   // 038
};

float CombatInventoryItemMelee::GetOptimalRange()
{
    return fCombatInventoryOptimalRangePercent_uValue_str * fMaxRange;
}
}   // namespace ns_CombatInventoryItemMelee_GetOptimalRange

// @f4 0x14104e030  game/ai/combat/CombatInventoryItem.cpp:306
namespace ns_CombatInventoryItemMelee_GetEquipRange {
extern "C" float fCombatInventoryMeleeEquipRange_uValue_str;
struct CombatInventoryItemMelee {
    char m_pad_0[0x38];
    float fMaxRange;
};

float CombatInventoryItemMelee_GetEquipRange(const CombatInventoryItemMelee* self) { return fCombatInventoryMeleeEquipRange_uValue_str + self->fMaxRange; }
}   // namespace ns_CombatInventoryItemMelee_GetEquipRange

// @f4 0x14104e050  game/ai/combat/CombatInventoryItem.cpp:324
namespace ns_CombatInventoryItemMelee_CalculateScore {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fCombatInventoryDualWieldScorePenalty_uValue_str;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x2c0];
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pdata = spInstanceData;
    if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
      delete pdata;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arCopy) throw() : BGSObjectInstance(arCopy) {}
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemHeader[8];
  BGSObjectInstance Item;
  char itemState[0x28 - 0x20];
  const BGSEquipSlot *pEquipSlot;
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  virtual float CalculateScore(CombatController *apCombatController) const throw();
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e050
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController) const throw() {
  float fScore = CalculateScore(apCombatController, BGSObjectInstanceT<TESObjectWEAP>(Item));
  const BGSEquipSlot *pSlot = pEquipSlot;
  fScore -= (pSlot->ParentSlotA.size == 0 &&
             pSlot != ActorRef(apCombatController->Attacker()).actor->GetEquipSlot(BGSEquipIndex_DEFAULT))
                ? fCombatInventoryDualWieldScorePenalty_uValue_str
                : 0.0f;
  return fScore;
}
}   // namespace ns_CombatInventoryItemMelee_CalculateScore

// @f4 0x14104e1a0  game/ai/combat/CombatInventoryItem.cpp:335
namespace ns_CombatInventoryItemMelee_CalculateScore_BGSObjectInstanceT {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class TESAmmo;
class TESObjectWEAP;
class CombatFormulas {
public:
  static float CalcCombatWeaponDPS(TESForm *apActorForm, TESForm *apTargetForm,
                                   const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                   const TESAmmo *apAmmo, TESCombatStyle *apCombatStyle) throw();
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char pad70[0x80 - 0x70];
  TESCombatStyle *pCurrentCombatStyle;
  char behaviorState[0x178 - 0x88];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() const throw() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemState[0x40 - 8];
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e1a0
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(apCombatController->Target());
  return CombatFormulas::CalcCombatWeaponDPS(spattacker.actor, sptarget.actor, arWeapon, 0,
                                             apCombatController->pCurrentCombatStyle);
}
}   // namespace ns_CombatInventoryItemMelee_CalculateScore_BGSObjectInstanceT

// @f4 0x14104e380  game/ai/combat/CombatInventoryItem.cpp:346
namespace ns_CombatInventoryItemMelee_CheckBusy {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)






template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104e380
bool CombatInventoryItemRanged::CheckBusy(CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttackerProxy());
    bool bBusy = spattacker->IsMidAttack(spattacker->GetEquipIndex(pEquipSlot)) || spattacker->GetBlocking();
    if (spattacker.spPtr.m_pObject)
        spattacker.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace ns_CombatInventoryItemMelee_CheckBusy

// @f4 0x14104e450  game/ai/combat/CombatInventoryItem.cpp:354
namespace ns_CombatInventoryItemMelee_SaveGame {
struct CombatInventoryItemMelee
{
    uint8_t unknown000[0x38];
    float fMaxRange;
};

struct BGSSaveFormBuffer
{
    uint8_t unknown000[0x8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatInventoryItem_SaveGame(CombatInventoryItemMelee* object, BGSSaveFormBuffer* array);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* array, uint32_t size);

void CombatInventoryItemMelee_SaveGame(CombatInventoryItemMelee* object, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatInventoryItem_SaveGame(object, apSaveGameBuffer);
    float value = object->fMaxRange;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t offset = apSaveGameBuffer->iBufferPosition;
    float* destination = (float*)(apSaveGameBuffer->Buffer + offset);
    *destination = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatInventoryItemMelee_SaveGame

// @f4 0x14104e4b0  game/ai/combat/CombatInventoryItem.cpp:363
namespace ns_CombatInventoryItemMelee_LoadGame {
struct BGSLoadFormBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t alignment);
};

struct BGSObjectInstance
{
    void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSLoadFormBuffer* stream);
    char data[0x10];
};

struct CombatInventoryItemSlot
{
    void CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* stream);
    char data[8];
};

struct Part24
{
    void CombatFlagsT_int_LoadGame(BGSLoadFormBuffer* stream);
    char data[4];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();

    void CombatObjectT_LoadGame_CombatFormObject(BGSLoadFormBuffer* stream);

    char pad08[8];
    BGSObjectInstance part10;    // 0x10
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    virtual void GetMinRange(BGSLoadFormBuffer* stream);
    void LoadGame(BGSLoadFormBuffer* stream);

    uint32_t fScore;               // 0x20
    Part24 part24;    // 0x24
    CombatInventoryItemSlot part28;    // 0x28
    char pad30[8];
    uint32_t fMaxRange;               // 0x38
};

void CombatInventoryItemMelee::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatFormObject(apLoadGameBuffer);
    part10.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fScore, 4, 4);
    part28.CombatInventoryItemSlot_LoadGame(apLoadGameBuffer);
    part24.CombatFlagsT_int_LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fMaxRange, 4, 4);
}
}   // namespace ns_CombatInventoryItemMelee_LoadGame

// @f4 0x14104e530  game/ai/combat/CombatInventoryItem.cpp:86
namespace ns_CombatInventoryItemMelee_GetObjectType {
extern uint32_t CombatInventoryItemMelee_GetClassType_local_static_guard, CombatInventoryItemMelee_GetClassType_uiclassType;
extern const char str_CombatInventoryItemMelee[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetObjectType() {
    if (!(CombatInventoryItemMelee_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemMelee);
    }
    return CombatInventoryItemMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMelee_GetObjectType

// @f4 0x14104e570  game/ai/combat/CombatInventoryItem.cpp:83
namespace ns_CombatInventoryItemMelee_GetType {
class CombatInventoryItemMelee;

unsigned int CombatInventoryItemMelee_GetType(const CombatInventoryItemMelee*)
{
    return 0x1u;
}
}   // namespace ns_CombatInventoryItemMelee_GetType

// @f4 0x14104e580  game/ai/combat/CombatInventoryItem.cpp:314
namespace ns_CombatInventoryItemMelee_GetEquipType {
extern void* KeywordCanUnarmedBlock_DO_pForm;
void BGSObjectInstance_ctor(void*, void*);

struct CombatInventoryItemMelee
{
    uint8_t pad0[0x10];
    uint8_t m10;
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    long uiRefCount;
};

struct Object3
{
    uint8_t pad0[0x158];
    uint8_t m158;
    uint8_t pad159[0x176];
    uint8_t m2cf;
};

struct BGSKeywordForm
{
    virtual void vf0();
    virtual unsigned char GetFormComponentType(void*, void*);
};

struct StackObj20
{
    Object3* m0;
    TBO_InstanceData* m8;
};

int CombatInventoryItemMelee_GetEquipType(CombatInventoryItemMelee* apArg1, unsigned int auiSlotIndex)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor(&tmp, &apArg1->m10);
    TBO_InstanceData* p = tmp.m8;
    if (p != 0)
    {
        if (_InterlockedDecrement(&p->uiRefCount) == 0)
        {
            p->vf0(1);
        }
    }
    if (auiSlotIndex == 0)
    {
        return auiSlotIndex + 1;
    }
    if (auiSlotIndex == 1)
    {
        if (tmp.m0->m2cf == 0)
        {
            BGSKeywordForm* sub = (BGSKeywordForm*)&tmp.m0->m158;
            if (sub->GetFormComponentType(KeywordCanUnarmedBlock_DO_pForm, tmp.m8) == 0)
            {
                return 0;
            }
        }
        return 3;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMelee_GetEquipType

// @f4 0x14104e610  game/ai/combat/CombatInventoryItem.cpp:84
namespace ns_CombatInventoryItemMelee_GetCategory {
// src: RTTI (CombatInventoryItemMelee, virtual slot 20; BGSObjectInstance copy). Returns 5 when the item's object
// instance passes CombatUtilities_IsSecondaryItem, otherwise 0. Real name unknown.

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct BGSObjectInstance;
BGSObjectInstance* BGSObjectInstance_ctor(BGSObjectInstance* instance, const BGSObjectInstance& source) throw();   // copy
bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance& instance) throw();

// src: RTTI/modding community (BGSObjectInstance: object + instance data)
class TESForm;
struct BGSObjectInstance
{
    BGSObjectInstance(const BGSObjectInstance& rhs) { BGSObjectInstance_ctor(this, rhs); }

    TESForm* object;                                  // 00
    BSTSmartPointer<TBO_InstanceData> instanceData; // 08
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee
{
public:
    virtual ~CombatInventoryItemMelee();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual uint32_t GetCategory();

    void* unk08;                 // 08
    BGSObjectInstance item;      // 10
};

uint32_t CombatInventoryItemMelee::GetCategory()
{
    BGSObjectInstance instance(item);
    return CombatUtilities_IsSecondaryItem(instance) ? 5 : 0;
}
}   // namespace ns_CombatInventoryItemMelee_GetCategory

// @f4 0x14104e7a0  game/ai/combat/CombatInventoryItem.cpp:395
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* CombatInventoryItemRanged_QAmmo(UnkObject* self) {
    return self->unk38;
}

// @f4 0x14104e7b0  game/ai/combat/CombatInventoryItem.cpp:87
namespace ns_CombatInventoryItemRanged_GetMinRange {
struct CombatInventoryItemRanged {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float Range_fMinRange;
};

// src: reasoned - float accessor at offset 0x40
float CombatInventoryItemRanged_GetMinRange(const CombatInventoryItemRanged* self)
{
    return self->Range_fMinRange;
}
}   // namespace ns_CombatInventoryItemRanged_GetMinRange

// @f4 0x14104e7c0  game/ai/combat/CombatInventoryItem.cpp:88
namespace ns_CombatInventoryItemRanged_GetMaxRange {
struct CombatInventoryItemRanged {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float Range_fMaxRange;
};

// src: reasoned - float accessor at offset 0x44
float CombatInventoryItemRanged_GetMaxRange(const CombatInventoryItemRanged* self)
{
    return self->Range_fMaxRange;
}
}   // namespace ns_CombatInventoryItemRanged_GetMaxRange

// @f4 0x14104e7d0  game/ai/combat/CombatInventoryItem.cpp:89
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    float unk48;
};

float CombatInventoryItemRanged_GetOptimalRange(C* self)
{
    return self->unk48;
}

// @f4 0x14104e7e0  game/ai/combat/CombatInventoryItem.cpp:90
// The object whose float at 0x44 is read.
struct FloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    float value;
};

float CombatInventoryItemRanged_GetEquipRange(FloatHolder* self)
{
    return self->value;
}

// @f4 0x14104e7f0  game/ai/combat/CombatInventoryItem.cpp:413
namespace ns_CombatInventoryItemRanged_CalculateScore {
struct ItemForm;
struct Ammunition;
struct CombatContext;

struct TBO_InstanceData
{
    virtual void Destroy(uint32_t deletionFlags);
    volatile long references;
};

struct ObjectInstance
{
    ItemForm* form;
    TBO_InstanceData* data;

    void Release()
    {
        TBO_InstanceData* instance = data;
        if (instance && !_InterlockedDecrement(&instance->references))
            instance->Destroy(1);
    }
};

struct CombatInventoryItemRanged
{
    const void* dispatch;
    uint32_t m_uiRefCount;
    ObjectInstance Item;
    uint8_t selectionState[0x18];
    Ammunition* pSecondaryItem;
    uint32_t Range_fMinRange;
    float Range_fMaxRange;
};

void BGSObjectInstance_ctor(ObjectInstance* destination, const ObjectInstance* source);
void BGSObjectInstance_ctor_TESForm(ObjectInstance* destination, ItemForm* form, TBO_InstanceData* data);
float CombatInventoryItemRanged_CalculateScore_BGSObjectInstanceT(CombatContext* context, ObjectInstance* instance, Ammunition* ammo, float range);

float CombatInventoryItemRanged_CalculateScore(const CombatInventoryItemRanged* item, CombatContext* apCombatController)
{
    Ammunition* ammo = item->pSecondaryItem;
    const float range = item->Range_fMaxRange;
    ObjectInstance current;
    BGSObjectInstance_ctor(&current, &item->Item);
    ObjectInstance argument;
    BGSObjectInstance_ctor_TESForm(&argument, current.form, current.data);
    const float result = CombatInventoryItemRanged_CalculateScore_BGSObjectInstanceT(apCombatController, &argument, ammo, range);
    argument.Release();
    current.Release();
    return result;
}
}   // namespace ns_CombatInventoryItemRanged_CalculateScore

// @f4 0x14104eaf0  game/ai/combat/CombatInventoryItem.cpp:93
namespace ns_CombatInventoryItemRanged_Clone {
struct Result1;
struct CombatInventoryItemRanged;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct CombatInventoryItemRanged
{
	char pad00[0x38];
	unsigned __int64 pSecondaryItem;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, CombatInventoryItemRanged*);

Result1* CombatInventoryItemRanged_Clone(CombatInventoryItemRanged* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 u382 = apThis->pSecondaryItem;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = u382;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemRanged_Clone

// @f4 0x14104eb90  game/ai/combat/CombatInventoryItem.cpp:451
namespace ns_CombatInventoryItemRanged_CheckBusy {

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104eb90
bool CombatInventoryItemRanged::CheckBusy(CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttackerProxy());
    bool bBusy = spattacker->IsMidAttack(spattacker->GetEquipIndex(pEquipSlot)) || spattacker->GetBlocking();
    if (spattacker.spPtr.m_pObject)
        spattacker.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace ns_CombatInventoryItemRanged_CheckBusy

// @f4 0x14104ec60  game/ai/combat/CombatInventoryItem.cpp:459
namespace ns_CombatInventoryItemRanged_SaveGame {
// Prepares the owner before the transfer.  src: reasoned name
extern "C" void CombatInventoryItem_SaveGame(void* self);

// Sets the first element of the buffer.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* buffer, void* value, int mode);

// Copies the buffer into the target.  src: reasoned name
extern "C" void CombatRange_SaveGame(void* target, void* buffer);

// Grows the buffer to the given byte size.  src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t size);

// Byte-addressed growable buffer.  src: reasoned name
struct BGSSaveFormBuffer {
    char pad000[8];
    char* Buffer;         // +8
    uint32_t iBufferSize;  // +0x10
    uint32_t iBufferPosition;      // +0x14
};

// Object whose value is appended to the buffer.  src: reasoned name
class TESForm;
struct CombatInventoryItemRanged {
    char pad000[0x38];
    TESForm* pSecondaryItem;      // +0x38
    char field40[8];    // +0x40
    float fOptimalRange;      // +0x48
};

// Appends the object's float value to the buffer.  src: reasoned name
void CombatInventoryItemRanged_SaveGame(CombatInventoryItemRanged* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatInventoryItem_SaveGame(self);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, self->pSecondaryItem, 0);
    CombatRange_SaveGame(&self->field40, apSaveGameBuffer);

    float value = self->fOptimalRange;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(float*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatInventoryItemRanged_SaveGame

// @f4 0x14104ece0  game/ai/combat/CombatInventoryItem.cpp:469
namespace ns_CombatInventoryItemRanged_LoadGame {
struct CombatInventoryItemRanged;

struct Member48_Object
{
	char data[0x8];
};

struct CombatInventoryItemRanged
{
	char pad00[0x40];
	Member40_Object k40;
	Member48_Object k48;
};

void CombatInventoryItemComposite_LoadGame();
void CombatRange_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatInventoryItemRanged_LoadGame(CombatInventoryItemRanged* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatInventoryItemComposite_LoadGame();
	CombatRange_LoadGame(&apThis->k40, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k48, 4, 4);
}
}   // namespace ns_CombatInventoryItemRanged_LoadGame

// @f4 0x14104ed30  game/ai/combat/CombatInventoryItem.cpp:94
extern uint32_t CombatInventoryItemRanged_GetClassType_local_static_guard, CombatInventoryItemRanged_GetClassType_uiclassType;
extern const char str_CombatInventoryItemRanged[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetObjectType() {
    if (!(CombatInventoryItemRanged_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemRanged);
    }
    return CombatInventoryItemRanged_GetClassType_uiclassType;
}

// @f4 0x14104ed70  game/ai/combat/CombatInventoryItem.cpp:91
namespace ns_CombatInventoryItemRanged_GetType {
class CombatInventoryItemRanged;

unsigned int CombatInventoryItemRanged_GetType(const CombatInventoryItemRanged*)
{
    return 0x2u;
}
}   // namespace ns_CombatInventoryItemRanged_GetType

// @f4 0x14104ed80  game/ai/combat/CombatInventoryItem.cpp:404
extern "C" int32_t CombatInventoryItemRanged_GetEquipType(void* self, int32_t auiSlotIndex)
{
    if (auiSlotIndex == 0)
    {
        return 2;
    }
    if (auiSlotIndex == 1)
    {
        return 1;
    }
    return 0;
}

// @f4 0x14104eda0  game/ai/combat/CombatInventoryItem.cpp:92
namespace ns_CombatInventoryItemRanged_GetCategory {

struct TBO_InstanceData
{
    void* __vftable;
    volatile long uiRefCount;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct CombatInventoryItemRanged
{
    void* __vftable;
    unsigned int m_uiRefCount;
    BGSObjectInstance Item;
};

bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance* a_obj);
void BGSObjectInstance_ctor(BGSObjectInstance* a_dst, const BGSObjectInstance* a_src);

unsigned int CombatInventoryItemRanged_GetCategory(const CombatInventoryItemRanged* a_this) // src: PDB 1.10.155
{
    BGSObjectInstance arItem;
    BGSObjectInstance_ctor(&arItem, &a_this->Item);
    bool isSecondary = CombatUtilities_IsSecondaryItem(&arItem);
    TBO_InstanceData* pPtr = arItem.spInstanceData;
    unsigned int category = isSecondary ? 5 : 0;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        ((void(__fastcall *)(TBO_InstanceData*, __int64))(void*)((void**)pPtr->__vftable)[0])(pPtr, 1);
    }
    return category;
}
}   // namespace ns_CombatInventoryItemRanged_GetCategory

// @f4 0x14104edf0  game/ai/combat/CombatInventoryItem.cpp:487
namespace ns_CombatInventoryItemThrown_ctor_BGSObjectInstance {
struct CombatInventoryItemThrown;

struct CombatInventoryItemThrown
{
	void** pVtable;
};

extern void* CombatInventoryItemThrown_vftable[];
void CombatInventoryItemRanged_ctor_BGSObjectInstance(CombatInventoryItemThrown*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

CombatInventoryItemThrown* CombatInventoryItemThrown_ctor_BGSObjectInstance(CombatInventoryItemThrown* apThis, unsigned __int64 arItem, unsigned __int64 apAmmo, unsigned __int64 afScore, unsigned __int64 arRange)
{
	CombatInventoryItemRanged_ctor_BGSObjectInstance(apThis, arItem, apAmmo, afScore, arRange);
	apThis->pVtable = CombatInventoryItemThrown_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemThrown_ctor_BGSObjectInstance

// @f4 0x14104ee30  game/ai/combat/CombatInventoryItem.cpp:95
namespace ns_CombatInventoryItemThrown_GetEquipRange {
extern "C" float fCombatInventoryThrownEquipRange_uValue_str;
struct CombatInventoryItemThrown {
    char m_pad_0[0x44];
    float Range_fMaxRange;
};

float CombatInventoryItemThrown_GetEquipRange(const CombatInventoryItemThrown* self) { return fCombatInventoryThrownEquipRange_uValue_str + self->Range_fMaxRange; }
}   // namespace ns_CombatInventoryItemThrown_GetEquipRange

// @f4 0x14104ee50  game/ai/combat/CombatInventoryItem.cpp:96
namespace ns_CombatInventoryItemThrown_Clone {
struct Result1;
struct CombatInventoryItemThrown;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct CombatInventoryItemThrown
{
	char pad00[0x38];
	unsigned __int64 pSecondaryItem;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemThrown_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, CombatInventoryItemThrown*);

Result1* CombatInventoryItemThrown_Clone(CombatInventoryItemThrown* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 u382 = apThis->pSecondaryItem;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = u382;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = CombatInventoryItemThrown_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemThrown_Clone

// @f4 0x14104efc0  game/ai/combat/CombatInventoryItem.cpp:97
namespace ns_CombatInventoryItemThrown_GetObjectType {
extern uint32_t CombatInventoryItemThrown_GetClassType_local_static_guard, CombatInventoryItemThrown_GetClassType_uiclassType;
extern const char str_CombatInventoryItemThrown[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetObjectType() {
    if (!(CombatInventoryItemThrown_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemThrown);
    }
    return CombatInventoryItemThrown_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemThrown_GetObjectType

// @f4 0x14104f000  game/ai/combat/CombatInventoryItem.cpp:509
namespace ns_CombatInventoryItemGrenade_ctor_BGSObjectInstance {
struct CombatInventoryItemGrenade;

struct CombatInventoryItemGrenade
{
	void** pVtable;
};

extern void* CombatInventoryItemGrenade_vftable[];
void CombatInventoryItemRanged_ctor_BGSObjectInstance(CombatInventoryItemGrenade*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

CombatInventoryItemGrenade* CombatInventoryItemGrenade_ctor_BGSObjectInstance(CombatInventoryItemGrenade* apThis, unsigned __int64 arItem, unsigned __int64 apAmmo, unsigned __int64 afScore, unsigned __int64 arRange)
{
	CombatInventoryItemRanged_ctor_BGSObjectInstance(apThis, arItem, apAmmo, afScore, arRange);
	apThis->pVtable = CombatInventoryItemGrenade_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemGrenade_ctor_BGSObjectInstance

// @f4 0x14104f040  game/ai/combat/CombatInventoryItem.cpp:98
// Returns the global base value plus the object's +0x44 offset.
// src: reasoned name unknown; kept as the placeholder.

extern float fCombatInventoryGrenadeEquipRange_uValue_str;

struct Object14104f040 {
    uint8_t unk00[0x44];
    float offset;

    float CombatInventoryItemGrenade_GetEquipRange();
};

float Object14104f040::CombatInventoryItemGrenade_GetEquipRange()
{
    return fCombatInventoryGrenadeEquipRange_uValue_str + offset;
}

// @f4 0x14104f060  game/ai/combat/CombatInventoryItem.cpp:100
namespace ns_CombatInventoryItemGrenade_Clone {
struct Result1;
struct CombatInventoryItemGrenade;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct CombatInventoryItemGrenade
{
	char pad00[0x38];
	unsigned __int64 pSecondaryItem;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemGrenade_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, CombatInventoryItemGrenade*);

Result1* CombatInventoryItemGrenade_Clone(CombatInventoryItemGrenade* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 u382 = apThis->pSecondaryItem;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = u382;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = CombatInventoryItemGrenade_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemGrenade_Clone

// @f4 0x14104f110  game/ai/combat/CombatInventoryItem.cpp:101
namespace ns_CombatInventoryItemGrenade_GetObjectType {
extern uint32_t CombatInventoryItemGrenade_GetClassType_local_static_guard, CombatInventoryItemGrenade_GetClassType_uiclassType;
extern const char str_CombatInventoryItemGrenade[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetObjectType() {
    if (!(CombatInventoryItemGrenade_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemGrenade);
    }
    return CombatInventoryItemGrenade_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemGrenade_GetObjectType

// @f4 0x14104f150  game/ai/combat/CombatInventoryItem.cpp:99
namespace ns_CombatInventoryItemGrenade_GetCategory {
class CombatInventoryItemGrenade;

unsigned int CombatInventoryItemGrenade_GetCategory(const CombatInventoryItemGrenade*)
{
    return 0x5u;
}
}   // namespace ns_CombatInventoryItemGrenade_GetCategory

// @f4 0x14104f160  game/ai/combat/CombatInventoryItem.cpp:521
namespace ns_CombatInventoryItemShield_ctor_BGSObjectInstance {
struct CombatInventoryItemShield;

class BGSEquipSlot;
struct CombatInventoryItemShield
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float fScore; // +0x20
    int Flags; // +0x24
    BGSEquipSlot* Slot_pEquipSlot; // +0x28
    int Slot_Slot; // +0x30
    uint8_t pad34[0x4];
    float fMaxRange; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemShield_vftable[];
void BGSObjectInstance_ctor(void*);

void* CombatInventoryItemShield_ctor_BGSObjectInstance(CombatInventoryItemShield* apArg1, void* arItem, float afScore, float afMaxRange)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m_uiRefCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor(&apArg1->m10);
    apArg1->fScore = afScore;
    apArg1->Flags = 0;
    apArg1->Slot_pEquipSlot = 0;
    (&apArg1->Slot_Slot)[0] = 0;
    apArg1->fMaxRange = afMaxRange;
    apArg1->m0 = CombatInventoryItemShield_vftable;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemShield_ctor_BGSObjectInstance

// @f4 0x14104f1f0  game/ai/combat/CombatInventoryItem.cpp:102
struct Self14104f1f0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemShield_GetMaxRange(Self14104f1f0* self)
{
    return self->value;
}

// @f4 0x14104f200  game/ai/combat/CombatInventoryItem.cpp:103
namespace ns_CombatInventoryItemShield_GetOptimalRange {
struct CombatInventoryItemShield {
    uint8_t unk00[0x38];
    float fMaxRange;   // 38
};

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // the scale

// src: the function's name is not known. Returns the +0x38 value times fCombatInventoryOptimalRangePercent_uValue_str.
float CombatInventoryItemShield_GetOptimalRange(const CombatInventoryItemShield* owner)
{
    return fCombatInventoryOptimalRangePercent_uValue_str * owner->fMaxRange;
}
}   // namespace ns_CombatInventoryItemShield_GetOptimalRange

// @f4 0x14104f220  game/ai/combat/CombatInventoryItem.cpp:527
namespace ns_CombatInventoryItemShield_GetEquipRange {
extern "C" float fCombatInventoryShieldEquipRange_uValue_str;
struct CombatInventoryItemShield {
    char m_pad_0[0x38];
    float fMaxRange;
};

float CombatInventoryItemShield_GetEquipRange(const CombatInventoryItemShield* self) { return fCombatInventoryShieldEquipRange_uValue_str + self->fMaxRange; }
}   // namespace ns_CombatInventoryItemShield_GetEquipRange

// @f4 0x14104f240  game/ai/combat/CombatInventoryItem.cpp:535
namespace ns_CombatInventoryItemShield_CalculateScore {
// addr: 0x14104f240
// src: public symbol name, PC_PDB_2019 0x14104f240
// CombatInventoryItemShield_14104f240::CombatInventoryItemShield_CalculateScore: the score this shield adds in a
// combat. The attacker handle is resolved to a smart pointer so the reference it
// holds is released again; the shield's own form is copied through its instance
// data, whose value is the score.

// Gamebryo's reference-counted base (private stand-in until include/ has it).
class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if ((uiNewRefCount & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// Gamebryo's reference-counting pointer (private stand-in until include/ has it).
template <class T>
class NiPointer_14104f240
{
public:
    NiPointer_14104f240() : m_pObject(0) {}
    ~NiPointer_14104f240() throw() { if (m_pObject) m_pObject->kRef.DecRefCount(); }

    T* m_pObject;
};

class Actor_14104f240
{
public:
    uint8_t unk000[0x20];
    NiRefObject kRef;                      // 0x20
};

// BSPointerHandleManagerInterface<Actor_14104f240, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const void* apHandle, NiPointer_14104f240<Actor_14104f240>* apSmartPointer) throw();

// A 32-bit object handle (private stand-in for BSUntypedPointerHandle<21,5>).
class BSPointerHandle_14104f240
{
public:
    uint32_t uiHandle;
};

// The attacker handle is read from a shared zero slot once it has been resolved.
extern "C" BSPointerHandle_14104f240 BSUntypedPointerHandle_21_5_hNull;

class HandleHolder_14104f240
{
public:
    HandleHolder_14104f240(Actor_14104f240* apActor, BSPointerHandle_14104f240 ahHandle) throw() : pActor(apActor), hHandle(apActor ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}
    Actor_14104f240* pActor;
    BSPointerHandle_14104f240 hHandle;
    NiPointer_14104f240<Actor_14104f240> spActor;

    BSPointerHandle_14104f240 Resolve(BSPointerHandle_14104f240 ahHandle) const { return pActor ? BSUntypedPointerHandle_21_5_hNull : ahHandle; }
};

class CombatController_14104f240
{
public:
    uint8_t unk000[0x68];
    BSPointerHandle_14104f240 hAttacker;             // 0x68
    uint8_t unk06C[0x10C];
    Actor_14104f240* spCachedAttacker;               // 0x178
};

// The data of a shield's object instance: its own value overrides the form's.
// Its release is a virtual call through its own vtable at slot zero.
class TBO_InstanceData_14104f240
{
public:
    virtual void DeleteThis(unsigned int abDelete) throw();  // 0x00
    long refCount;                           // 0x08
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    uint8_t unk00C[0x54 - 0x0C];
    uint16_t uiValue;                        // 0x54
};

// An instance of a game object: the form and the instance data that overrides it.
// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther) throw() { BGSObjectInstance_ctor(arOther); }
    BGSObjectInstance(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw() { BGSObjectInstance_ctor_TESForm(apForm, apData); }
    void BGSObjectInstance_ctor(const BGSObjectInstance& arOther) throw();
    void BGSObjectInstance_ctor_TESForm(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw();
    ~BGSObjectInstance() throw() { if (pData) pData->DecRefCount(); }

    class TESForm_14104f240* pObject;                  // 0x00
    class TBO_InstanceData_14104f240* pData;         // 0x08
};

// The shield form itself, carrying the same value when there is no instance data.
class TESForm_14104f240
{
public:
    uint8_t unk000[0x2a4];
    uint16_t uiValue;                      // 0x2a4
};

// The common part of every combat inventory entry (its base class, 8 bytes).
class CombatInventoryItem_14104f240
{
public:
    uint32_t unk000;
    uint32_t unk004;
};

// The combat inventory entry the shield is used from.
class CombatInventoryItemShield : public CombatInventoryItem_14104f240
{
public:
    virtual float CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw();

    BGSObjectInstance Item;      // 0x10

};

float CombatInventoryItemShield::CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw()
{
    BGSObjectInstance instance(Item);
    BGSObjectInstance data(instance.pObject, instance.pData);

    HandleHolder_14104f240 holder(apCombatController->spCachedAttacker, apCombatController->hAttacker);
    if (holder.hHandle.uiHandle)
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&holder.hHandle, &holder.spActor);

    uint16_t uiValue = data.pData ? data.pData->uiValue : data.pObject->uiValue;
    float score = (float)uiValue;

    return score;
}
}   // namespace ns_CombatInventoryItemShield_CalculateScore

// @f4 0x14104f420  game/ai/combat/CombatInventoryItem.cpp:106
namespace ns_CombatInventoryItemShield_Clone {
// src: PC_PDB_2019 0x14104f420 (declaration types; members are read and written at byte offsets)

extern uint8_t CombatInventoryItemShield_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatInventoryItem_ctor(uint8_t*, uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatInventoryItemShield_Clone(uint8_t* self)
{
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    uint8_t* allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x40), 0, false);
    if (((uint64_t)allocate != (uint64_t)0)) {
        CombatInventoryItem_ctor(allocate, self);
        *(uint64_t*)(allocate) = (uint64_t)CombatInventoryItemShield_vftable;
        *(uint32_t*)(allocate + 0x38) = *(uint32_t *)&((fields::CombatInventoryItemShield *)self)->fMaxRange;
        return allocate;
    } else {
        return allocate;
    }
}
}   // namespace ns_CombatInventoryItemShield_Clone

// @f4 0x14104f4b0  game/ai/combat/CombatInventoryItem.cpp:553
namespace ns_CombatInventoryItemShield_CheckBusy {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> BSUntypedPointerHandle_21_5_hNull_global;

class CombatController
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemShield_CheckBusy(CombatController* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield::CombatInventoryItemShield_CheckBusy(CombatController* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace ns_CombatInventoryItemShield_CheckBusy

// @f4 0x14104f560  game/ai/combat/CombatInventoryItem.cpp:561
namespace ns_CombatInventoryItemShield_SaveGame {
// CombatInventoryItemShield::SaveGame  // src: PDB 1.10.155
struct CombatInventoryItem {
    unsigned char reserved[0x38];
};

struct CombatInventoryItemShield : CombatInventoryItem {
    float fMaxRange;
};

struct BGSSaveFormBuffer {
    unsigned char reserved[8];
    unsigned char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatInventoryItem_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* aBuffer, uint32_t aNewSize);

void CombatInventoryItemShield_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatInventoryItem_SaveGame(aThis, apSaveGameBuffer);
    float fMaxRange = aThis->fMaxRange;
    uint32_t newPos = apSaveGameBuffer->iBufferPosition + 4;
    if (newPos > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPos);
    *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fMaxRange;
    apSaveGameBuffer->iBufferPosition = newPos;
}
}   // namespace ns_CombatInventoryItemShield_SaveGame

// @f4 0x14104f5c0  game/ai/combat/CombatInventoryItem.cpp:570
namespace ns_CombatInventoryItemShield_LoadGame {
struct CombatInventoryItemShield;


struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};


struct CombatInventoryItemShield
{
	char pad00[0x10];
	BGSObjectInstance Item;
	Member20_Object k20;
	Member24_Object Flags;
	CombatInventoryItemSlot Slot;
	Member38_Object k38;
};

void CombatObjectT_LoadGame_CombatFormObject();
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);

void CombatInventoryItemShield_LoadGame(CombatInventoryItemShield* apThis, unsigned __int64 apLoadGameBuffer)
{
	CombatObjectT_LoadGame_CombatFormObject();
	BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&apThis->Item, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->Slot, apLoadGameBuffer);
	CombatFlagsT_int_LoadGame(&apThis->Flags, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k38, 4, 4);
}
}   // namespace ns_CombatInventoryItemShield_LoadGame

// @f4 0x14104f640  game/ai/combat/CombatInventoryItem.cpp:107
namespace ns_CombatInventoryItemShield_GetObjectType {
extern uint32_t CombatInventoryItemShield_GetClassType_local_static_guard, CombatInventoryItemShield_GetClassType_uiclassType;
extern const char str_CombatInventoryItemShield[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetObjectType() {
    if (!(CombatInventoryItemShield_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemShield);
    }
    return CombatInventoryItemShield_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemShield_GetObjectType

// @f4 0x14104f680  game/ai/combat/CombatInventoryItem.cpp:104
namespace ns_CombatInventoryItemShield_GetType {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetType(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemShield_GetType

// @f4 0x14104f690  game/ai/combat/CombatInventoryItem.cpp:105
namespace ns_CombatInventoryItemShield_GetCategory {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetCategory(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemShield_GetCategory

// @f4 0x14104f6a0  game/ai/combat/CombatInventoryItem.cpp:585
namespace ns_CombatInventoryItemOneHandedBlock_ctor_TESForm {
class TESForm;
struct CombatInventoryItemOneHandedBlock;
struct Object2;

class BGSEquipSlot;
struct CombatInventoryItemOneHandedBlock
{
    void* m0;
    int m_uiRefCount;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    float fScore;
    int Flags;
    BGSEquipSlot* Slot_pEquipSlot;
    int Slot_Slot;
    uint8_t pad34[0x4];
    float fMaxRange;
};

struct Object2
{
    virtual void vf0(int);
    int m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object2* m8;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemShield_vftable[];
extern unsigned char CombatInventoryItemOneHandedBlock_vftable[];
void BGSObjectInstance_ctor_TESForm(void*, void*, int);
void BGSObjectInstance_ctor(void*, void*);

void* CombatInventoryItemOneHandedBlock_ctor_TESForm(CombatInventoryItemOneHandedBlock* apArg1, TESForm* apItem, float afScore, float afMaxRange)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor_TESForm(&tmp, apItem, 0);
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m_uiRefCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor(&apArg1->m10, &tmp);
    Object2* refCount = tmp.m8;
    apArg1->fScore = afScore;
    apArg1->Flags = 0;
    apArg1->Slot_pEquipSlot = 0;
    apArg1->Slot_Slot = 0;
    (&apArg1->fMaxRange)[0] = afMaxRange;
    (&apArg1->m0)[0] = CombatInventoryItemShield_vftable;
    if (refCount != 0)
    {
        if (_InterlockedDecrement((long*)&refCount->m8) == 0)
        {
            void** vtable = *(void***)refCount;
            int arg = 0 + 1;
            ((void (__stdcall*)(Object2*, int))vtable[0])(refCount, arg);
        }
    }
    apArg1->m0 = CombatInventoryItemOneHandedBlock_vftable;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor_TESForm

// @f4 0x14104f760  game/ai/combat/CombatInventoryItem.cpp:109
struct Self14104f760 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float CombatInventoryItemOneHandedBlock_CalculateScore(Self14104f760* self)
{
    return self->value;
}

// @f4 0x14104f770  game/ai/combat/CombatInventoryItem.cpp:110
namespace ns_CombatInventoryItemOneHandedBlock_Clone {
extern const void* const CombatInventoryItemShield_vftable[];
extern const void* const CombatInventoryItemOneHandedBlock_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

// src: RTTI
struct CombatInventoryItemOneHandedBlock
{
    const void* const* vtable;
    uint8_t unk08[0x30];
    int fMaxRange;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void CombatInventoryItem_ctor(CombatInventoryItemOneHandedBlock* item, const void* source);

CombatInventoryItemOneHandedBlock* CombatInventoryItemOneHandedBlock_Clone(const CombatInventoryItemOneHandedBlock* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatInventoryItemOneHandedBlock* item = (CombatInventoryItemOneHandedBlock*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (item)
    {
        CombatInventoryItem_ctor(item, source);
        item->vtable = CombatInventoryItemShield_vftable;
        int value = *(const int*)((const uint8_t*)source + 0x38);
        item->vtable = CombatInventoryItemOneHandedBlock_vftable;
        item->fMaxRange = value;

        return item;
    }

    return 0;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_Clone

// @f4 0x14104f970  game/ai/combat/CombatInventoryItem.cpp:111
namespace ns_CombatInventoryItemOneHandedBlock_GetObjectType {
extern uint32_t CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard, CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern const char str_CombatInventoryItemOneHandedBlock[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetObjectType() {
    if (!(CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemOneHandedBlock);
    }
    return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetObjectType

// @f4 0x14104f9b0  game/ai/combat/CombatInventoryItem.cpp:108
namespace ns_CombatInventoryItemOneHandedBlock_GetCategory {
class CombatInventoryItemOneHandedBlock;

unsigned int CombatInventoryItemOneHandedBlock_GetCategory(const CombatInventoryItemOneHandedBlock*)
{
    return 0x6u;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetCategory

// @f4 0x14104f9c0  game/ai/combat/CombatInventoryItem.cpp:622
namespace ns_CombatInventoryItemTorch_ctor_TESForm {
uint64_t BGSObjectInstance_ctor_TESForm(uint64_t, uint64_t, uint32_t);
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class TBO_InstanceData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemTorch_vftable[];

uint64_t CombatInventoryItemTorch_ctor_TESForm(uint64_t self, uint64_t apItem, float afScore, float afMaxRange)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    BGSObjectInstance_ctor_TESForm(reinterpret_cast<uintptr_t>(&localRecord1), apItem, 0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatInventoryItem_vftable);
    BGSObjectInstance_ctor(self + 0x10, reinterpret_cast<uintptr_t>(&localRecord1));
    const uint64_t value82 = localRecord1.value8;
    *reinterpret_cast<float*>(self + 0x20) = afScore;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    if (!(value82 == 0)) {
        const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value82)->value));
        if (!(atomicValue1131 != 0)) {
            const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value82);
            reinterpret_cast<TBO_InstanceData*>(value82)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
        }
    }
    *reinterpret_cast<float*>(self + 0x38) = afMaxRange;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatInventoryItemTorch_vftable);
    return self;
}
}   // namespace ns_CombatInventoryItemTorch_ctor_TESForm

// @f4 0x14104fa70  game/ai/combat/CombatInventoryItem.cpp:112
namespace ns_CombatInventoryItemTorch_GetMaxRange {
// CombatInventoryItemTorch; src: RTTI. include/ does not define it yet.
struct CombatInventoryItemTorch {
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int fScore;
    int Flags_Flags;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    float fMaxRange;
};

float CombatInventoryItemTorch_GetMaxRange(const CombatInventoryItemTorch* self)
{
    return self->fMaxRange;
}
}   // namespace ns_CombatInventoryItemTorch_GetMaxRange

// @f4 0x14104fa80  game/ai/combat/CombatInventoryItem.cpp:113
namespace ns_CombatInventoryItemTorch_GetOptimalRange {
struct CombatInventoryItemTorch {
    uint8_t unk00[0x38];
    float fMaxRange;   // 38
};

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // the scale

// src: the function's name is not known. Returns the +0x38 value times fCombatInventoryOptimalRangePercent_uValue_str.
float CombatInventoryItemTorch_GetOptimalRange(const CombatInventoryItemTorch* owner)
{
    return fCombatInventoryOptimalRangePercent_uValue_str * owner->fMaxRange;
}
}   // namespace ns_CombatInventoryItemTorch_GetOptimalRange

// @f4 0x14104faa0  game/ai/combat/CombatInventoryItem.cpp:628
namespace ns_CombatInventoryItemTorch_GetEquipRange {
extern "C" float fCombatInventoryTorchEquipRange_uValue_str;
struct CombatInventoryItemTorch {
    char m_pad_0[0x38];
    float fMaxRange;
};

float CombatInventoryItemTorch_GetEquipRange(const CombatInventoryItemTorch* self) { return fCombatInventoryTorchEquipRange_uValue_str + self->fMaxRange; }
}   // namespace ns_CombatInventoryItemTorch_GetEquipRange

// @f4 0x14104fac0  game/ai/combat/CombatInventoryItem.cpp:636
namespace ns_CombatInventoryItemTorch_CalculateScore {
class CombatController;
class CombatInventoryItemTorch;
extern "C" void BGSObjectInstance_ctor(void* self, void* src);
extern "C" float CombatInventoryItemTorch_CalculateScore_TESObjectLIGH(void* self, void* ptr);

struct RefCounted_14104fac0 {
    void* vtable;
    volatile long refCount;
};

struct Holder_14104fac0 {
    void* ptr;
    RefCounted_14104fac0* ref;
};

extern "C" float CombatInventoryItemTorch_CalculateScore(void* self, CombatController* apCombatController)
{
    Holder_14104fac0 holder;
    BGSObjectInstance_ctor(&holder, reinterpret_cast<uint8_t*>(self) + 0x10);
    float result = CombatInventoryItemTorch_CalculateScore_TESObjectLIGH(apCombatController, holder.ptr);
    RefCounted_14104fac0* ref = holder.ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = reinterpret_cast<void**>(ref->vtable);
            typedef void (__fastcall *ReleaseFn)(RefCounted_14104fac0*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(vt[0]);
            fn(ref, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatInventoryItemTorch_CalculateScore

// @f4 0x14104fbe0  game/ai/combat/CombatInventoryItem.cpp:117
namespace ns_CombatInventoryItemTorch_Clone {
// MemoryManager singleton state and the init fence guarding it.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Class vtable referenced by the clone.
extern const unsigned char CombatInventoryItemTorch_vftable[];

// MemoryManager::UpdateInitState
void MemoryManager_UpdateInitState(unsigned char *state, unsigned int *initFence);
// MemoryManager::Allocate
void *MemoryManager_Allocate(unsigned char *state, unsigned int size, unsigned int align, bool zeroed);
// CombatInventoryItem copy constructor
void CombatInventoryItem_ctor(void *dest, void *source);

// CombatInventoryItemTorch // src: RTTI
struct CombatInventoryItemTorch // src: PDB 1.10.155
{
    void *__vftable;      // 0x00
    unsigned char pad[0x30]; // 0x08
    float fMaxRange;      // 0x38

    CombatInventoryItemTorch *Clone(); // src: PDB 1.10.155
};

// CombatInventoryItemTorch::Clone // src: PDB 1.10.155
CombatInventoryItemTorch *CombatInventoryItemTorch::Clone()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatInventoryItemTorch *result =
        (CombatInventoryItemTorch *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (result != nullptr)
    {
        CombatInventoryItem_ctor(result, this);
        result->__vftable = (void *)CombatInventoryItemTorch_vftable;
        result->fMaxRange = this->fMaxRange;
        return result;
    }
    return result;
}
}   // namespace ns_CombatInventoryItemTorch_Clone

// @f4 0x14104fc70  game/ai/combat/CombatInventoryItem.cpp:654
namespace ns_CombatInventoryItemTorch_CheckBusy {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> BSUntypedPointerHandle_21_5_hNull_global;

class CombatController
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemTorch : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemTorch_CheckBusy(CombatController* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemTorch::CombatInventoryItemTorch_CheckBusy(CombatController* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace ns_CombatInventoryItemTorch_CheckBusy

// @f4 0x14104fe90  game/ai/combat/CombatInventoryItem.cpp:682
namespace ns_CombatInventoryItemTorch_SaveGame {
struct CombatInventoryItemTorch
{
    uint8_t unknown000[0x38];
    float fMaxRange;
};

struct BGSSaveFormBuffer
{
    uint8_t unknown000[0x8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatInventoryItem_SaveGame(CombatInventoryItemTorch* object, BGSSaveFormBuffer* array);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* array, uint32_t size);

void CombatInventoryItemTorch_SaveGame(CombatInventoryItemTorch* object, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatInventoryItem_SaveGame(object, apSaveGameBuffer);
    float value = object->fMaxRange;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t offset = apSaveGameBuffer->iBufferPosition;
    float* destination = (float*)(apSaveGameBuffer->Buffer + offset);
    *destination = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatInventoryItemTorch_SaveGame

// @f4 0x14104fef0  game/ai/combat/CombatInventoryItem.cpp:691
namespace ns_CombatInventoryItemTorch_LoadGame {
class TorchLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(TorchLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_int_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x24

// src: RTTI (.?AVCombatInventoryItemTorch@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemTorch {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float fScore;          // 20
    uint32_t Flags;       // 24
    uint8_t unk28[0x10];  // 28
    float fMaxRange;          // 38
};

void CombatObjectT_LoadGame_CombatFormObject(CombatInventoryItemTorch* item, TorchLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemTorch's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the float at +0x38.
void CombatInventoryItemTorch_LoadGame(CombatInventoryItemTorch* item, TorchLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatFormObject(item, apLoadGameBuffer);
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(item->unk10, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &item->fScore, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, apLoadGameBuffer);
    CombatFlagsT_int_LoadGame(&item->Flags, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &item->fMaxRange, 4, 4);
}
}   // namespace ns_CombatInventoryItemTorch_LoadGame

// @f4 0x14104ff70  game/ai/combat/CombatInventoryItem.cpp:118
namespace ns_CombatInventoryItemTorch_GetObjectType {
extern uint32_t CombatInventoryItemTorch_GetClassType_local_static_guard, CombatInventoryItemTorch_GetClassType_uiclassType;
extern const char str_CombatInventoryItemTorch[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetObjectType() {
    if (!(CombatInventoryItemTorch_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemTorch);
    }
    return CombatInventoryItemTorch_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemTorch_GetObjectType

// @f4 0x14104ffb0  game/ai/combat/CombatInventoryItem.cpp:114
namespace ns_CombatInventoryItemTorch_GetType {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetType(const CombatInventoryItemTorch*)
{
    return 0x9u;
}
}   // namespace ns_CombatInventoryItemTorch_GetType

// @f4 0x14104ffc0  game/ai/combat/CombatInventoryItem.cpp:115
namespace ns_CombatInventoryItemTorch_GetEquipType {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetEquipType(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemTorch_GetEquipType

// @f4 0x14104ffd0  game/ai/combat/CombatInventoryItem.cpp:116
namespace ns_CombatInventoryItemTorch_GetCategory {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetCategory(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemTorch_GetCategory

// @f4 0x141050090  game/ai/combat/CombatInventoryItem.cpp:120
class CombatInventoryItemMagic;

bool CombatInventoryItemMagic_CheckShouldEquip(const CombatInventoryItemMagic*)
{
    return true;
}

// @f4 0x1410501c0  game/ai/combat/CombatInventoryItem.cpp:121
namespace ns_CombatInventoryItemMagic_GetMinRange {
struct CombatInventoryItemMagic {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; int f048;
    float Range_fMinRange;
};

// src: reasoned - float accessor at offset 0x4c
float CombatInventoryItemMagic_GetMinRange(const CombatInventoryItemMagic* self)
{
    return self->Range_fMinRange;
}
}   // namespace ns_CombatInventoryItemMagic_GetMinRange

// @f4 0x1410501d0  game/ai/combat/CombatInventoryItem.cpp:122
namespace ns_CombatInventoryItemMagic_GetMaxRange {
struct CombatInventoryItemMagic {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048;
    float Range_fMaxRange;
};

// src: reasoned - float accessor at offset 0x50
float CombatInventoryItemMagic_GetMaxRange(const CombatInventoryItemMagic* self)
{
    return self->Range_fMaxRange;
}
}   // namespace ns_CombatInventoryItemMagic_GetMaxRange

// @f4 0x1410501e0  game/ai/combat/CombatInventoryItem.cpp:123
namespace ns_CombatInventoryItemMagic_GetOptimalRange {
// The optimal range of the item: the value at +0x4C plus a global share of the span up to the value at +0x50.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // a share of the span

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float GetOptimalRange();

    unsigned char unknown010[0x3C];
    float Range_fMinRange;   // 04C
    float Range_fMaxRange;   // 050
};

float CombatInventoryItemMagic::GetOptimalRange()
{
    return (Range_fMaxRange - Range_fMinRange) * fCombatInventoryOptimalRangePercent_uValue_str + Range_fMinRange;
}
}   // namespace ns_CombatInventoryItemMagic_GetOptimalRange

// @f4 0x141050200  game/ai/combat/CombatInventoryItem.cpp:124
namespace ns_CombatInventoryItemMagic_GetEquipRange {
// The equip range of the item: the value at +0x50 when it is positive, otherwise the largest float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float GetEquipRange();

    unsigned char unknown010[0x3C];
    float Range_fMinRange;   // 04C
    float Range_fMaxRange;   // 050
};

float CombatInventoryItemMagic::GetEquipRange()
{
    return Range_fMaxRange > 0.0f ? Range_fMaxRange : FLT_MAX;
}
}   // namespace ns_CombatInventoryItemMagic_GetEquipRange

// @f4 0x141050220  game/ai/combat/CombatInventoryItem.cpp:748
namespace ns_CombatInventoryItemMagic_CalculateScore {
class CombatController;
extern "C" void CombatInventoryItemMagic_CalculateScore_float(void* self, void* a, uint32_t b, float c);

struct CombatInventoryItemMagic {
    void* vtable;
    uint8_t unk08[0x1c];
    int32_t Flags;
};

extern "C" void CombatInventoryItemMagic_CalculateScore(CombatInventoryItemMagic* self, CombatController* apCombatController)
{
    uint32_t edi = static_cast<uint32_t>((self->Flags >> 4) & 0xf);
    float xmm6 = reinterpret_cast<float(__fastcall*)(CombatInventoryItemMagic*)>(
        reinterpret_cast<void**>(self->vtable)[6])(self);
    void* rax = reinterpret_cast<void*(__fastcall*)(CombatInventoryItemMagic*)>(
        reinterpret_cast<void**>(self->vtable)[0x16])(self);
    CombatInventoryItemMagic_CalculateScore_float(apCombatController, rax, edi, xmm6);
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore

// @f4 0x141050290  game/ai/combat/CombatInventoryItem.cpp:759
namespace ns_CombatInventoryItemMagic_CalculateScore_MagicItem_CombatInventoryItem {
// addr: 0x141050290
// src: Fallout 4 PC_PDB_2019 0x141050290 (CombatInventoryItemMagic::CalculateScore)

class LocalTESForm;
class MagicItem;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESFormBase
{
public:
    virtual ~TESFormBase();

    unsigned char pad08[0x18];
};

class LocalActor : public TESFormBase, public NiRefObject
{
public:
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer(NiPointer&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool IsValid() const { return Handle.iHandle != 0; }

    HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<LocalActor>& arHandle, NiPointer<LocalActor>& arSmartPointer) throw();

// The invalid (null) actor handle.
extern const BSPointerHandle<LocalActor> BSUntypedPointerHandle_21_5_hNull_global;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }

    volatile long iRefCount;
};

class LocalBGSObjectInstance
{
public:
    ~LocalBGSObjectInstance() throw()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    LocalTESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void BGSObjectInstance_ctor_TESForm(LocalBGSObjectInstance* apInstance, LocalTESForm* apObject, TBO_InstanceData* apInstanceData) throw();

class CombatController
{
public:
    unsigned char pad00[0x68];
    BSPointerHandle<LocalActor> hAttacker;
    unsigned char pad6c[0x178 - 0x6c];
    NiPointer<LocalActor> spCachedAttacker;
};

struct CombatInventoryItem
{
    enum TYPE
    {
        kType0 = 0
    };
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef
{
    CombatActorRef(BSPointerHandle<LocalActor> aHandle, LocalActor* apCachedActor) throw() :
        pCachedActor(apCachedActor),
        hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
    {
    }

    LocalActor* pCachedActor;
    BSPointerHandle<LocalActor> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup
{
    CombatActorLookup(const CombatActorRef& arRef) throw()
    {
        if (arRef.hActor.IsValid())
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arRef.pCachedActor;
        }
    }

    NiPointer<LocalActor> spActor;
    LocalActor* pActor;
};

struct CombatActorPointer
{
    CombatActorPointer(CombatActorLookup&& arLookup) throw() :
        spActor(static_cast<NiPointer<LocalActor>&&>(arLookup.spActor)),
        pActor(arLookup.pActor)
    {
    }

    NiPointer<LocalActor> spActor;
    LocalActor* pActor;
};

// CombatUtilities::CalculateItemMaxRange
float CombatUtilities_CalculateItemMaxRange(LocalActor* apActor, const LocalBGSObjectInstance& arInstance, LocalTESForm* apAmmo) throw();

// CombatInventoryItemMagic::CalculateScore (with a known maximum range)
float CombatInventoryItemMagic_CalculateScore_float(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();

class LocalCombatInventoryItemMagic
{
public:
    static float CombatInventoryItemMagic_CalculateScore_MagicItem_CombatInventoryItem(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType);
};

// CombatInventoryItemMagic::CalculateScore
float LocalCombatInventoryItemMagic::CombatInventoryItemMagic_CalculateScore_MagicItem_CombatInventoryItem(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType)
{
    CombatActorPointer spattacker(CombatActorLookup(CombatActorRef(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
    LocalBGSObjectInstance kInstance;
    BGSObjectInstance_ctor_TESForm(&kInstance, (LocalTESForm*)apMagic, 0);
    return CombatInventoryItemMagic_CalculateScore_float(apCombatController, apMagic, aeType, CombatUtilities_CalculateItemMaxRange(spattacker.pActor, kInstance, 0));
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore_MagicItem_CombatInventoryItem

// @f4 0x1410503a0  game/ai/combat/CombatInventoryItem.cpp:771
namespace ns_CombatInventoryItemMagic_CalculateScore_float {

// src: PC_PDB_2019 (TESCombatStyle, reduced to the general-data score multipliers it reads)
class TESCombatStyle : public TESForm
{
public:
    float fOffensiveMult;         // 20
    float fDefensiveMult;         // 24
    float fGroupOffensiveMult;    // 28
    float fMeleeScoreMult;        // 2c
    float fMagicScoreMult;        // 30
    float fRangedScoreMult;       // 34
    float fShoutScoreMult;        // 38
    float fUnarmedScoreMult;      // 3c
    float fStaffScoreMult;        // 40
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController
{
public:
    char cEventSource[0x80];                  // 00 CombatEventSource base and the fields up to the combat style
    TESCombatStyle* pCurrentCombatStyle;      // 80
};

class MagicItem;

// src: PC_PDB_2019 (CombatInventoryItem::TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        kMagic = 4,
        kStaff = 6
    };
};

// src: RTTI (CombatMagicItemData)
class CombatMagicItemData
{
public:
    CombatMagicItemData(const MagicItem* apMagic, CombatController* apCombatController) throw();
    bool GatherData() throw();

    void* pVTable;                         // 00
    void* pEffect;                         // 08
    const MagicItem* pMagic;               // 10
    CombatController* pCombatController;   // 18
    NiPointer<TESObjectREFR> spCaster;     // 20
    NiPointer<TESObjectREFR> spTarget;     // 28
    EffectItem* pData30;                         // 30
    float fRange;                          // 38
    CombatMagicEffectData* pData40;                         // 40
    float fScore;                          // 48
};

// src: reasoned name (the minimum range past which the score is doubled)
extern float fCombatRangedDistance_uValue_str;
// src: reasoned name (the long-range multiplier)
extern float fCombatInventoryRangedScoreMult_uValue_str;

// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    static float CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();
};

// src: PC_PDB_2019 0x1410503a0
float CombatInventoryItemMagic::CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange)
{
    float fScore = -1.0f;
    if (apMagic)
    {
        CombatMagicItemData itemData(apMagic, apCombatController);
        if (itemData.GatherData())
        {
            fScore = 1.0f;
            switch (aeType)
            {
            case CombatInventoryItem::kMagic:
                fScore = apCombatController->pCurrentCombatStyle->fMagicScoreMult;
                break;
            case CombatInventoryItem::kStaff:
                fScore = apCombatController->pCurrentCombatStyle->fStaffScoreMult;
                break;
            }
            if (afMaxRange > fCombatRangedDistance_uValue_str)
                fScore *= fCombatInventoryRangedScoreMult_uValue_str;
            fScore *= itemData.fScore;
        }
    }
    return fScore;
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore_float

// @f4 0x1410504a0  game/ai/combat/CombatInventoryItem.cpp:796
namespace ns_CombatInventoryItemMagic_CalculateScoreMult {
extern float real_3f800000;
extern float fCombatRangedDistance_uValue_str[4];
extern float fCombatInventoryRangedScoreMult_uValue_str;

struct TESCombatStyle
{
    uint8_t unknown000[0x30];
    float GeneralData_fMagicScoreMult;
    uint8_t unknown034[0xc];
    float GeneralData_fStaffScoreMult;
};

struct CombatController
{
    uint8_t unknown000[0x80];
    TESCombatStyle* pCurrentCombatStyle;
};

float CombatInventoryItemMagic_CalculateScoreMult(CombatController* apCombatController, float value, uint32_t aeType, float afMaxRange)
{
    float result = real_3f800000;
    switch (aeType)
    {
    case 4:
        result = apCombatController->pCurrentCombatStyle->GeneralData_fMagicScoreMult;
        break;
    case 6:
        result = apCombatController->pCurrentCombatStyle->GeneralData_fStaffScoreMult;
        break;
    }
    if (fCombatRangedDistance_uValue_str[0] < afMaxRange)
        result *= fCombatInventoryRangedScoreMult_uValue_str;
    return result;
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScoreMult

// @f4 0x1410504f0  game/ai/combat/CombatInventoryItem.cpp:721
namespace ns_CombatInventoryItemMagic_GetMagic {
struct CombatInventoryItemMagic { char pad00[0x10]; };
struct TBO_InstanceData;
struct LookupResult { void* value; TBO_InstanceData* keeper; };
struct TBO_InstanceData { virtual void DeleteThis(uint32_t flags); int32_t refCount; };
extern "C" void BGSObjectInstance_ctor(LookupResult* result, void* source);
void* CombatInventoryItemMagic_GetMagic(const CombatInventoryItemMagic* self)
{
    LookupResult result;
    BGSObjectInstance_ctor(&result, (char*)self + 0x10);

    TBO_InstanceData* keeper = result.keeper;
    void* value = result.value;
    if (keeper != NULL && _InterlockedDecrement((long*)&keeper->refCount) == 0)
        keeper->DeleteThis(1);

    return value;
}
}   // namespace ns_CombatInventoryItemMagic_GetMagic

// @f4 0x141050540  game/ai/combat/CombatInventoryItem.cpp:819
namespace ns_CombatInventoryItemMagic_CheckBusy {
struct Actor;
struct ActorHandle { unsigned iBits; };
struct CombatHandlePtr { struct Actor* spObject; struct Actor* pObject; };
struct ActorLookup { struct Actor* pCached; ActorHandle h; };

class MagicItem;
struct MagicCaster
{
    virtual void m0() {}
    virtual void Update() {}
    virtual void CastSpellImmediate() {}
    virtual void FindTouchTarget() {}
    virtual void RequestCastImpl() {}
    virtual void StartChargeImpl() {}
    virtual void StartReadyImpl() {}
    virtual void StartCastImpl() {}
    virtual void FinishCastImpl() {}
    virtual void InterruptCastImpl() {}
    virtual void SpellCast() {}
    virtual void CheckCast() {}
    virtual void GetCasterStatsObject() {}
    virtual void GetCasterAsActor() {}
    virtual void GetCasterObjectReference() {}
    virtual void GetMagicNode() {}
    virtual void ClearMagicNode() {}
    virtual void SetCurrentSpellImpl() {}
    virtual void SelectSpellImpl() {}
    virtual void DeselectSpellImpl() {}
    virtual void SetSkipCheckCast() {}
    virtual void SetCastingTimerForCharge() {}
    virtual int GetState() { return 0; }
    char pad8[0x28 - 8];
    MagicItem* pCurrentSpell;
};

struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    virtual void a0() {}
    virtual void a1() {}
    virtual void a2() {}
    virtual void a3() {}
    virtual void a4() {}
    virtual void a5() {}
    virtual void a6() {}
    virtual void a7() {}
    virtual void a8() {}
    virtual void a9() {}
    virtual void a10() {}
    virtual void a11() {}
    virtual void a12() {}
    virtual void a13() {}
    virtual void a14() {}
    virtual void a15() {}
    virtual void a16() {}
    virtual void a17() {}
    virtual void a18() {}
    virtual void a19() {}
    virtual void a20() {}
    virtual void a21() {}
    virtual void a22() {}
    virtual void a23() {}
    virtual void a24() {}
    virtual void a25() {}
    virtual void a26() {}
    virtual void a27() {}
    virtual void a28() {}
    virtual void a29() {}
    virtual void a30() {}
    virtual void a31() {}
    virtual void a32() {}
    virtual void a33() {}
    virtual void a34() {}
    virtual void a35() {}
    virtual void a36() {}
    virtual void a37() {}
    virtual void a38() {}
    virtual void a39() {}
    virtual void a40() {}
    virtual void a41() {}
    virtual void a42() {}
    virtual void a43() {}
    virtual void a44() {}
    virtual void a45() {}
    virtual void a46() {}
    virtual void a47() {}
    virtual void a48() {}
    virtual void a49() {}
    virtual void a50() {}
    virtual void a51() {}
    virtual void a52() {}
    virtual void a53() {}
    virtual void a54() {}
    virtual void a55() {}
    virtual void a56() {}
    virtual void a57() {}
    virtual void a58() {}
    virtual void a59() {}
    virtual void a60() {}
    virtual void a61() {}
    virtual void a62() {}
    virtual void a63() {}
    virtual void a64() {}
    virtual void a65() {}
    virtual void a66() {}
    virtual void a67() {}
    virtual void a68() {}
    virtual void a69() {}
    virtual void a70() {}
    virtual void a71() {}
    virtual void a72() {}
    virtual void a73() {}
    virtual void a74() {}
    virtual void a75() {}
    virtual void a76() {}
    virtual void a77() {}
    virtual void a78() {}
    virtual void a79() {}
    virtual void a80() {}
    virtual void a81() {}
    virtual void a82() {}
    virtual void a83() {}
    virtual void a84() {}
    virtual void a85() {}
    virtual void a86() {}
    virtual void a87() {}
    virtual void a88() {}
    virtual void a89() {}
    virtual void a90() {}
    virtual void a91() {}
    virtual void a92() {}
    virtual void a93() {}
    virtual void a94() {}
    virtual void a95() {}
    virtual void a96() {}
    virtual void a97() {}
    virtual void a98() {}
    virtual void a99() {}
    virtual void a100() {}
    virtual void a101() {}
    virtual void a102() {}
    virtual void a103() {}
    virtual void a104() {}
    virtual void a105() {}
    virtual void a106() {}
    virtual void a107() {}
    virtual void a108() {}
    virtual void a109() {}
    virtual void a110() {}
    virtual void a111() {}
    virtual void a112() {}
    virtual void a113() {}
    virtual void a114() {}
    virtual void a115() {}
    virtual void a116() {}
    virtual void a117() {}
    virtual void a118() {}
    virtual void a119() {}
    virtual void a120() {}
    virtual void a121() {}
    virtual void a122() {}
    virtual void a123() {}
    virtual MagicCaster* GetMagicCaster(unsigned source) { return 0; }
    char pad8[0x20 - 8];
    NiRefObject handleRefObject;
};

struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6c[0x178 - 0x6c];
    Actor* spCachedAttacker;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result) throw();
bool Actor_GetIsDualCasting(const Actor* actor) throw();
unsigned Actor_GetMagicCastingSource_BGSEquipSlot(Actor* actor, void* source) throw();

struct CombatInventoryItemMagic
{
    virtual void b0() {}
    virtual void b1() {}
    virtual void b2() {}
    virtual void b3() {}
    virtual void b4() {}
    virtual void b5() {}
    virtual void b6() {}
    virtual void b7() {}
    virtual void b8() {}
    virtual void b9() {}
    virtual void b10() {}
    virtual bool CombatInventoryItemMagic_CheckBusy(CombatController* apCombatController) const throw();
    char pad8[0x28 - 8];
    BGSEquipSlot* Slot_pEquipSlot;
};

// addr: 0x141050540
// src: Fallout 4 PC_PDB_2019 0x141050540 (CombatInventoryItemMagic::CheckBusy)
bool CombatInventoryItemMagic::CombatInventoryItemMagic_CheckBusy(CombatController* apCombatController) const throw()
{
    CombatHandlePtr spattacker;
    ActorLookup attackerLookup;
    ActorHandle hAttackerBits = apCombatController->hAttacker;
    Actor* pAttacker = apCombatController->spCachedAttacker;
    ActorHandle* pSelected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (pAttacker == nullptr)
        pSelected = &hAttackerBits;
    unsigned iBits = pSelected->iBits;
    attackerLookup.pCached = pAttacker;
    attackerLookup.h.iBits = iBits;
    spattacker.spObject = nullptr;
    Actor* held = nullptr;
    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&attackerLookup.h, &spattacker);
        held = spattacker.spObject;
        spattacker.pObject = held;
    }
    else
    {
        spattacker.pObject = pAttacker;
    }
    pAttacker = spattacker.pObject;

    MagicCaster* caster = pAttacker->GetMagicCaster(Actor_GetMagicCastingSource_BGSEquipSlot(pAttacker, Slot_pEquipSlot));
    bool busy = caster->pCurrentSpell != nullptr || (caster->GetState() == 1 && Actor_GetIsDualCasting(pAttacker));

    if (held != nullptr)
    {
        NiRefObject* ref = &held->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return busy;
}
}   // namespace ns_CombatInventoryItemMagic_CheckBusy

// @f4 0x141050640  game/ai/combat/CombatInventoryItem.cpp:125
// Reasoned: whether both objects (0x10, 0x38) are set.
struct CombatInventoryItemMagic_IsValid_Object
{
    bool CombatInventoryItemMagic_IsValid() const;

    uint8_t unk00[0x10];
    void*   first;  // 0x10
    uint8_t unk18[0x20];
    void*   second; // 0x38
};

bool CombatInventoryItemMagic_IsValid_Object::CombatInventoryItemMagic_IsValid() const
{
    if (first && second)
        return true;
    return false;
}

// @f4 0x141050660  game/ai/combat/CombatInventoryItem.cpp:828
namespace ns_CombatInventoryItemMagic_SaveGame {
// src: PC_PDB_2019 0x141050660 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size
// to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned int 0x140043fe0, float 0x1400088c0; SaveSimpleData<unsigned int> 0x140041a70, SaveSimpleData<float>
// 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};



// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (SaveGame; the size, 0xC)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0xC];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4, slots 5
// to 20; the size, 0x38)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();

private:
    uint8_t unknown008[0x30];
};

// src: PDB 1.10.155 (base, members, SaveGame, CreateCaster and GetMagic in slots 21 and 22; the size, 0x58)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void CreateCaster() = 0;
    virtual MagicItem* GetMagic() const;

private:
    EffectItem* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange Range;
};

// Saves the inventory item, then the spell's range, duration, magnitude and cost, and the index of its effect in its
// magic item. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatInventoryItemMagic::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    Range.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDuration, sizeof(fDuration), 0);
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(fMagnitude), 0);
    apSaveGameBuffer->SaveData(&fCost, sizeof(fCost), 0);
    unsigned int uieffectIndex = GetMagic()->GetEffectItemIndex(pEffect);
    apSaveGameBuffer->SaveData(&uieffectIndex, sizeof(uieffectIndex), 0);
}
}   // namespace ns_CombatInventoryItemMagic_SaveGame

// @f4 0x141050760  game/ai/combat/CombatInventoryItem.cpp:843
namespace ns_CombatInventoryItemMagic_LoadGame {
uint64_t CombatObjectT_LoadGame_CombatFormObject();
uint64_t BGSObjectInstance_LoadGame_BGSLoadFormBuffer(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatInventoryItemSlot_LoadGame(uint64_t, uint64_t);
uint64_t CombatFlagsT_int_LoadGame(uint64_t, uint64_t);
uint64_t CombatRange_LoadGame(uint64_t, uint64_t);
class CombatInventoryItemMagic {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t GetMagic() = 0;
};

void CombatInventoryItemMagic_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    CombatObjectT_LoadGame_CombatFormObject();
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(self + 0x10, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x20, 4, 4);
    CombatInventoryItemSlot_LoadGame(self + 0x28, apLoadGameBuffer);
    CombatFlagsT_int_LoadGame(self + 0x24, apLoadGameBuffer);
    CombatRange_LoadGame(self + 0x4c, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x40, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x44, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x48, 4, 4);
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint64_t callResult11 = reinterpret_cast<CombatInventoryItemMagic*>(self)->GetMagic();
    if (!(callResult11 == 0)) {
        const uint32_t value14 = outputValue1;
        const uint32_t value15 = *reinterpret_cast<const uint32_t*>(callResult11 + 0xa8);
        if (!(value15 <= value14)) {
            const uint64_t value16 = *reinterpret_cast<const uint64_t*>(callResult11 + 0x98);
            const uint64_t value17 = *reinterpret_cast<const uint64_t*>(value16 + (static_cast<uint64_t>(value14) * 8));
            *reinterpret_cast<uint64_t*>(self + 0x38) = value17;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x38) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x38) = 0;
    return;
}
}   // namespace ns_CombatInventoryItemMagic_LoadGame

// @f4 0x141050870  game/ai/combat/CombatInventoryItem.cpp:119
namespace ns_CombatInventoryItemMagic_GetType {
class CombatInventoryItemMagic;

unsigned int CombatInventoryItemMagic_GetType(const CombatInventoryItemMagic*)
{
    return 0x4u;
}
}   // namespace ns_CombatInventoryItemMagic_GetType

// @f4 0x141050880  game/ai/combat/CombatInventoryItem.cpp:713
uint32_t CombatInventoryItemMagic_GetEquipType(uint64_t self, uint64_t auiSlotIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x38);
    if (!((value2 & 1) == 0)) {
        if (!(static_cast<uint32_t>(auiSlotIndex) == 0)) {
            return 0;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x24);
        return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x24);
    return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
}

// @f4 0x1410508b0  game/ai/combat/CombatInventoryItem.cpp:865
namespace ns_CombatInventoryItemStaff_GetMagic {
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);
class TBO_InstanceData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t CombatInventoryItemStaff_GetMagic(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t result;
    BGSObjectInstance_ctor(reinterpret_cast<uintptr_t>(&localState1), self + 0x10);
    const uint64_t value22 = localState1.value2;
    const uint64_t value12 = localState1.value1;
    if (!(value22 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value22 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value22);
            reinterpret_cast<TBO_InstanceData*>(value22)->Invoke(1);
        }
    }
    if (!(value12 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value12 + 0xd0);
        result = value561;
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace ns_CombatInventoryItemStaff_GetMagic

// @f4 0x141050910  game/ai/combat/CombatInventoryItem.cpp:126
namespace ns_CombatInventoryItemStaff_GetType {
class CombatInventoryItemStaff;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemStaff*)
{
    return CombatInventoryItemType::kStaff;
}
}   // namespace ns_CombatInventoryItemStaff_GetType

// @f4 0x141050920  game/ai/combat/CombatInventoryItem.cpp:128
namespace ns_CombatInventoryItemPotion_CheckBusy {
class CombatInventoryItemPotion;

// src: RTTI (slot 11 of CombatInventoryItemPotion's vtable, shared with 16 other vtables); the function's name is not known. It returns false.
bool CombatInventoryItemPotion_CheckBusy(CombatInventoryItemPotion* object)
{
    return false;
}
}   // namespace ns_CombatInventoryItemPotion_CheckBusy

// @f4 0x141050930  game/ai/combat/CombatInventoryItem.cpp:127
namespace ns_CombatInventoryItemPotion_GetType {
class CombatInventoryItemPotion;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemPotion*)
{
    return CombatInventoryItemType::kPotion;
}
}   // namespace ns_CombatInventoryItemPotion_GetType

// @f4 0x141050940  game/ai/combat/CombatInventoryItem.cpp:129
namespace ns_CombatInventoryItemScroll_GetType {
class CombatInventoryItemScroll;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemScroll*)
{
    return CombatInventoryItemType::kScroll;
}
}   // namespace ns_CombatInventoryItemScroll_GetType

// @f4 0x141050950  game/ai/AIProcess.h:1380
unsigned __int64* CombatInventoryItem_lambda_8c7ba30d_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}

// @f4 0x141050960  game/ai/AIProcess.h:1380
namespace ns_CombatInventoryItem_lambda_8c7ba30d_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t CombatInventoryItem_lambda_8c7ba30d_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatInventoryItem_lambda_8c7ba30d_operator_call

// @f4 0x141050990  game/ai/AIProcess.h:1395
namespace ns_CombatInventoryItem_lambda_dd021312_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t CombatInventoryItem_lambda_dd021312_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatInventoryItem_lambda_dd021312_operator_call

// @f4 0x1410509f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatInventoryItem_lambda_22098a7e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatInventoryItem_lambda_22098a7e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatInventoryItem_lambda_22098a7e_operator_call

// @f4 0x141050a70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatInventoryItem_lambda_84462304_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatInventoryItem_lambda_84462304_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatInventoryItem_lambda_84462304_operator_call

// @f4 0x141050af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatInventoryItem_lambda_3a27307f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatInventoryItem_lambda_3a27307f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatInventoryItem_lambda_3a27307f_operator_call

// @f4 0x141050b80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_0b068864_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatInventoryItem_lambda_0b068864_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatInventoryItem_lambda_0b068864_operator_call

// @f4 0x141050ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_0b068864_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CombatInventoryItem_lambda_0b068864_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CombatInventoryItem_lambda_0b068864_helper_func_cdecl

// @f4 0x141050bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_38fb29f9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatInventoryItem_lambda_38fb29f9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatInventoryItem_lambda_38fb29f9_operator_call

// @f4 0x141050c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_38fb29f9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatInventoryItem_lambda_38fb29f9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatInventoryItem_lambda_38fb29f9_helper_func_cdecl

// @f4 0x141050cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_1954d151_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatInventoryItem_lambda_1954d151_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatInventoryItem_lambda_1954d151_operator_call

// @f4 0x141050d10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatInventoryItem_lambda_1954d151_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatInventoryItem_lambda_1954d151_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatInventoryItem_lambda_1954d151_helper_func_cdecl

// @f4 0x141050d90  game/ai/AIProcess.h:1441
namespace ns_CombatInventoryItem_lambda_3b7719f9_operator_call {
// src: modding community (LocalTESForm, formType at 0x1A)
struct LocalTESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, LocalTESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t CombatInventoryItem_lambda_3b7719f9_operator_call(const FormTypeFilter* filter, LocalTESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatInventoryItem_lambda_3b7719f9_operator_call

// @f4 0x141050dd0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatInventoryItem_lambda_574c384f_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x141050e60  game/ai/AIProcess.h:1441
namespace ns_CombatInventoryItem_lambda_e60a71fa_operator_call {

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

uint32_t CombatInventoryItem_lambda_e60a71fa_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatInventoryItem_lambda_e60a71fa_operator_call

// @f4 0x141050ee0  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_60978a96(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x141050f60  shared/tesforms/character/BGSEquipSlot.h:126
struct SearchTreeNode;

// A pointer walk over a node array.
struct SearchTreeNodeIter {
    SearchTreeNode** ptr;
    SearchTreeNodeIter(SearchTreeNode** p) : ptr(p) {}
    bool operator!=(const SearchTreeNodeIter& other) const { return ptr != other.ptr; }
    void operator++() { ++ptr; }
    SearchTreeNode* operator*() const { return *ptr; }
};

struct SearchTreeNodeArray {
    SearchTreeNode** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    SearchTreeNodeIter begin() const { return SearchTreeNodeIter(size == 0 ? 0 : data); }
    SearchTreeNodeIter end() const { return SearchTreeNodeIter(size == 0 ? 0 : data + size); }
};

struct SearchTreeKey {
    void* value;
};

struct SearchTreeNode {
    char header[0x20];
    SearchTreeNodeArray children;
    uint32_t flags;
    void* value;

    bool IsSearchable() const { return !((flags >> 1) & 1); }
};

// src: reasoned name (walks the tree; returns 0 once a leaf holding the key's value is found, 1 to keep searching)
int SearchTreeNode_FindValue(SearchTreeNode* node, void* context, SearchTreeKey** key)
{
    if (node->children.size != 0) {
        if (node->IsSearchable()) {
            int result = 1;
            for (SearchTreeNode* child : node->children) {
                result = SearchTreeNode_FindValue(child, context, key);
                if (result != 1) {
                    break;
                }
            }
            return result;
        }
        return 1;
    }
    return node->value != (*key)->value;
}

// @f4 0x141051030  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemGrenade;
extern char AutoRegisterCombatObject_CombatInventoryItemGrenade_vftable;
extern unsigned int CombatInventoryItemGrenade_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemGrenade_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(Registrant* object)
{
    if ((CombatInventoryItemGrenade_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemGrenade");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemGrenade_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemGrenade;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemGrenade_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor

// @f4 0x141051120  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemMelee;
extern char AutoRegisterCombatObject_CombatInventoryItemMelee_vftable;
extern unsigned int CombatInventoryItemMelee_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemMelee_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(Registrant* object)
{
    if ((CombatInventoryItemMelee_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMelee");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemMelee_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemMelee;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemMelee_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_ctor

// @f4 0x141051210  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemOneHandedBlock;
extern char AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_vftable;
extern unsigned int CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(Registrant* object)
{
    if ((CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemOneHandedBlock");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemOneHandedBlock;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor

// @f4 0x141051300  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemRanged;
extern char AutoRegisterCombatObject_CombatInventoryItemRanged_vftable;
extern unsigned int CombatInventoryItemRanged_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemRanged_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(Registrant* object)
{
    if ((CombatInventoryItemRanged_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemRanged");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemRanged_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemRanged;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemRanged_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_ctor

// @f4 0x1410513f0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemShield;
extern char AutoRegisterCombatObject_CombatInventoryItemShield_vftable;
extern unsigned int CombatInventoryItemShield_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemShield_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemShield_ctor(Registrant* object)
{
    if ((CombatInventoryItemShield_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemShield");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemShield_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemShield;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemShield_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_ctor

// @f4 0x1410514e0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemThrown;
extern char AutoRegisterCombatObject_CombatInventoryItemThrown_vftable;
extern unsigned int CombatInventoryItemThrown_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemThrown_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(Registrant* object)
{
    if ((CombatInventoryItemThrown_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemThrown");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemThrown_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemThrown;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemThrown_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_ctor

// @f4 0x1410515d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatInventoryItemTorch;
extern char AutoRegisterCombatObject_CombatInventoryItemTorch_vftable;
extern unsigned int CombatInventoryItemTorch_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemTorch_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(Registrant* object)
{
    if ((CombatInventoryItemTorch_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemTorch");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemTorch_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatInventoryItemTorch;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemTorch_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_ctor

// @f4 0x1410516c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemGrenade {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemGrenade

// @f4 0x141051710  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMelee {
class CombatObjectBase;
class CombatInventoryItemMelee;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatFactory;

CombatFactory* BSTSingletonImplicit_QInstance_CombatObjectBase();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given id.
    AutoRegisterFactory(const uint32_t& id)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->creators, id, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, CombatFactory> MeleeRegisterFactory;

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorMap* creators, const uint32_t& id, MeleeRegisterFactory** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public MeleeRegisterFactory
{
public:
    AutoRegisterCreator(const uint32_t& id);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the melee item creator.
template <>
AutoRegisterCreator<CombatInventoryItemMelee, CombatFactory>::AutoRegisterCreator(const uint32_t& id) :
    MeleeRegisterFactory(id)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemMelee

// @f4 0x141051760  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemOneHandedBlock {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemOneHandedBlock

// @f4 0x1410517b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemRanged {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemRanged[];
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemRanged[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemRanged(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatInventoryItemRanged(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatInventoryItemRanged;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatInventoryItemRanged;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemRanged

// @f4 0x141051800  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemShield {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemShield

// @f4 0x141051850  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemThrown {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, ...> and
// AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_CombatInventoryItemThrown;
extern const void* const AutoRegisterCreator_vftable_CombatInventoryItemThrown;

void* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<...>> (constructor): registers
// the creator under its key with the combat object factory manager.
const void** AutoRegisterCreator_CombatInventoryItemThrown(const void** creator, const unsigned int& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_CombatInventoryItemThrown;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatObjectBase()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_CombatInventoryItemThrown;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemThrown

// @f4 0x1410518a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemTorch {
class CombatObjectBase;
class CombatInventoryItemTorch;

template <class Product, class Base>
struct BSTDerivedCreator;

template <class Key, class Product, int Capacity>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItemTorch(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatInventoryItemTorch,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > TorchCreator;

template <>
TorchCreator* TorchCreator::AutoRegisterCreator_ctor_CombatInventoryItemTorch(const uint32_t& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItemTorch

// @f4 0x1410518f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemGrenade {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemGrenade

// @f4 0x141051940  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMelee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMelee;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemMelee

// @f4 0x141051990  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemOneHandedBlock {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemOneHandedBlock

// @f4 0x1410519e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemRanged {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemRanged;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemRanged

// @f4 0x141051a30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemShield {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemShield

// @f4 0x141051a80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemThrown {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemThrown;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemThrown

// @f4 0x141051ad0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemTorch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemTorch;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItemTorch

// @f4 0x141051bf0  game/ai/combat/CombatInventoryItem.h:82
namespace ns_CombatInventoryItem_ctor_2 {
uint64_t BGSObjectInstance_ctor_TESForm(uint64_t, uint32_t, uint32_t);

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatInventoryItem_vftable[];

uint64_t CombatInventoryItem_ctor_2(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>((self + 16) - 0x10) = reinterpret_cast<uintptr_t>(CombatInventoryItem_vftable);
    BGSObjectInstance_ctor_TESForm((self + 16), 0, 0);
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    return self;
}
}   // namespace ns_CombatInventoryItem_ctor_2

// @f4 0x141051c50
namespace ns_CombatInventoryItemComposite_ctor {
struct CombatInventoryItemComposite
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 pSecondaryItem;
};

struct Source
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void CombatInventoryItem_ctor(CombatInventoryItemComposite* apThis, Source* apOther);
extern void* CombatInventoryItemComposite_vftable[];

CombatInventoryItemComposite* CombatInventoryItemComposite_ctor(CombatInventoryItemComposite* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->pSecondaryItem = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemComposite_ctor

// @f4 0x141051c90  game/ai/combat/CombatInventoryItem.h:147
namespace ns_CombatInventoryItemComposite_ctor_BGSObjectInstance {
struct CombatInventoryItemComposite;

class BGSEquipSlot;
class TESForm;
struct CombatInventoryItemComposite
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float fScore; // +0x20
    int Flags; // +0x24
    BGSEquipSlot* Slot_pEquipSlot; // +0x28
    int Slot_Slot; // +0x30
    uint8_t pad34[0x4];
    void* pSecondaryItem; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemComposite_vftable[];
void BGSObjectInstance_ctor(void*, void*, void*);

void* CombatInventoryItemComposite_ctor_BGSObjectInstance(CombatInventoryItemComposite* apArg1, void* arPrimaryItem, TESForm* apSecondaryItem, float afScore)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m_uiRefCount = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor(&apArg1->m10, arPrimaryItem, apSecondaryItem);
    apArg1->fScore = afScore;
    (&apArg1->Flags)[0] = 0;
    apArg1->Slot_pEquipSlot = 0;
    apArg1->Slot_Slot = 0;
    (&apArg1->m0)[0] = CombatInventoryItemComposite_vftable;
    apArg1->pSecondaryItem = apSecondaryItem;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemComposite_ctor_BGSObjectInstance

// @f4 0x141051d10  game/ai/combat/CombatInventoryItem.h:146
namespace ns_CombatInventoryItemComposite_ctor_2 {
// Object instance counter shared by the engine's reference-counted objects.
extern "C" volatile long NiRefObject_ms_uiObjects;

// Constructs the reference-holding subobject embedded at +0x10.
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, void* first, void* second);

// Reference-counted root of the hierarchy.  // src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    virtual void Release();
    uint32_t refCount;      // +0x08
    NiRefObject();
};
inline NiRefObject::NiRefObject() : refCount(0)
{
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
}

// Two-pointer reference holder whose construction is delegated to a helper.
class TESForm;
class TBO_InstanceData;
struct BGSObjectInstance {
    TESForm* pObject;              // +0x00
    TBO_InstanceData* spInstanceData;            // +0x08
    BGSObjectInstance();
};
inline BGSObjectInstance::BGSObjectInstance()
{
    BGSObjectInstance_ctor_TESForm(this, 0, 0);
}

// Base inventory item.  // src: RTTI (??_7CombatInventoryItem@@6B@)
struct CombatInventoryItem : NiRefObject {
    virtual void Reset();
    BGSObjectInstance holder;       // +0x10
    CombatInventoryItem();
};
inline CombatInventoryItem::CombatInventoryItem() {}

// Plain-data tail of the composite item, laid out at +0x20.
struct ExtraFields {
    uint32_t reserved20;    // +0x20 (unused)
    uint32_t count;         // +0x24
    void* target;           // +0x28
    ExtraFields();
};
inline ExtraFields::ExtraFields() : count(0), target(nullptr) {}

// Composite inventory item.  // src: RTTI (??_7CombatInventoryItemComposite@@6B@)
struct CombatInventoryItemComposite : CombatInventoryItem, ExtraFields {
    virtual void Rebuild();
    uint32_t flags;         // +0x30
    CombatInventoryItemComposite();
};

CombatInventoryItemComposite::CombatInventoryItemComposite() : flags(0) {}
}   // namespace ns_CombatInventoryItemComposite_ctor_2

// @f4 0x141051d70
namespace ns_CombatInventoryItemGrenade_ctor {
struct CombatInventoryItemGrenade;
struct Arg1;

struct CombatInventoryItemGrenade
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 pSecondaryItem;
	unsigned __int64 Range;
	unsigned int fOptimalRange;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemGrenade_vftable[];
void CombatInventoryItem_ctor();

CombatInventoryItemGrenade* CombatInventoryItemGrenade_ctor(CombatInventoryItemGrenade* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->pSecondaryItem = apArg1->u38;
	apThis->pVtable = CombatInventoryItemRanged_vftable;
	apThis->Range = apArg1->u40;
	apThis->fOptimalRange = apArg1->u48;
	apThis->pVtable = CombatInventoryItemGrenade_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemGrenade_ctor

// @f4 0x141051dd0  game/ai/combat/CombatInventoryItem.h:247
namespace ns_CombatInventoryItemGrenade_ctor_2 {
// Live NiRefObject count.
extern long NiRefObject_ms_uiObjects;


// A form plus its instance data; the instance data is reference counted.
struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) { BGSObjectInstance_ctor_TESForm(form, data); }
    void BGSObjectInstance_ctor_TESForm(TESForm* form, TBO_InstanceData* data);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatFormObject;

// src: RTTI
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
public:
    CombatFormObject() {}
};

// src: RTTI
class CombatInventoryItem : public CombatFormObject
{
public:
    CombatInventoryItem() : instance(0, 0), Flags_Flags(0), Slot_pEquipSlot(0)
    {
        uint32_t* slot = &unk30;
        *slot = 0;
    }

    BGSObjectInstance instance;    // 10
    uint32_t fScore;             // 20
    uint32_t Flags_Flags;             // 24
    BGSEquipSlot* Slot_pEquipSlot;                // 28
    uint32_t unk30;             // 30
    uint32_t unk34;             // 34
    uint64_t unk38;             // 38
};

struct ZeroPointer
{
    ZeroPointer() : value(0) {}
    void* value;
};

// src: RTTI
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    CombatInventoryItemComposite() {}

    ZeroPointer unk40;          // 40
    uint64_t unk48;             // 48
};

// src: RTTI
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged() {}
};

// src: RTTI
class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown() {}
};

// src: RTTI
class CombatInventoryItemGrenade : public CombatInventoryItemThrown
{
public:
    CombatInventoryItemGrenade();
};

// src: RTTI (constructor of CombatInventoryItemGrenade)
CombatInventoryItemGrenade::CombatInventoryItemGrenade()
{
}
}   // namespace ns_CombatInventoryItemGrenade_ctor_2

// @f4 0x141051e40
namespace ns_CombatInventoryItemMelee_ctor {
struct CombatInventoryItemMelee
{
	void** pVtable;
	char pad08[0x30];
	unsigned int fMaxRange;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(CombatInventoryItemMelee* apThis, Source* apOther);
extern void* CombatInventoryItemMelee_vftable[];

CombatInventoryItemMelee* CombatInventoryItemMelee_ctor(CombatInventoryItemMelee* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = CombatInventoryItemMelee_vftable;
	apThis->fMaxRange = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemMelee_ctor

// @f4 0x141051e80  game/ai/combat/CombatInventoryItem.h:166
namespace ns_CombatInventoryItemMelee_ctor_2 {
// CombatInventoryItemMelee default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct BGSObjectInstance
{
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }

    TESObjectREFR* pObject;  // 00
    NiRefObject* spInstanceData;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    BGSObjectInstance itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    CombatInventoryItemMelee();
    virtual ~CombatInventoryItemMelee();
};

CombatInventoryItemMelee::CombatInventoryItemMelee()
{
}
}   // namespace ns_CombatInventoryItemMelee_ctor_2

// @f4 0x141051ee0
namespace ns_CombatInventoryItemOneHandedBlock_ctor {
struct CombatInventoryItemOneHandedBlock;
struct Arg1;

struct CombatInventoryItemOneHandedBlock
{
	void** pVtable;
	char pad08[0x30];
	unsigned int fMaxRange;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

extern void* CombatInventoryItemShield_vftable[];
extern void* CombatInventoryItemOneHandedBlock_vftable[];
void CombatInventoryItem_ctor();

CombatInventoryItemOneHandedBlock* CombatInventoryItemOneHandedBlock_ctor(CombatInventoryItemOneHandedBlock* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = CombatInventoryItemShield_vftable;
	apThis->fMaxRange = apArg1->u38;
	apThis->pVtable = CombatInventoryItemOneHandedBlock_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor

// @f4 0x141051f20  game/ai/combat/CombatInventoryItem.h:293
namespace ns_CombatInventoryItemOneHandedBlock_ctor_2 {
// CombatInventoryItemOneHandedBlock default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct BGSObjectInstance
{
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }

    TESObjectREFR* pObject;  // 00
    NiRefObject* spInstanceData;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    BGSObjectInstance itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock();
    virtual ~CombatInventoryItemOneHandedBlock();
};

CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock()
{
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor_2

// @f4 0x141051f80
namespace ns_CombatInventoryItemRanged_ctor {
struct CombatInventoryItemRanged;
struct Arg1;

struct CombatInventoryItemRanged
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 pSecondaryItem;
	unsigned __int64 Range;
	unsigned int fOptimalRange;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
void CombatInventoryItem_ctor();

CombatInventoryItemRanged* CombatInventoryItemRanged_ctor(CombatInventoryItemRanged* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->pSecondaryItem = apArg1->u38;
	apThis->pVtable = CombatInventoryItemRanged_vftable;
	apThis->Range = apArg1->u40;
	apThis->fOptimalRange = apArg1->u48;
	return apThis;
}
}   // namespace ns_CombatInventoryItemRanged_ctor

// @f4 0x141051fd0  game/ai/combat/CombatInventoryItem.h:196
namespace ns_CombatInventoryItemRanged_ctor_2 {
extern "C" uint8_t NiRefObject_vftable[];
extern "C" uint8_t CombatInventoryItem_vftable[];
extern "C" uint8_t CombatInventoryItemRanged_vftable[];
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint32_t a, uint32_t b);

class BGSEquipSlot;
struct CombatInventoryItemRanged {
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint8_t unk10[0x14];
    uint32_t Flags;
    BGSEquipSlot* Slot_pEquipSlot;
    uint32_t Slot_Slot;
    uint32_t unk34;
    uint8_t unk38[8];
    void* Range;
};

extern "C" CombatInventoryItemRanged* CombatInventoryItemRanged_ctor_2(CombatInventoryItemRanged* self)
{
    self->vtable = NiRefObject_vftable;
    self->m_uiRefCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&self->unk10, 0, 0);
    self->Flags = 0;
    self->Slot_pEquipSlot = nullptr;
    self->Slot_Slot = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&self->vtable)[0] = CombatInventoryItemRanged_vftable;
    self->Range = nullptr;
    return self;
}
}   // namespace ns_CombatInventoryItemRanged_ctor_2

// @f4 0x141052050
namespace ns_CombatInventoryItemShield_ctor {
struct CombatInventoryItemShield
{
	void** pVtable;
	char pad08[0x30];
	unsigned int fMaxRange;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(CombatInventoryItemShield* apThis, Source* apOther);
extern void* CombatInventoryItemShield_vftable[];

CombatInventoryItemShield* CombatInventoryItemShield_ctor(CombatInventoryItemShield* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = CombatInventoryItemShield_vftable;
	apThis->fMaxRange = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemShield_ctor

// @f4 0x141052090  game/ai/combat/CombatInventoryItem.h:264
namespace ns_CombatInventoryItemShield_ctor_2 {
// CombatInventoryItemShield default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct BGSObjectInstance
{
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }

    TESObjectREFR* pObject;  // 00
    NiRefObject* spInstanceData;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    BGSObjectInstance itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemShield : public CombatInventoryItem
{
public:
    CombatInventoryItemShield();
    virtual ~CombatInventoryItemShield();
};

CombatInventoryItemShield::CombatInventoryItemShield()
{
}
}   // namespace ns_CombatInventoryItemShield_ctor_2

// @f4 0x1410520f0
namespace ns_CombatInventoryItemThrown_ctor {
class CombatInventoryItemThrown;
// The three base-class vtables this constructor re-tags.  src: RTTI
extern "C" char CombatInventoryItemComposite_vftable[];   // ??_7CombatInventoryItemComposite@@6B@
extern "C" char CombatInventoryItemRanged_vftable[];   // ??_7CombatInventoryItemRanged@@6B@
extern "C" char CombatInventoryItemThrown_vftable[];   // ??_7CombatInventoryItemThrown@@6B@

// The base constructor this chains to.  src: reasoned name
extern "C" void CombatInventoryItem_ctor(void* self, const void* pSrc);

// Builds a thrown item from another combat inventory item.  src: reasoned name
void* CombatInventoryItemThrown_ctor(CombatInventoryItemThrown* self, const void* pSrc)
{
    CombatInventoryItem_ctor(self, pSrc);

    *(void**)self = CombatInventoryItemComposite_vftable;
    *(void* *)&((fields::CombatInventoryItemThrown *)self)->pSecondaryItem = *(void**)((char*)pSrc + 0x38);
    *(void**)self = CombatInventoryItemRanged_vftable;
    *(void**)((char*)self + 0x40) = *(void**)((char*)pSrc + 0x40);
    *(uint32_t *)&((fields::CombatInventoryItemThrown *)self)->fOptimalRange = *(uint32_t*)((char*)pSrc + 0x48);
    *(void**)self = CombatInventoryItemThrown_vftable;

    return self;
}
}   // namespace ns_CombatInventoryItemThrown_ctor

// @f4 0x141052150  game/ai/combat/CombatInventoryItem.h:231
namespace ns_CombatInventoryItemThrown_ctor_2 {
// addr: 0x141052150
// src: RTTI CombatInventoryItemThrown, PC_PDB_2019 0x141052150
// CombatInventoryItemThrown::CombatInventoryItemThrown()

extern volatile long NiRefObject_ms_uiObjects; // NiRefObject::ms_uiObjects
extern void* NiRefObject_vftable[];       // NiRefObject vftable
extern void* CombatInventoryItem_vftable[];       // CombatInventoryItem vftable
extern void* CombatInventoryItemThrown_vftable[];       // CombatInventoryItemThrown vftable

class LocalTESForm;
class LocalTBO_InstanceData;

struct LocalBGSObjectInstance;

// BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)
extern void BGSObjectInstance_ctor_TESForm(LocalBGSObjectInstance* self, LocalTESForm* apObject, LocalTBO_InstanceData* apInstanceData);

struct LocalBGSObjectInstance
{
    __forceinline LocalBGSObjectInstance(LocalTESForm* apObject, LocalTBO_InstanceData* apInstanceData) { BGSObjectInstance_ctor_TESForm(this, apObject, apInstanceData); }
    LocalTESForm* pObject;
    LocalTBO_InstanceData* pInstanceData;
};

struct ZeroInt
{
    __forceinline ZeroInt() : v(0) {}
    int v;
};

struct ZeroPtr
{
    __forceinline ZeroPtr() : p(0) {}
    void* p;
};

struct LocalNiRefObject
{
    __forceinline LocalNiRefObject(void** apVtbl) : vftable(NiRefObject_vftable), m_uiRefCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vftable = apVtbl;
    }
    void** vftable;                      // 0x00
    unsigned int m_uiRefCount;           // 0x08
};

struct LocalCombatInventoryItem : LocalNiRefObject
{
    __forceinline LocalCombatInventoryItem() : LocalNiRefObject(CombatInventoryItem_vftable), kItem(0, 0) {}
    LocalBGSObjectInstance kItem;   // 0x10
    float fValue;                        // 0x20
    ZeroInt iSlot;             // 0x24
    ZeroPtr pSource;           // 0x28
    ZeroInt iCount;            // 0x30
    int pad34;
    void* pad38;
    ZeroPtr pTarget;           // 0x40
    void* pad48;
};

struct LocalCombatInventoryItemThrown : LocalCombatInventoryItem
{
    LocalCombatInventoryItemThrown();
};

LocalCombatInventoryItemThrown::LocalCombatInventoryItemThrown()
{
    vftable = CombatInventoryItemThrown_vftable;
}
}   // namespace ns_CombatInventoryItemThrown_ctor_2

// @f4 0x1410521c0
namespace ns_CombatInventoryItemTorch_ctor {
struct CombatInventoryItemTorch
{
	void** pVtable;
	char pad08[0x30];
	unsigned int fMaxRange;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(CombatInventoryItemTorch* apThis, Source* apOther);
extern void* CombatInventoryItemTorch_vftable[];

CombatInventoryItemTorch* CombatInventoryItemTorch_ctor(CombatInventoryItemTorch* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = CombatInventoryItemTorch_vftable;
	apThis->fMaxRange = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemTorch_ctor

// @f4 0x141052200  game/ai/combat/CombatInventoryItem.h:312
namespace ns_CombatInventoryItemTorch_ctor_2 {
// CombatInventoryItemTorch default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct BGSObjectInstance
{
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }

    TESObjectREFR* pObject;  // 00
    NiRefObject* spInstanceData;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    BGSObjectInstance itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    CombatInventoryItemTorch();
    virtual ~CombatInventoryItemTorch();
};

CombatInventoryItemTorch::CombatInventoryItemTorch()
{
}
}   // namespace ns_CombatInventoryItemTorch_ctor_2

// @f4 0x141052440
namespace ns_CombatInventoryItem_dtor {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

struct CombatInventoryItem
{
    uint8_t unknown000[0x18];
    TBO_InstanceData* Item_spInstanceData;
};

void CombatObjectBase_dtor(CombatInventoryItem* object);

void CombatInventoryItem_dtor(CombatInventoryItem* object)
{
    TBO_InstanceData* target = object->Item_spInstanceData;
    if (target != NULL && _InterlockedDecrement(&target->uiRefCount) == 0)
        delete target;
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatInventoryItem_dtor

// @f4 0x141052470
namespace ns_CombatInventoryItemComposite_dtor {
// CombatInventoryItemComposite_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemComposite {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemComposite_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemComposite::CombatInventoryItemComposite_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemComposite_dtor

// @f4 0x1410524a0
namespace ns_CombatInventoryItemGrenade_dtor {
// CombatInventoryItemGrenade_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemGrenade {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemGrenade_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemGrenade::CombatInventoryItemGrenade_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemGrenade_dtor

// @f4 0x1410524d0
namespace ns_CombatInventoryItemMagic_dtor {
// CombatInventoryItemMagic_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemMagic {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagic_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemMagic::CombatInventoryItemMagic_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagic_dtor

// @f4 0x141052500
namespace ns_CombatInventoryItemMelee_dtor {
// CombatInventoryItemMelee_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemMelee {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMelee_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemMelee::CombatInventoryItemMelee_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMelee_dtor

// @f4 0x141052530
namespace ns_CombatInventoryItemOneHandedBlock_dtor {
// CombatInventoryItemOneHandedBlock_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemOneHandedBlock {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemOneHandedBlock_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_dtor

// @f4 0x141052560
namespace ns_CombatInventoryItemRanged_dtor {
// CombatInventoryItemRanged_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemRanged {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemRanged_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemRanged::CombatInventoryItemRanged_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemRanged_dtor

// @f4 0x141052590
namespace ns_CombatInventoryItemShield_dtor {
// CombatInventoryItemShield_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemShield {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemShield_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemShield::CombatInventoryItemShield_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemShield_dtor

// @f4 0x1410525c0
namespace ns_CombatInventoryItemThrown_dtor {
// CombatInventoryItemThrown_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemThrown {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemThrown_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemThrown::CombatInventoryItemThrown_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemThrown_dtor

// @f4 0x1410525f0
namespace ns_CombatInventoryItemTorch_dtor {
// CombatInventoryItemTorch_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemTorch {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemTorch_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemTorch::CombatInventoryItemTorch_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemTorch_dtor

// @f4 0x141052620
namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemGrenade@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemGrenade> : public AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemGrenade>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemGrenade>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemGrenade>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_scalar_deleting_dtor

// @f4 0x141052670
namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMelee> : public AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_scalar_deleting_dtor

// @f4 0x1410526c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemOneHandedBlock@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock> : public AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock

// @f4 0x141052710
namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemRanged@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemRanged> : public AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemRanged>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemRanged>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemRanged>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_scalar_deleting_dtor

// @f4 0x141052760
namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemShield@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemShield> : public AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemShield>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemShield>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemShield>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_scalar_deleting_dtor

// @f4 0x1410527b0
namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemThrown@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemThrown> : public AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemThrown>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemThrown>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemThrown>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_scalar_deleting_dtor

// @f4 0x141052800
namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemTorch@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemTorch> : public AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemTorch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemTorch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemTorch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_scalar_deleting_dtor

// @f4 0x141052850
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemGrenade {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemGrenade

// @f4 0x1410528a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMelee

// @f4 0x1410528f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock

// @f4 0x141052940
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemRanged {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemRanged

// @f4 0x141052990
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemShield {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemShield

// @f4 0x1410529e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemThrown {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemThrown

// @f4 0x141052a30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemTorch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemTorch

// @f4 0x141052a80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemGrenade {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemGrenade

// @f4 0x141052ad0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMelee

// @f4 0x141052b20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock

// @f4 0x141052b70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemRanged {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemRanged

// @f4 0x141052bc0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemShield {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemShield

// @f4 0x141052c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemThrown {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemThrown

// @f4 0x141052c60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemTorch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemTorch

// @f4 0x141052cb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemGrenade {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemGrenade

// @f4 0x141052d00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemMelee

// @f4 0x141052d50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemOneHandedBlock

// @f4 0x141052da0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemRanged {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemRanged

// @f4 0x141052df0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemShield {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemShield

// @f4 0x141052e40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemThrown {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemThrown

// @f4 0x141052e90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemTorch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItemTorch

// @f4 0x141052ee0
namespace ns_CombatObjectT_scalar_deleting_dtor_CombatFormObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGSLoadFormBuffer;

class BGSSaveFormBuffer;

class CombatFormObject;

class CombatObjectSaveLoadManager;

template <class T0, class T1, class T2, class T3> class CombatObjectT;

void CombatObjectBase_dtor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object);  // CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s destructor

// src: RTTI (slot 0 of CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s vtable, .?AV?$CombatObjectT@VCombatFormObject@@VCombatObjectSaveLoadManager@@VBGSSaveFormBuffer@@VBGSLoadFormBuffer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatObjectT_scalar_deleting_dtor_CombatFormObject

// @f4 0x141052f40
namespace ns_CombatFormObject_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: RTTI (slot 0 of CombatFormObject's vtable, .?AVCombatFormObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFormObject* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatFormObject_scalar_deleting_dtor

// @f4 0x141052fa0
namespace ns_CombatInventoryItem_scalar_deleting_dtor {
struct TBO_InstanceData
{
    void** vtable;
    long   uiRefCount;
};

struct CombatInventoryItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Item_pObject;
    TBO_InstanceData* Item_spInstanceData;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void CombatObjectBase_dtor(CombatInventoryItem*);

CombatInventoryItem* CombatInventoryItem_scalar_deleting_dtor(CombatInventoryItem* object, uint32_t flags)
{
    TBO_InstanceData* ref = object->Item_spInstanceData;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0)
            ((void (*)(TBO_InstanceData*, int))ref->vtable[0])(ref, 1);
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_CombatInventoryItem_scalar_deleting_dtor

// @f4 0x141053020
namespace ns_CombatInventoryItemComposite_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemComposite_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemComposite_scalar_deleting_dtor

// @f4 0x1410530a0
namespace ns_CombatInventoryItemGrenade_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemGrenade_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemGrenade_scalar_deleting_dtor

// @f4 0x141053120
namespace ns_CombatInventoryItemMagic_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct TBO_InstanceData
{
    virtual void Delete(unsigned flags);
    volatile long references;
};

struct CombatInventoryItemMagic
{
    std::aligned_storage<0x18, 8>::type inventoryItem;
    TBO_InstanceData* resource;
};

void CombatObjectBase_dtor(CombatInventoryItemMagic* item);

CombatInventoryItemMagic* CombatInventoryItemMagic_scalar_deleting_dtor(CombatInventoryItemMagic* item, unsigned flags)
{
    TBO_InstanceData* resource = item->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Delete(1);
    CombatObjectBase_dtor(item);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, false);
    }
    return item;
}
}   // namespace ns_CombatInventoryItemMagic_scalar_deleting_dtor

// @f4 0x1410531a0
namespace ns_CombatInventoryItemMelee_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMelee_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMelee_scalar_deleting_dtor

// @f4 0x141053220
namespace ns_CombatInventoryItemOneHandedBlock_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemOneHandedBlock_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_scalar_deleting_dtor

// @f4 0x1410532a0
namespace ns_CombatInventoryItemRanged_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemRanged_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemRanged_scalar_deleting_dtor

// @f4 0x141053320
namespace ns_CombatInventoryItemShield_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemShield_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemShield_scalar_deleting_dtor

// @f4 0x1410533a0
namespace ns_CombatInventoryItemThrown_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemThrown_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemThrown_scalar_deleting_dtor

// @f4 0x141053420
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemTorch_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x1410534c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemGrenade_ctor_2(void* memory);  // CombatInventoryItemGrenade's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemGrenade on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemGrenade_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Create

// @f4 0x141053510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMelee_ctor_2(void* memory);  // CombatInventoryItemMelee's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMelee on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemMelee_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Create

// @f4 0x141053560  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatInventoryItemOneHandedBlock {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemOneHandedBlock_ctor_2(void* memory);  // CombatInventoryItemOneHandedBlock's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemOneHandedBlock on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemOneHandedBlock_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItemOneHandedBlock

// @f4 0x1410535b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemRanged_ctor_2(void* memory);  // CombatInventoryItemRanged's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemRanged on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemRanged_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Create

// @f4 0x141053600  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemShield_ctor_2(void* memory);  // CombatInventoryItemShield's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemShield on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemShield_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Create

// @f4 0x141053650  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemThrown_ctor_2(void* memory);  // CombatInventoryItemThrown's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemThrown on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemThrown_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Create

// @f4 0x1410536a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemTorch_ctor_2(void* memory);  // CombatInventoryItemTorch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemTorch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemTorch_ctor_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Create

// @f4 0x1410536f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053710  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053730  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemOneHandedBlock(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053750  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053770  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053790  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537d0  game/ai/combat/CombatInventoryItem.h:255
namespace ns_CombatInventoryItemGrenade_GetClassType {
extern uint32_t CombatInventoryItemGrenade_GetClassType_local_static_guard, CombatInventoryItemGrenade_GetClassType_uiclassType;
extern const char str_CombatInventoryItemGrenade[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetClassType() {
    if (!(CombatInventoryItemGrenade_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemGrenade);
    }
    return CombatInventoryItemGrenade_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemGrenade_GetClassType

// @f4 0x141053810  game/ai/combat/CombatInventoryItem.h:183
namespace ns_CombatInventoryItemMelee_GetClassType {
extern uint32_t CombatInventoryItemMelee_GetClassType_local_static_guard, CombatInventoryItemMelee_GetClassType_uiclassType;
extern const char str_CombatInventoryItemMelee[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetClassType() {
    if (!(CombatInventoryItemMelee_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemMelee);
    }
    return CombatInventoryItemMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMelee_GetClassType

// @f4 0x141053850  game/ai/combat/CombatInventoryItem.h:302
namespace ns_CombatInventoryItemOneHandedBlock_GetClassType {
extern uint32_t CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard, CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern const char str_CombatInventoryItemOneHandedBlock[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetClassType() {
    if (!(CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemOneHandedBlock);
    }
    return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetClassType

// @f4 0x141053890  game/ai/combat/CombatInventoryItem.h:217
namespace ns_CombatInventoryItemRanged_GetClassType {
extern uint32_t CombatInventoryItemRanged_GetClassType_local_static_guard, CombatInventoryItemRanged_GetClassType_uiclassType;
extern const char str_CombatInventoryItemRanged[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetClassType() {
    if (!(CombatInventoryItemRanged_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemRanged);
    }
    return CombatInventoryItemRanged_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemRanged_GetClassType

// @f4 0x1410538d0  game/ai/combat/CombatInventoryItem.h:281
namespace ns_CombatInventoryItemShield_GetClassType {
extern uint32_t CombatInventoryItemShield_GetClassType_local_static_guard, CombatInventoryItemShield_GetClassType_uiclassType;
extern const char str_CombatInventoryItemShield[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetClassType() {
    if (!(CombatInventoryItemShield_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemShield);
    }
    return CombatInventoryItemShield_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemShield_GetClassType

// @f4 0x141053910  game/ai/combat/CombatInventoryItem.h:240
namespace ns_CombatInventoryItemThrown_GetClassType {
extern uint32_t CombatInventoryItemThrown_GetClassType_local_static_guard, CombatInventoryItemThrown_GetClassType_uiclassType;
extern const char str_CombatInventoryItemThrown[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetClassType() {
    if (!(CombatInventoryItemThrown_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemThrown);
    }
    return CombatInventoryItemThrown_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemThrown_GetClassType

// @f4 0x141053950  game/ai/combat/CombatInventoryItem.h:330
namespace ns_CombatInventoryItemTorch_GetClassType {
extern uint32_t CombatInventoryItemTorch_GetClassType_local_static_guard, CombatInventoryItemTorch_GetClassType_uiclassType;
extern const char str_CombatInventoryItemTorch[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetClassType() {
    if (!(CombatInventoryItemTorch_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemTorch);
    }
    return CombatInventoryItemTorch_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemTorch_GetClassType

// @f4 0x142ab91e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem

// @f4 0x142ab9210  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatInventoryItem()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab9220  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem

// @f4 0x142ab9230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem

// @f4 0x142ab9240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem

// @f4 0x142ab9250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem

// @f4 0x142ab9260  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem();

void init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem

// @f4 0x142ab9270  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float DEG_15_CombatInventoryItem;

// Derives one global setting from another at startup.
void init_DEG_15_CombatInventoryItem()
{
    DEG_15_CombatInventoryItem = DEG_1_CombatInventoryItem * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatInventoryItem

// @f4 0x142ab9290  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatInventoryItem {
extern float DEG_TO_RAD_CombatInventoryItem;
extern float DEG_1_CombatInventoryItem;

void init_DEG_1_CombatInventoryItem()
{
    DEG_1_CombatInventoryItem = DEG_TO_RAD_CombatInventoryItem;
}
}   // namespace ns_init_DEG_1_CombatInventoryItem

// @f4 0x142ab92b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatInventoryItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatInventoryItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatInventoryItem, 0);
}

// @f4 0x142ab92c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem {
extern float fHk2BSScaleSC_CombatInventoryItem;
extern float fBS2HkScaleSC_CombatInventoryItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem()
{
    fBS2HkScaleSC_CombatInventoryItem = 1.0f / fHk2BSScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem

// @f4 0x142ab92e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem {
extern float DEG_15_CombatInventoryItem;
extern float fMaxAngleToConsiderForwardC_CombatInventoryItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem()
{
    fMaxAngleToConsiderForwardC_CombatInventoryItem = DEG_15_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem

// @f4 0x142ab9300  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem {
extern float DEG_15_CombatInventoryItem;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem = DEG_15_CombatInventoryItem;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem

// @f4 0x142ab9320  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float fSmallAngleS_CombatInventoryItem;

void init_Movement_Constants_fSmallAngleS_CombatInventoryItem()
{
    fSmallAngleS_CombatInventoryItem = DEG_1_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatInventoryItem

// @f4 0x142ab9340  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float fSmallAngleSpeedS_CombatInventoryItem;

void init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem()
{
    fSmallAngleSpeedS_CombatInventoryItem = DEG_1_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem

// @f4 0x142ab9360  game/ai/combat/CombatInventoryItem.cpp:57
namespace ns_init_registerCombatInventoryItemGrenade {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemGrenade;
void AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemGrenade();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemGrenade()
{
    AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(&registerCombatInventoryItemGrenade);
    return atexit_atonexit(atexit_registerCombatInventoryItemGrenade);
}
}   // namespace ns_init_registerCombatInventoryItemGrenade

// @f4 0x142ab9380  game/ai/combat/CombatInventoryItem.cpp:55
namespace ns_init_registerCombatInventoryItemMelee {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemMelee;
void AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemMelee();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemMelee()
{
    AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(&registerCombatInventoryItemMelee);
    return atexit_atonexit(atexit_registerCombatInventoryItemMelee);
}
}   // namespace ns_init_registerCombatInventoryItemMelee

// @f4 0x142ab93a0  game/ai/combat/CombatInventoryItem.cpp:60
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemOneHandedBlock;
void AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemOneHandedBlock();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemOneHandedBlock()
{
    AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(&registerCombatInventoryItemOneHandedBlock);
    return atexit_atonexit(atexit_registerCombatInventoryItemOneHandedBlock);
}

// @f4 0x142ab93c0  game/ai/combat/CombatInventoryItem.cpp:56
namespace ns_init_registerCombatInventoryItemRanged {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemRanged;
void AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemRanged();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemRanged()
{
    AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(&registerCombatInventoryItemRanged);
    return atexit_atonexit(atexit_registerCombatInventoryItemRanged);
}
}   // namespace ns_init_registerCombatInventoryItemRanged

// @f4 0x142ab93e0  game/ai/combat/CombatInventoryItem.cpp:59
namespace ns_init_registerCombatInventoryItemShield {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemShield;
void AutoRegisterCombatObject_CombatInventoryItemShield_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemShield();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemShield()
{
    AutoRegisterCombatObject_CombatInventoryItemShield_ctor(&registerCombatInventoryItemShield);
    return atexit_atonexit(atexit_registerCombatInventoryItemShield);
}
}   // namespace ns_init_registerCombatInventoryItemShield

// @f4 0x142ab9400  game/ai/combat/CombatInventoryItem.cpp:58
namespace ns_init_registerCombatInventoryItemThrown {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemThrown;
void AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemThrown();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemThrown()
{
    AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(&registerCombatInventoryItemThrown);
    return atexit_atonexit(atexit_registerCombatInventoryItemThrown);
}
}   // namespace ns_init_registerCombatInventoryItemThrown

// @f4 0x142ab9420  game/ai/combat/CombatInventoryItem.cpp:61
namespace ns_init_registerCombatInventoryItemTorch {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemTorch;
void AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemTorch();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemTorch()
{
    AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(&registerCombatInventoryItemTorch);
    return atexit_atonexit(atexit_registerCombatInventoryItemTorch);
}
}   // namespace ns_init_registerCombatInventoryItemTorch

// @f4 0x142ab9440  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem {
extern float fBS2HkScaleSC_CombatInventoryItem;
extern float vBS2HkScaleSC_CombatInventoryItem;
extern float vBS2HkScaleSC_m128_f32_1_CombatInventoryItem;
extern float vBS2HkScaleSC_m128_f32_2_CombatInventoryItem;

void init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem()
{
	vBS2HkScaleSC_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
	vBS2HkScaleSC_m128_f32_1_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
	vBS2HkScaleSC_m128_f32_2_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem

// @f4 0x142ab9470  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem {
extern float fHk2BSScaleSC_CombatInventoryItem;
extern float vHk2BSScaleSC_CombatInventoryItem;
extern float vHk2BSScaleSC_m128_f32_1_CombatInventoryItem;
extern float vHk2BSScaleSC_m128_f32_2_CombatInventoryItem;

void init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem()
{
	vHk2BSScaleSC_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
	vHk2BSScaleSC_m128_f32_1_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
	vHk2BSScaleSC_m128_f32_2_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem

// @f4 0x142bea5b0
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

// @f4 0x142bea610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatInventoryItem

// @f4 0x142bea620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatInventoryItem

// @f4 0x142bea630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatInventoryItem

// @f4 0x142bea640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatInventoryItem

// @f4 0x142bea650
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatInventoryItem;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_CombatInventoryItem); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem

// @f4 0x142bea660
namespace ns_atexit_registerCombatInventoryItemGrenade {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemGrenade;

void atexit_registerCombatInventoryItemGrenade()
{
    registerCombatInventoryItemGrenade = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemGrenade

// @f4 0x142bea670
namespace ns_atexit_registerCombatInventoryItemMelee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemMelee;

void atexit_registerCombatInventoryItemMelee()
{
    registerCombatInventoryItemMelee = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemMelee

// @f4 0x142bea680
namespace ns_atexit_registerCombatInventoryItemOneHandedBlock {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemOneHandedBlock;

void atexit_registerCombatInventoryItemOneHandedBlock()
{
    registerCombatInventoryItemOneHandedBlock = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemOneHandedBlock

// @f4 0x142bea690
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemRanged;

void atexit_registerCombatInventoryItemRanged()
{
    registerCombatInventoryItemRanged = &IBSTCreator_CombatObjectBase_vftable;
}

// @f4 0x142bea6a0
namespace ns_atexit_registerCombatInventoryItemShield {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemShield;

void atexit_registerCombatInventoryItemShield()
{
    registerCombatInventoryItemShield = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemShield

// @f4 0x142bea6b0
namespace ns_atexit_registerCombatInventoryItemThrown {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemThrown;

void atexit_registerCombatInventoryItemThrown()
{
    registerCombatInventoryItemThrown = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemThrown

// @f4 0x142bea6c0
namespace ns_atexit_registerCombatInventoryItemTorch {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemTorch;

void atexit_registerCombatInventoryItemTorch()
{
    registerCombatInventoryItemTorch = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemTorch
