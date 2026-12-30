// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/KeyObject.h"
#include "shared/CombatObjectBase.h"
#include "types/CombatController.h"
#include "types/CombatBlackboard.h"

// @f4 0x141083500  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterOffensive(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive();
    return;
}

// @f4 0x141083510  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterParalyze(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze();
    return;
}

// @f4 0x141083520  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterReanimate(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate();
    return;
}

// @f4 0x141083530  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterRestore(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore();
    return;
}

// @f4 0x141083540  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterScript(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript();
    return;
}

// @f4 0x141083550  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterStagger(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger();
    return;
}

// @f4 0x141083560  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterSummon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon();
    return;
}

// @f4 0x141083570  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect();
    return;
}

// @f4 0x141083580  game/ai/combat/CombatInventoryItem.h:450
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterWard(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard();
    return;
}

// @f4 0x141083590  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatMagicCaster(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster

// @f4 0x1410835b0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatMagicCaster_2

// @f4 0x1410835d0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatMagicEffectData(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1410835e0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_CombatMagicEffectData(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x141083600  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatMagicEffectData()
{
}

// @f4 0x141083610  game/ai/combat/CombatState.h:132
namespace ns_CombatState_QAnticipatedThreatArray {
// CombatState_QAnticipatedThreatArray: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct CombatState {
    void* UnreachableTargetArray_pBuffer; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
    void* QAnticipatedThreatArray();
};
void* CombatState::QAnticipatedThreatArray() { return &value80; }
}   // namespace ns_CombatState_QAnticipatedThreatArray

// @f4 0x141083620  game/ai/combat/CombatAimController.h:125
namespace ns_CombatAimController_QCombatController {
class CombatController;
struct CombatAimController {
    uint64_t unk00;
    uint64_t unk08;
    CombatController* pCombatController;
    CombatController* QCombatController();
};

CombatController* CombatAimController::QCombatController() {
    return pCombatController;
}
}   // namespace ns_CombatAimController_QCombatController

// @f4 0x141083630  game/ai/combat/CombatInventoryItem.h:371
namespace ns_CombatInventoryItemMagic_QCost {
struct CombatInventoryItemMagic {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float fCost;
    float QCost();
};

// src: reasoned - float accessor at offset 0x48
float CombatInventoryItemMagic::QCost()
{
    return fCost;
}
}   // namespace ns_CombatInventoryItemMagic_QCost

// @f4 0x141083640  game/ai/combat/CombatInventoryItem.h:367
namespace ns_CombatInventoryItemMagic_QDuration {
struct CombatInventoryItemMagic {
    char m_pad[0x40];
    float fDuration;
    float QDuration();
};

float CombatInventoryItemMagic::QDuration() { return fDuration; }
}   // namespace ns_CombatInventoryItemMagic_QDuration

// @f4 0x141083650  game/ai/combat/CombatInventoryItem.h:365
namespace ns_CombatInventoryItemMagic_QEffect {
class EffectItem;
struct CombatInventoryItemMagic {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Item_pObject;
    uint64_t Item_spInstanceData;
    uint64_t unk20;
    uint64_t Slot_pEquipSlot;
    uint64_t unk30;
    EffectItem* pEffect;
    EffectItem* QEffect();
};

EffectItem* CombatInventoryItemMagic::QEffect() {
    return pEffect;
}
}   // namespace ns_CombatInventoryItemMagic_QEffect

// @f4 0x141083660  game/ai/combat/CombatMagicCaster.cpp:988
struct CheckForHostileCasterFunctor {
    uint32_t fDistanceSquared;
    uint8_t bCheckCharge;
    uint8_t bHostileCaster;
    unsigned int QHostileCaster();
};

unsigned int CheckForHostileCasterFunctor::QHostileCaster() {
    return bHostileCaster;
}

// @f4 0x141083670  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_CombatMagicEffectDataManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

void* BSTSingletonSDM_QInstance_CombatMagicEffectDataManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
}
}   // namespace ns_BSTSingletonSDM_QInstance_CombatMagicEffectDataManager

// @f4 0x141083680  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatMagicEffectDataManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

void* BSTSingletonSDMBase_QInstance_CombatMagicEffectDataManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatMagicEffectDataManager

// @f4 0x141083690  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatMagicEffectDataManager {
extern char BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CombatMagicEffectDataManager() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CombatMagicEffectDataManager() const
{
    return &BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatMagicEffectDataManager

// @f4 0x1410836a0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_CombatMagicEffectData(void* value)
{
    return value;
}

// @f4 0x1410836b0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CombatMagicEffectData(void* value)
{
    return value;
}

// @f4 0x1410836c0  game/ai/combat/CombatMagicCaster.h:50
namespace ns_CombatMagicItemData_QMagic {
class MagicItem;
struct CombatMagicItemData {
    uint64_t unk00;
    uint64_t result;
    MagicItem* pMagic;
    const MagicItem* QMagic();
};

const MagicItem* CombatMagicItemData::QMagic() {
    return pMagic;
}
}   // namespace ns_CombatMagicItemData_QMagic

// @f4 0x1410836d0  game/ai/combat/CombatInventoryItem.h:369
namespace ns_CombatInventoryItemMagic_QMagnitude {
struct CombatInventoryItemMagic {
    char m_pad[0x44];
    float fMagnitude;
    float QMagnitude();
};

float CombatInventoryItemMagic::QMagnitude() { return fMagnitude; }
}   // namespace ns_CombatInventoryItemMagic_QMagnitude

// @f4 0x1410836e0  game/ai/combat/CombatMagicCaster.h:49
namespace ns_CombatMagicItemData_QTarget {
struct CombatMagicItemData {
    uint64_t unk00;
    uint64_t result;
    uint64_t pMagic;
    uint64_t pCombatController;
    uint64_t spAttacker;
    uint8_t unk28;
    void* QTarget();
};

void* CombatMagicItemData::QTarget() {
    return &unk28;
}
}   // namespace ns_CombatMagicItemData_QTarget

// @f4 0x1410836f0  game/ai/combat/CombatState.h:99
namespace ns_CombatState_QTargetDetected {
struct CombatState {
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint8_t bTargetDetected;
    unsigned int QTargetDetected();
};

unsigned int CombatState::QTargetDetected() {
    return bTargetDetected;
}
}   // namespace ns_CombatState_QTargetDetected

// @f4 0x141083700  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMagicEffectData {
extern char BSTScatterTableKernel_deadbeef_CombatMagicEffectData;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatMagicEffectData() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatMagicEffectData() const
{
    return &BSTScatterTableKernel_deadbeef_CombatMagicEffectData;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMagicEffectData

// @f4 0x141083710  game/ai/combat/CombatThreatMap.h:62
struct Self {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - copies the field at 0x14 through an out pointer
int* CombatThreat_QThreatRef(Self* self, int* out)
{
    *out = self->value;
    return out;
}

// @f4 0x141083720  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatMagicEffectData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatMagicEffectData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatMagicEffectData

// @f4 0x141083730  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatMagicEffectData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatMagicEffectData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatMagicEffectData

// @f4 0x141083740  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatMagicEffectData {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CombatMagicEffectData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatMagicEffectData

// @f4 0x141083880  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1410839d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatMagicEffectData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_CombatMagicEffectData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CombatMagicEffectData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_CombatMagicEffectData_BSTScatterTableHeapAllocator

// @f4 0x141083ac0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterArmor {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141083ad0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x141083ae0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterChameleon {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141083af0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterCloak {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141083b00  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterDisarm {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x141083b10  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141083b20  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterLight {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141083b30  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterOffensive {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141083b40  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterParalyze {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141083b50  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterReanimate {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141083b60  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterRestore {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
class ActorValueInfo;
struct EffectSetting {
    uint8_t unk00[0xd8];
    ActorValueInfo* data_pPrimaryAV;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct EffectItem {
    uint8_t unk00[0x10];
    EffectSetting* pEffectSetting;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    EffectItem* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
class CombatBlackboard;

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterRestore(ComputedFloatOwner* owner, CombatController* apCombatController)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->pEffectSetting->data_pPrimaryAV);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(apCombatController->pCombatBlackboard, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141083bb0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterScript {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141083bc0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterStagger {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141083bd0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterSummon {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141083be0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141083bf0  game/ai/combat/CombatInventoryItem.h:448
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemMagic_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}

// @f4 0x141083c00  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterArmor {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141083c10  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x141083c20  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterChameleon {
class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141083c30  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterCloak {
class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141083c40  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterDisarm {
class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x141083c50  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141083c60  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterLight {
class CombatInventoryItemPotion;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141083c70  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterOffensive {
class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141083c80  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterParalyze {
class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141083c90  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterReanimate {
class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141083ca0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterRestore {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
class ActorValueInfo;
struct EffectSetting {
    uint8_t unk00[0xd8];
    ActorValueInfo* data_pPrimaryAV;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct EffectItem {
    uint8_t unk00[0x10];
    EffectSetting* pEffectSetting;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    EffectItem* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterRestore(ComputedFloatOwner* owner, CombatController* apCombatController)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->pEffectSetting->data_pPrimaryAV);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(apCombatController->pCombatBlackboard, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141083cf0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterScript {
class CombatInventoryItemPotion;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141083d00  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterStagger {
class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141083d10  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterSummon {
class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141083d20  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141083d30  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterWard {
class CombatInventoryItemPotion;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141083d40  game/ai/combat/CombatInventoryItem.h:448
class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>* object)
{
}

// @f4 0x141083d50  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141083d60  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterChameleon {
class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141083d70  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterCloak {
class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141083d80  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterDisarm {
class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x141083d90  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141083da0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterLight {
class CombatInventoryItemScroll;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141083db0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterOffensive {
class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141083dc0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterParalyze {
class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141083dd0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterReanimate {
class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141083de0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterRestore {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
class ActorValueInfo;
struct EffectSetting {
    uint8_t unk00[0xd8];
    ActorValueInfo* data_pPrimaryAV;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct EffectItem {
    uint8_t unk00[0x10];
    EffectSetting* pEffectSetting;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    EffectItem* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterRestore(ComputedFloatOwner* owner, CombatController* apCombatController)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->pEffectSetting->data_pPrimaryAV);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(apCombatController->pCombatBlackboard, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141083e30  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterScript {
class CombatInventoryItemScroll;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141083e40  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterStagger {
class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141083e50  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterSummon {
class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141083e60  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141083e70  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterWard {
class CombatInventoryItemScroll;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141083e80  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterArmor {
class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141083e90  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141083ea0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterChameleon {
class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141083eb0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterCloak {
class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141083ec0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterDisarm {
class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x141083ed0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141083ee0  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterLight {
class CombatInventoryItemStaff;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141083ef0  game/ai/combat/CombatInventoryItem.h:448
class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>* object)
{
}

// @f4 0x141083f00  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterParalyze {
class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x141083f10  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterReanimate {
class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141083f20  game/ai/combat/CombatInventoryItem.h:448
namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterRestore {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
class ActorValueInfo;
struct EffectSetting {
    uint8_t unk00[0xd8];
    ActorValueInfo* data_pPrimaryAV;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct EffectItem {
    uint8_t unk00[0x10];
    EffectSetting* pEffectSetting;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    EffectItem* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set_AITimer(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey to
// the event's target.
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterRestore(ComputedFloatOwner* owner, CombatController* apCombatController)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->pEffectSetting->data_pPrimaryAV);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set_AITimer(apCombatController->pCombatBlackboard, &MagicRestoreRestrictionTimerKey, &pair);
}
}   // namespace ns_CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141083f70  game/ai/combat/CombatInventoryItem.h:448
// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>,
// virtual function slot 15. Default no-op behavior.
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterScript()
{
}

// @f4 0x141083f80  game/ai/combat/CombatInventoryItem.h:448
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterStagger()
{
}

// @f4 0x141083f90  game/ai/combat/CombatInventoryItem.h:448
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterSummon()
{
}

// @f4 0x141083fa0  game/ai/combat/CombatInventoryItem.h:448
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect()
{
}

// @f4 0x141083fb0  game/ai/combat/CombatInventoryItem.h:448
// Does nothing (an empty override or callback).
void CombatInventoryItemMagicT_Unequip_CombatInventoryItemStaff_CombatMagicCasterWard()
{
}

// @f4 0x141083fc0  game/ai/combat/CombatMagicCaster.h:125
// Does nothing (an empty override or callback).
void CombatMagicCaster_Unequip()
{
}

// @f4 0x142ab94a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster

// @f4 0x142ab94d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMagicCaster()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab94e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster

// @f4 0x142ab94f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster

// @f4 0x142ab9500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster

// @f4 0x142ab9510  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster

// @f4 0x142ab9520  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster();

void init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster

// @f4 0x142ab9530  game/ai/combat/CombatMagicCaster.cpp:297
struct Setting;
class TESFileArray;
struct ActorValueInfo {
    void* dispatch;
    TESFileArray* sourceFiles;
    unsigned flags;
    unsigned formId;
};
extern ActorValueInfo** BSTSingletonImplicit_ActorValue_QInstance();

struct CombatMagicRule {
    unsigned kind;
    unsigned formId;
    bool inverted;
    bool enabled;
    float scale;
    Setting* minimumCastTime;
    void (*evaluate)();
    void (*begin)();
    void (*end)();
};
extern CombatMagicRule CombatMagicEffectDataArray[];
extern Setting fCombatMagicOffensiveMinCastTime;  // fCombatMagicOffensiveMinCastTime
extern void GetEffectMagnitudeStandard();
extern void GetEffectScoreStandard();
extern void CreateMagicItem_CombatMagicCasterOffensive();
extern void GetEffectScoreDamageStaminaMagicka();
extern Setting fCombatMagicDefaultMinCastTime;  // fCombatMagicDefaultMinCastTime
extern void CreateMagicItem_CombatMagicCasterStagger();
extern Setting fCombatMagicTargetEffectMinCastTime;  // fCombatMagicTargetEffectMinCastTime
extern void CreateMagicItem_CombatMagicCasterDisarm();
extern void CreateMagicItem_CombatMagicCasterTargetEffect();
extern void GetEffectMagnitudeCost();
extern void CreateMagicItem_CombatMagicCasterScript();
extern void GetEffectScoreScript();
extern Setting fCombatMagicParalyzeMinCastTime;  // fCombatMagicParalyzeMinCastTime
extern void CreateMagicItem_CombatMagicCasterParalyze();
extern void CreateMagicItem_CombatMagicCasterRestore();
extern Setting fCombatMagicWardMinCastTime;  // fCombatMagicWardMinCastTime
extern void CreateMagicItem_CombatMagicCasterWard();
extern Setting fCombatMagicSummonMinCastTime;  // fCombatMagicSummonMinCastTime
extern void CreateMagicItem_CombatMagicCasterSummon();
extern Setting fCombatMagicCloakMinCastTime;  // fCombatMagicCloakMinCastTime
extern void CreateMagicItem_CombatMagicCasterCloak();
extern Setting fCombatMagicLightMinCastTime;  // fCombatMagicLightMinCastTime
extern void CreateMagicItem_CombatMagicCasterLight();
extern Setting fCombatMagicInvisibilityMinCastTime;  // fCombatMagicInvisibilityMinCastTime
extern void CreateMagicItem_CombatMagicCasterInvisibility();
extern Setting fCombatMagicChameleonMinCastTime;  // fCombatMagicChameleonMinCastTime
extern void CreateMagicItem_CombatMagicCasterChameleon();
extern void CreateMagicItem_CombatMagicCasterBoundItem();
extern Setting fCombatMagicReanimateMinCastTime;  // fCombatMagicReanimateMinCastTime
extern Setting fCombatMagicArmorMinCastTime;  // fCombatMagicArmorMinCastTime
extern void CreateMagicItem_CombatMagicCasterArmor();
extern void CreateMagicItem_CombatMagicCasterReanimate();

void init_CombatMagicEffectDataArray() {
    CombatMagicEffectDataArray[0].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray[0].inverted = false;
    CombatMagicEffectDataArray[0].enabled = true;
    CombatMagicEffectDataArray[0].scale = 1.0f;
    CombatMagicEffectDataArray[0].minimumCastTime = &fCombatMagicOffensiveMinCastTime;
    CombatMagicEffectDataArray[0].evaluate = CreateMagicItem_CombatMagicCasterOffensive;
    CombatMagicEffectDataArray[0].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[0].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[1].kind = 0;
    CombatMagicEffectDataArray[1].formId = BSTSingletonImplicit_ActorValue_QInstance()[1]->formId;
    CombatMagicEffectDataArray[1].inverted = false;
    CombatMagicEffectDataArray[1].enabled = true;
    CombatMagicEffectDataArray[1].scale = 0.5f;
    CombatMagicEffectDataArray[1].minimumCastTime = &fCombatMagicOffensiveMinCastTime;
    CombatMagicEffectDataArray[1].evaluate = 0;
    CombatMagicEffectDataArray[1].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[1].end = GetEffectScoreDamageStaminaMagicka;

    CombatMagicEffectDataArray[2].kind = 0;
    CombatMagicEffectDataArray[2].formId = BSTSingletonImplicit_ActorValue_QInstance()[72]->formId;
    CombatMagicEffectDataArray[2].inverted = false;
    CombatMagicEffectDataArray[2].enabled = true;
    CombatMagicEffectDataArray[2].scale = 0.33f;
    CombatMagicEffectDataArray[2].minimumCastTime = &fCombatMagicOffensiveMinCastTime;
    CombatMagicEffectDataArray[2].evaluate = 0;
    CombatMagicEffectDataArray[2].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[2].end = GetEffectScoreDamageStaminaMagicka;

    CombatMagicEffectDataArray[3].kind = 0x21;
    CombatMagicEffectDataArray[3].formId = 0;
    CombatMagicEffectDataArray[3].inverted = false;
    CombatMagicEffectDataArray[3].enabled = true;
    CombatMagicEffectDataArray[3].scale = 1e+01f;
    CombatMagicEffectDataArray[3].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[3].evaluate = CreateMagicItem_CombatMagicCasterStagger;
    CombatMagicEffectDataArray[3].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[3].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[4].kind = 0x21;
    CombatMagicEffectDataArray[4].formId = 0;
    CombatMagicEffectDataArray[4].inverted = true;
    CombatMagicEffectDataArray[4].enabled = true;
    CombatMagicEffectDataArray[4].scale = 1e+01f;
    CombatMagicEffectDataArray[4].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[4].evaluate = CreateMagicItem_CombatMagicCasterStagger;
    CombatMagicEffectDataArray[4].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[4].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[5].kind = 9;
    CombatMagicEffectDataArray[5].formId = 0;
    CombatMagicEffectDataArray[5].inverted = false;
    CombatMagicEffectDataArray[5].enabled = true;
    CombatMagicEffectDataArray[5].scale = 1e+01f;
    CombatMagicEffectDataArray[5].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[5].evaluate = CreateMagicItem_CombatMagicCasterDisarm;
    CombatMagicEffectDataArray[5].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[5].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[6].kind = 0xa;
    CombatMagicEffectDataArray[6].formId = 0;
    CombatMagicEffectDataArray[6].inverted = false;
    CombatMagicEffectDataArray[6].enabled = true;
    CombatMagicEffectDataArray[6].scale = 1e+01f;
    CombatMagicEffectDataArray[6].minimumCastTime = &fCombatMagicTargetEffectMinCastTime;
    CombatMagicEffectDataArray[6].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray[6].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[6].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[7].kind = 0x2a;
    CombatMagicEffectDataArray[7].formId = BSTSingletonImplicit_ActorValue_QInstance()[19]->formId;
    CombatMagicEffectDataArray[7].inverted = false;
    CombatMagicEffectDataArray[7].enabled = true;
    CombatMagicEffectDataArray[7].scale = 5.0f;
    CombatMagicEffectDataArray[7].minimumCastTime = &fCombatMagicTargetEffectMinCastTime;
    CombatMagicEffectDataArray[7].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray[7].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[7].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[8].kind = 0x18;
    CombatMagicEffectDataArray[8].formId = BSTSingletonImplicit_ActorValue_QInstance()[19]->formId;
    CombatMagicEffectDataArray[8].inverted = false;
    CombatMagicEffectDataArray[8].enabled = true;
    CombatMagicEffectDataArray[8].scale = 3.0f;
    CombatMagicEffectDataArray[8].minimumCastTime = &fCombatMagicTargetEffectMinCastTime;
    CombatMagicEffectDataArray[8].evaluate = CreateMagicItem_CombatMagicCasterTargetEffect;
    CombatMagicEffectDataArray[8].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[8].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[9].kind = 0x15;
    CombatMagicEffectDataArray[9].formId = BSTSingletonImplicit_ActorValue_QInstance()[100]->formId;
    CombatMagicEffectDataArray[9].inverted = false;
    CombatMagicEffectDataArray[9].enabled = true;
    CombatMagicEffectDataArray[9].scale = 2e+01f;
    CombatMagicEffectDataArray[9].minimumCastTime = &fCombatMagicParalyzeMinCastTime;
    CombatMagicEffectDataArray[9].evaluate = CreateMagicItem_CombatMagicCasterParalyze;
    CombatMagicEffectDataArray[9].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[9].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[10].kind = 1;
    CombatMagicEffectDataArray[10].formId = 0;
    CombatMagicEffectDataArray[10].inverted = false;
    CombatMagicEffectDataArray[10].enabled = true;
    CombatMagicEffectDataArray[10].scale = 1.0f;
    CombatMagicEffectDataArray[10].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[10].evaluate = CreateMagicItem_CombatMagicCasterScript;
    CombatMagicEffectDataArray[10].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[10].end = GetEffectScoreScript;

    CombatMagicEffectDataArray[11].kind = 0;
    CombatMagicEffectDataArray[11].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray[11].inverted = true;
    CombatMagicEffectDataArray[11].enabled = false;
    CombatMagicEffectDataArray[11].scale = 1.0f;
    CombatMagicEffectDataArray[11].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[11].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray[11].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[11].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[12].kind = 0;
    CombatMagicEffectDataArray[12].formId = BSTSingletonImplicit_ActorValue_QInstance()[1]->formId;
    CombatMagicEffectDataArray[12].inverted = true;
    CombatMagicEffectDataArray[12].enabled = false;
    CombatMagicEffectDataArray[12].scale = 0.33f;
    CombatMagicEffectDataArray[12].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[12].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray[12].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[12].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[13].kind = 0;
    CombatMagicEffectDataArray[13].formId = BSTSingletonImplicit_ActorValue_QInstance()[72]->formId;
    CombatMagicEffectDataArray[13].inverted = true;
    CombatMagicEffectDataArray[13].enabled = false;
    CombatMagicEffectDataArray[13].scale = 0.1f;
    CombatMagicEffectDataArray[13].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[13].evaluate = 0;
    CombatMagicEffectDataArray[13].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[13].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[14].kind = 0;
    CombatMagicEffectDataArray[14].formId = BSTSingletonImplicit_ActorValue_QInstance()[78]->formId;
    CombatMagicEffectDataArray[14].inverted = true;
    CombatMagicEffectDataArray[14].enabled = false;
    CombatMagicEffectDataArray[14].scale = 1.0f;
    CombatMagicEffectDataArray[14].minimumCastTime = &fCombatMagicWardMinCastTime;
    CombatMagicEffectDataArray[14].evaluate = CreateMagicItem_CombatMagicCasterWard;
    CombatMagicEffectDataArray[14].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[14].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[15].kind = 0x1f;
    CombatMagicEffectDataArray[15].formId = BSTSingletonImplicit_ActorValue_QInstance()[27]->formId;
    CombatMagicEffectDataArray[15].inverted = true;
    CombatMagicEffectDataArray[15].enabled = false;
    CombatMagicEffectDataArray[15].scale = 1.0f;
    CombatMagicEffectDataArray[15].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[15].evaluate = CreateMagicItem_CombatMagicCasterRestore;
    CombatMagicEffectDataArray[15].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[15].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[16].kind = 0x12;
    CombatMagicEffectDataArray[16].formId = 0;
    CombatMagicEffectDataArray[16].inverted = true;
    CombatMagicEffectDataArray[16].enabled = false;
    CombatMagicEffectDataArray[16].scale = 1.0f;
    CombatMagicEffectDataArray[16].minimumCastTime = &fCombatMagicSummonMinCastTime;
    CombatMagicEffectDataArray[16].evaluate = CreateMagicItem_CombatMagicCasterSummon;
    CombatMagicEffectDataArray[16].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[16].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[17].kind = 0x12;
    CombatMagicEffectDataArray[17].formId = 0;
    CombatMagicEffectDataArray[17].inverted = false;
    CombatMagicEffectDataArray[17].enabled = false;
    CombatMagicEffectDataArray[17].scale = 1.0f;
    CombatMagicEffectDataArray[17].minimumCastTime = &fCombatMagicSummonMinCastTime;
    CombatMagicEffectDataArray[17].evaluate = CreateMagicItem_CombatMagicCasterSummon;
    CombatMagicEffectDataArray[17].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[17].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[18].kind = 0x23;
    CombatMagicEffectDataArray[18].formId = 0;
    CombatMagicEffectDataArray[18].inverted = true;
    CombatMagicEffectDataArray[18].enabled = false;
    CombatMagicEffectDataArray[18].scale = 1.0f;
    CombatMagicEffectDataArray[18].minimumCastTime = &fCombatMagicCloakMinCastTime;
    CombatMagicEffectDataArray[18].evaluate = CreateMagicItem_CombatMagicCasterCloak;
    CombatMagicEffectDataArray[18].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[18].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[19].kind = 0xc;
    CombatMagicEffectDataArray[19].formId = 0;
    CombatMagicEffectDataArray[19].inverted = true;
    CombatMagicEffectDataArray[19].enabled = false;
    CombatMagicEffectDataArray[19].scale = 1.0f;
    CombatMagicEffectDataArray[19].minimumCastTime = &fCombatMagicLightMinCastTime;
    CombatMagicEffectDataArray[19].evaluate = CreateMagicItem_CombatMagicCasterLight;
    CombatMagicEffectDataArray[19].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[19].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[20].kind = 0xb;
    CombatMagicEffectDataArray[20].formId = BSTSingletonImplicit_ActorValue_QInstance()[33]->formId;
    CombatMagicEffectDataArray[20].inverted = true;
    CombatMagicEffectDataArray[20].enabled = false;
    CombatMagicEffectDataArray[20].scale = 1.0f;
    CombatMagicEffectDataArray[20].minimumCastTime = &fCombatMagicInvisibilityMinCastTime;
    CombatMagicEffectDataArray[20].evaluate = CreateMagicItem_CombatMagicCasterInvisibility;
    CombatMagicEffectDataArray[20].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[20].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[21].kind = 0x31;
    CombatMagicEffectDataArray[21].formId = BSTSingletonImplicit_ActorValue_QInstance()[33]->formId;
    CombatMagicEffectDataArray[21].inverted = true;
    CombatMagicEffectDataArray[21].enabled = false;
    CombatMagicEffectDataArray[21].scale = 1.0f;
    CombatMagicEffectDataArray[21].minimumCastTime = &fCombatMagicChameleonMinCastTime;
    CombatMagicEffectDataArray[21].evaluate = CreateMagicItem_CombatMagicCasterChameleon;
    CombatMagicEffectDataArray[21].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[21].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[22].kind = 0x11;
    CombatMagicEffectDataArray[22].formId = 0;
    CombatMagicEffectDataArray[22].inverted = true;
    CombatMagicEffectDataArray[22].enabled = false;
    CombatMagicEffectDataArray[22].scale = 1.0f;
    CombatMagicEffectDataArray[22].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[22].evaluate = CreateMagicItem_CombatMagicCasterBoundItem;
    CombatMagicEffectDataArray[22].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[22].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[23].kind = 0;
    CombatMagicEffectDataArray[23].formId = BSTSingletonImplicit_ActorValue_QInstance()[21]->formId;
    CombatMagicEffectDataArray[23].inverted = true;
    CombatMagicEffectDataArray[23].enabled = false;
    CombatMagicEffectDataArray[23].scale = 1.0f;
    CombatMagicEffectDataArray[23].minimumCastTime = &fCombatMagicArmorMinCastTime;
    CombatMagicEffectDataArray[23].evaluate = CreateMagicItem_CombatMagicCasterArmor;
    CombatMagicEffectDataArray[23].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[23].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[24].kind = 0x16;
    CombatMagicEffectDataArray[24].formId = 0;
    CombatMagicEffectDataArray[24].inverted = false;
    CombatMagicEffectDataArray[24].enabled = false;
    CombatMagicEffectDataArray[24].scale = 1e+01f;
    CombatMagicEffectDataArray[24].minimumCastTime = &fCombatMagicReanimateMinCastTime;
    CombatMagicEffectDataArray[24].evaluate = CreateMagicItem_CombatMagicCasterReanimate;
    CombatMagicEffectDataArray[24].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[24].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[25].kind = 0x2f;
    CombatMagicEffectDataArray[25].formId = 0;
    CombatMagicEffectDataArray[25].inverted = true;
    CombatMagicEffectDataArray[25].enabled = false;
    CombatMagicEffectDataArray[25].scale = 1e+01f;
    CombatMagicEffectDataArray[25].minimumCastTime = &fCombatMagicReanimateMinCastTime;
    CombatMagicEffectDataArray[25].evaluate = CreateMagicItem_CombatMagicCasterReanimate;
    CombatMagicEffectDataArray[25].begin = GetEffectMagnitudeStandard;
    CombatMagicEffectDataArray[25].end = GetEffectScoreStandard;

    CombatMagicEffectDataArray[26].kind = 1;
    CombatMagicEffectDataArray[26].formId = 0;
    CombatMagicEffectDataArray[26].inverted = true;
    CombatMagicEffectDataArray[26].enabled = false;
    CombatMagicEffectDataArray[26].scale = 1.0f;
    CombatMagicEffectDataArray[26].minimumCastTime = &fCombatMagicDefaultMinCastTime;
    CombatMagicEffectDataArray[26].evaluate = CreateMagicItem_CombatMagicCasterScript;
    CombatMagicEffectDataArray[26].begin = GetEffectMagnitudeCost;
    CombatMagicEffectDataArray[26].end = GetEffectScoreScript;

}

// @f4 0x142ab9d80  bscore/bscoremath.h:53
namespace ns_init_DEG_120_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_120_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_120_CombatMagicCaster()
{
    DEG_120_CombatMagicCaster = DEG_1_CombatMagicCaster * 120.0f;
}
}   // namespace ns_init_DEG_120_CombatMagicCaster

// @f4 0x142ab9da0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_15_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_15_CombatMagicCaster()
{
    DEG_15_CombatMagicCaster = DEG_1_CombatMagicCaster * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatMagicCaster

// @f4 0x142ab9dc0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatMagicCaster {
extern float DEG_TO_RAD_CombatMagicCaster;
extern float DEG_1_CombatMagicCaster;

void init_DEG_1_CombatMagicCaster()
{
    DEG_1_CombatMagicCaster = DEG_TO_RAD_CombatMagicCaster;
}
}   // namespace ns_init_DEG_1_CombatMagicCaster

// @f4 0x142ab9de0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float DEG_90_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_DEG_90_CombatMagicCaster()
{
    DEG_90_CombatMagicCaster = DEG_1_CombatMagicCaster * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatMagicCaster

// @f4 0x142ab9e00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatMagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatMagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatMagicCaster, 0);
}

// @f4 0x142ab9e10  game/ai/combat/CombatMagicCaster.cpp:1471
namespace ns_init_MagicDisarmRestrictionTimerKey {
extern char str_MagicDisarmRestrictionTimer;

extern KeyObject MagicDisarmRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicDisarmRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicDisarmRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicDisarmRestrictionTimerKey, &str_MagicDisarmRestrictionTimer);
    MagicDisarmRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicDisarmRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicDisarmRestrictionTimerKey);
}

}   // namespace ns_init_MagicDisarmRestrictionTimerKey

// @f4 0x142ab9e90  game/ai/combat/CombatMagicCaster.cpp:2180
namespace ns_init_MagicParalyzeRestrictionTimerKey {
extern char str_MagicParalyzeRestrictionTimer;

extern KeyObject MagicParalyzeRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicParalyzeRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicParalyzeRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicParalyzeRestrictionTimerKey, &str_MagicParalyzeRestrictionTimer);
    MagicParalyzeRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicParalyzeRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicParalyzeRestrictionTimerKey);
}

}   // namespace ns_init_MagicParalyzeRestrictionTimerKey

// @f4 0x142ab9f10  game/ai/combat/CombatMagicCaster.cpp:1979
namespace ns_init_MagicReanimateRestrictionTimerKey {
extern char str_MagicReanimateRestrictionTimer;

extern KeyObject MagicReanimateRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicReanimateRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicReanimateRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicReanimateRestrictionTimerKey, &str_MagicReanimateRestrictionTimer);
    MagicReanimateRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicReanimateRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicReanimateRestrictionTimerKey);
}

}   // namespace ns_init_MagicReanimateRestrictionTimerKey

// @f4 0x142ab9f90  game/ai/combat/CombatMagicCaster.cpp:1137
namespace ns_init_MagicRestoreRestrictionTimerKey {
extern char str_MagicRestoreRestrictionTimer;

extern KeyObject MagicRestoreRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicRestoreRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicRestoreRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicRestoreRestrictionTimerKey, &str_MagicRestoreRestrictionTimer);
    MagicRestoreRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicRestoreRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicRestoreRestrictionTimerKey);
}

}   // namespace ns_init_MagicRestoreRestrictionTimerKey

// @f4 0x142aba010  game/ai/combat/CombatMagicCaster.cpp:2247
namespace ns_init_MagicScriptRestrictionTimerKey {
extern char str_MagicScriptRestrictionTimer;

extern KeyObject MagicScriptRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicScriptRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicScriptRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicScriptRestrictionTimerKey, &str_MagicScriptRestrictionTimer);
    MagicScriptRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicScriptRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicScriptRestrictionTimerKey);
}
}   // namespace ns_init_MagicScriptRestrictionTimerKey

// @f4 0x142aba090  game/ai/combat/CombatMagicCaster.cpp:1403
namespace ns_init_MagicStaggerRestrictionTimerKey {
extern char str_MagicStaggerRestrictionTimer;

extern KeyObject MagicStaggerRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicStaggerRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicStaggerRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicStaggerRestrictionTimerKey, &str_MagicStaggerRestrictionTimer);
    MagicStaggerRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicStaggerRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicStaggerRestrictionTimerKey);
}
}   // namespace ns_init_MagicStaggerRestrictionTimerKey

// @f4 0x142aba110  game/ai/combat/CombatMagicCaster.cpp:1330
namespace ns_init_MagicSummonRestrictionTimerKey {
extern char str_MagicSummonRestrictionTimer;

extern KeyObject MagicSummonRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_MagicSummonRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicSummonRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicSummonRestrictionTimerKey, &str_MagicSummonRestrictionTimer);
    MagicSummonRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &MagicSummonRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_MagicSummonRestrictionTimerKey);
}
}   // namespace ns_init_MagicSummonRestrictionTimerKey

// @f4 0x142aba190  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster {
extern float fHk2BSScaleSC_CombatMagicCaster;
extern float fBS2HkScaleSC_CombatMagicCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster()
{
    fBS2HkScaleSC_CombatMagicCaster = 1.0f / fHk2BSScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMagicCaster

// @f4 0x142aba1b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster {
extern float DEG_15_CombatMagicCaster;
extern float fMaxAngleToConsiderForwardC_CombatMagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster()
{
    fMaxAngleToConsiderForwardC_CombatMagicCaster = DEG_15_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMagicCaster

// @f4 0x142aba1d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster {
extern float DEG_15_CombatMagicCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster = DEG_15_CombatMagicCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatMagicCaster

// @f4 0x142aba1f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float fSmallAngleS_CombatMagicCaster;

void init_Movement_Constants_fSmallAngleS_CombatMagicCaster()
{
    fSmallAngleS_CombatMagicCaster = DEG_1_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatMagicCaster

// @f4 0x142aba210  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster {
extern float DEG_1_CombatMagicCaster;
extern float fSmallAngleSpeedS_CombatMagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster()
{
    fSmallAngleSpeedS_CombatMagicCaster = DEG_1_CombatMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMagicCaster

// @f4 0x142aba230  game/ai/combat/CombatMagicCaster.cpp:111
namespace ns_init_registerCombatMagicCasterArmor {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterArmor;
void AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterArmor();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterArmor()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(&registerCombatMagicCasterArmor);
    return atexit_atonexit(atexit_registerCombatMagicCasterArmor);
}
}   // namespace ns_init_registerCombatMagicCasterArmor

// @f4 0x142aba250  game/ai/combat/CombatMagicCaster.cpp:110
namespace ns_init_registerCombatMagicCasterBoundItem {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterBoundItem;
void AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterBoundItem();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterBoundItem()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(&registerCombatMagicCasterBoundItem);
    return atexit_atonexit(atexit_registerCombatMagicCasterBoundItem);
}
}   // namespace ns_init_registerCombatMagicCasterBoundItem

// @f4 0x142aba270  game/ai/combat/CombatMagicCaster.cpp:109
namespace ns_init_registerCombatMagicCasterChameleon {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterChameleon;
void AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterChameleon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterChameleon()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(&registerCombatMagicCasterChameleon);
    return atexit_atonexit(atexit_registerCombatMagicCasterChameleon);
}
}   // namespace ns_init_registerCombatMagicCasterChameleon

// @f4 0x142aba290  game/ai/combat/CombatMagicCaster.cpp:106
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterCloak;
void AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterCloak();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterCloak()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(&registerCombatMagicCasterCloak);
    return atexit_atonexit(atexit_registerCombatMagicCasterCloak);
}

// @f4 0x142aba2b0  game/ai/combat/CombatMagicCaster.cpp:105
namespace ns_init_registerCombatMagicCasterDisarm {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterDisarm;
void AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterDisarm();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterDisarm()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(&registerCombatMagicCasterDisarm);
    return atexit_atonexit(atexit_registerCombatMagicCasterDisarm);
}
}   // namespace ns_init_registerCombatMagicCasterDisarm

// @f4 0x142aba2d0  game/ai/combat/CombatMagicCaster.cpp:108
namespace ns_init_registerCombatMagicCasterInvisibility {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterInvisibility;
void AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterInvisibility();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterInvisibility()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(&registerCombatMagicCasterInvisibility);
    return atexit_atonexit(atexit_registerCombatMagicCasterInvisibility);
}
}   // namespace ns_init_registerCombatMagicCasterInvisibility

// @f4 0x142aba2f0  game/ai/combat/CombatMagicCaster.cpp:107
namespace ns_init_registerCombatMagicCasterLight {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterLight;
void AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterLight();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterLight()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(&registerCombatMagicCasterLight);
    return atexit_atonexit(atexit_registerCombatMagicCasterLight);
}
}   // namespace ns_init_registerCombatMagicCasterLight

// @f4 0x142aba310  game/ai/combat/CombatMagicCaster.cpp:100
namespace ns_init_registerCombatMagicCasterOffensive {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterOffensive;
void AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterOffensive();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterOffensive()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(&registerCombatMagicCasterOffensive);
    return atexit_atonexit(atexit_registerCombatMagicCasterOffensive);
}
}   // namespace ns_init_registerCombatMagicCasterOffensive

// @f4 0x142aba330  game/ai/combat/CombatMagicCaster.cpp:114
namespace ns_init_registerCombatMagicCasterParalyze {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterParalyze;
void AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterParalyze();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterParalyze()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(&registerCombatMagicCasterParalyze);
    return atexit_atonexit(atexit_registerCombatMagicCasterParalyze);
}
}   // namespace ns_init_registerCombatMagicCasterParalyze

// @f4 0x142aba350  game/ai/combat/CombatMagicCaster.cpp:113
namespace ns_init_registerCombatMagicCasterReanimate {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterReanimate;
void AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterReanimate();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterReanimate()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(&registerCombatMagicCasterReanimate);
    return atexit_atonexit(atexit_registerCombatMagicCasterReanimate);
}
}   // namespace ns_init_registerCombatMagicCasterReanimate

// @f4 0x142aba370  game/ai/combat/CombatMagicCaster.cpp:102
namespace ns_init_registerCombatMagicCasterRestore {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterRestore;
void AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterRestore();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterRestore()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(&registerCombatMagicCasterRestore);
    return atexit_atonexit(atexit_registerCombatMagicCasterRestore);
}
}   // namespace ns_init_registerCombatMagicCasterRestore

// @f4 0x142aba390  game/ai/combat/CombatMagicCaster.cpp:115
namespace ns_init_registerCombatMagicCasterScript {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterScript;
void AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterScript();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterScript()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(&registerCombatMagicCasterScript);
    return atexit_atonexit(atexit_registerCombatMagicCasterScript);
}
}   // namespace ns_init_registerCombatMagicCasterScript

// @f4 0x142aba3b0  game/ai/combat/CombatMagicCaster.cpp:104
namespace ns_init_registerCombatMagicCasterStagger {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterStagger;
void AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterStagger();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterStagger()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(&registerCombatMagicCasterStagger);
    return atexit_atonexit(atexit_registerCombatMagicCasterStagger);
}
}   // namespace ns_init_registerCombatMagicCasterStagger

// @f4 0x142aba3d0  game/ai/combat/CombatMagicCaster.cpp:103
namespace ns_init_registerCombatMagicCasterSummon {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterSummon;
void AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterSummon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterSummon()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(&registerCombatMagicCasterSummon);
    return atexit_atonexit(atexit_registerCombatMagicCasterSummon);
}
}   // namespace ns_init_registerCombatMagicCasterSummon

// @f4 0x142aba3f0  game/ai/combat/CombatMagicCaster.cpp:112
namespace ns_init_registerCombatMagicCasterTargetEffect {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterTargetEffect;
void AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterTargetEffect();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterTargetEffect()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(&registerCombatMagicCasterTargetEffect);
    return atexit_atonexit(atexit_registerCombatMagicCasterTargetEffect);
}
}   // namespace ns_init_registerCombatMagicCasterTargetEffect

// @f4 0x142aba410  game/ai/combat/CombatMagicCaster.cpp:101
namespace ns_init_registerCombatMagicCasterWard {
struct GlobalObject;
extern GlobalObject registerCombatMagicCasterWard;
void AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(GlobalObject* object);
void atexit_registerCombatMagicCasterWard();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterWard()
{
    AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(&registerCombatMagicCasterWard);
    return atexit_atonexit(atexit_registerCombatMagicCasterWard);
}
}   // namespace ns_init_registerCombatMagicCasterWard

// @f4 0x142aba430  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster {
extern float fBS2HkScaleSC_CombatMagicCaster;
extern float vBS2HkScaleSC_CombatMagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_CombatMagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_CombatMagicCaster;

void init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster()
{
	vBS2HkScaleSC_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
	vBS2HkScaleSC_m128_f32_1_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
	vBS2HkScaleSC_m128_f32_2_CombatMagicCaster = fBS2HkScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMagicCaster

// @f4 0x142aba460  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster {
extern float fHk2BSScaleSC_CombatMagicCaster;
extern float vHk2BSScaleSC_CombatMagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_CombatMagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_CombatMagicCaster;

void init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster()
{
	vHk2BSScaleSC_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
	vHk2BSScaleSC_m128_f32_1_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
	vHk2BSScaleSC_m128_f32_2_CombatMagicCaster = fHk2BSScaleSC_CombatMagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMagicCaster

// @f4 0x142bea6d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster {
// A reference-counted object whose low 10 count bits hold the references.
struct NiRefObject {
    virtual void Unused0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct HandleEntry142be {
    NiRefObject* object;
    uint64_t handleBits;
};

extern HandleEntry142be BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// src: reasoned name (exit-time destructor releasing every object of a 0x200000-entry handle array)
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster()
{
    int i = 0x1fffff;
    HandleEntry142be* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; i >= 0; --i) {
        --entry;
        NiRefObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMagicCaster

// @f4 0x142bea730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMagicCaster

// @f4 0x142bea740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMagicCaster()
{
}

// @f4 0x142bea750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatMagicCaster

// @f4 0x142bea760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMagicCaster

// @f4 0x142bea770
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatMagicCaster;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_CombatMagicCaster); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatMagicCaster

// @f4 0x142bea780
namespace ns_atexit_MagicDisarmRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicDisarmRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicDisarmRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicDisarmRestrictionTimerKey); }
}   // namespace ns_atexit_MagicDisarmRestrictionTimerKey

// @f4 0x142bea790
namespace ns_atexit_MagicParalyzeRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicParalyzeRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicParalyzeRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicParalyzeRestrictionTimerKey); }
}   // namespace ns_atexit_MagicParalyzeRestrictionTimerKey

// @f4 0x142bea7a0
namespace ns_atexit_MagicReanimateRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicReanimateRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicReanimateRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicReanimateRestrictionTimerKey); }
}   // namespace ns_atexit_MagicReanimateRestrictionTimerKey

// @f4 0x142bea7b0
namespace ns_atexit_MagicRestoreRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicRestoreRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicRestoreRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicRestoreRestrictionTimerKey); }
}   // namespace ns_atexit_MagicRestoreRestrictionTimerKey

// @f4 0x142bea7c0
namespace ns_atexit_MagicScriptRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicScriptRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicScriptRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicScriptRestrictionTimerKey); }
}   // namespace ns_atexit_MagicScriptRestrictionTimerKey

// @f4 0x142bea7d0
namespace ns_atexit_MagicStaggerRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicStaggerRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicStaggerRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicStaggerRestrictionTimerKey); }
}   // namespace ns_atexit_MagicStaggerRestrictionTimerKey

// @f4 0x142bea7e0
namespace ns_atexit_MagicSummonRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicSummonRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MagicSummonRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicSummonRestrictionTimerKey); }
}   // namespace ns_atexit_MagicSummonRestrictionTimerKey

// @f4 0x142bea7f0
namespace ns_atexit_registerCombatMagicCasterArmor {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
};
extern CreatorRegistrations registerCombatMagicCasterArmor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatMagicCasterArmor()
{
    registerCombatMagicCasterArmor.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatMagicCasterArmor

// @f4 0x142bea820
namespace ns_atexit_registerCombatMagicCasterBoundItem {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterBoundItem;
extern void* registerCombatMagicCasterBoundItem_at_8;
extern void* registerCombatMagicCasterBoundItem_at_10;
extern void* registerCombatMagicCasterBoundItem_at_18;
extern void* registerCombatMagicCasterBoundItem_at_20;

void* atexit_registerCombatMagicCasterBoundItem()
{
    registerCombatMagicCasterBoundItem_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterBoundItem = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterBoundItem

// @f4 0x142bea850
namespace ns_atexit_registerCombatMagicCasterChameleon {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterChameleon;
extern void* registerCombatMagicCasterChameleon_at_8;
extern void* registerCombatMagicCasterChameleon_at_10;
extern void* registerCombatMagicCasterChameleon_at_18;
extern void* registerCombatMagicCasterChameleon_at_20;

void* atexit_registerCombatMagicCasterChameleon()
{
    registerCombatMagicCasterChameleon_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterChameleon = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterChameleon

// @f4 0x142bea880
namespace ns_atexit_registerCombatMagicCasterCloak {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterCloak;
extern void* registerCombatMagicCasterCloak_at_8;
extern void* registerCombatMagicCasterCloak_at_10;
extern void* registerCombatMagicCasterCloak_at_18;
extern void* registerCombatMagicCasterCloak_at_20;

void* atexit_registerCombatMagicCasterCloak()
{
    registerCombatMagicCasterCloak_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterCloak = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterCloak

// @f4 0x142bea8b0
namespace ns_atexit_registerCombatMagicCasterDisarm {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterDisarm;
extern void* registerCombatMagicCasterDisarm_at_8;
extern void* registerCombatMagicCasterDisarm_at_10;
extern void* registerCombatMagicCasterDisarm_at_18;
extern void* registerCombatMagicCasterDisarm_at_20;

void* atexit_registerCombatMagicCasterDisarm()
{
    registerCombatMagicCasterDisarm_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterDisarm = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterDisarm

// @f4 0x142bea8e0
namespace ns_atexit_registerCombatMagicCasterInvisibility {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterInvisibility;
extern void* registerCombatMagicCasterInvisibility_at_8;
extern void* registerCombatMagicCasterInvisibility_at_10;
extern void* registerCombatMagicCasterInvisibility_at_18;
extern void* registerCombatMagicCasterInvisibility_at_20;

void* atexit_registerCombatMagicCasterInvisibility()
{
    registerCombatMagicCasterInvisibility_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterInvisibility = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterInvisibility

// @f4 0x142bea910
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterLight;
extern void* registerCombatMagicCasterLight_at_8;
extern void* registerCombatMagicCasterLight_at_10;
extern void* registerCombatMagicCasterLight_at_18;
extern void* registerCombatMagicCasterLight_at_20;

void* atexit_registerCombatMagicCasterLight()
{
    registerCombatMagicCasterLight_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterLight = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}

// @f4 0x142bea940
namespace ns_atexit_registerCombatMagicCasterOffensive {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterOffensive;
extern void* registerCombatMagicCasterOffensive_at_8;
extern void* registerCombatMagicCasterOffensive_at_10;
extern void* registerCombatMagicCasterOffensive_at_18;
extern void* registerCombatMagicCasterOffensive_at_20;

void* atexit_registerCombatMagicCasterOffensive()
{
    registerCombatMagicCasterOffensive_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterOffensive = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterOffensive

// @f4 0x142bea970
namespace ns_atexit_registerCombatMagicCasterParalyze {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterParalyze;
extern void* registerCombatMagicCasterParalyze_at_8;
extern void* registerCombatMagicCasterParalyze_at_10;
extern void* registerCombatMagicCasterParalyze_at_18;
extern void* registerCombatMagicCasterParalyze_at_20;

void* atexit_registerCombatMagicCasterParalyze()
{
    registerCombatMagicCasterParalyze_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterParalyze = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterParalyze

// @f4 0x142bea9a0
namespace ns_atexit_registerCombatMagicCasterReanimate {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterReanimate;
extern void* registerCombatMagicCasterReanimate_at_8;
extern void* registerCombatMagicCasterReanimate_at_10;
extern void* registerCombatMagicCasterReanimate_at_18;
extern void* registerCombatMagicCasterReanimate_at_20;

void* atexit_registerCombatMagicCasterReanimate()
{
    registerCombatMagicCasterReanimate_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterReanimate = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterReanimate

// @f4 0x142bea9d0
namespace ns_atexit_registerCombatMagicCasterRestore {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterRestore;
extern void* registerCombatMagicCasterRestore_at_8;
extern void* registerCombatMagicCasterRestore_at_10;
extern void* registerCombatMagicCasterRestore_at_18;
extern void* registerCombatMagicCasterRestore_at_20;

void* atexit_registerCombatMagicCasterRestore()
{
    registerCombatMagicCasterRestore_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterRestore = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterRestore

// @f4 0x142beaa00
namespace ns_atexit_registerCombatMagicCasterScript {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterScript;
extern void* registerCombatMagicCasterScript_at_8;
extern void* registerCombatMagicCasterScript_at_10;
extern void* registerCombatMagicCasterScript_at_18;
extern void* registerCombatMagicCasterScript_at_20;

void* atexit_registerCombatMagicCasterScript()
{
    registerCombatMagicCasterScript_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterScript = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterScript

// @f4 0x142beaa30
namespace ns_atexit_registerCombatMagicCasterStagger {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterStagger;
extern void* registerCombatMagicCasterStagger_at_8;
extern void* registerCombatMagicCasterStagger_at_10;
extern void* registerCombatMagicCasterStagger_at_18;
extern void* registerCombatMagicCasterStagger_at_20;

void* atexit_registerCombatMagicCasterStagger()
{
    registerCombatMagicCasterStagger_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterStagger = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterStagger

// @f4 0x142beaa60
namespace ns_atexit_registerCombatMagicCasterSummon {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterSummon;
extern void* registerCombatMagicCasterSummon_at_8;
extern void* registerCombatMagicCasterSummon_at_10;
extern void* registerCombatMagicCasterSummon_at_18;
extern void* registerCombatMagicCasterSummon_at_20;

void* atexit_registerCombatMagicCasterSummon()
{
    registerCombatMagicCasterSummon_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterSummon = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterSummon

// @f4 0x142beaa90
namespace ns_atexit_registerCombatMagicCasterTargetEffect {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterTargetEffect;
extern void* registerCombatMagicCasterTargetEffect_at_8;
extern void* registerCombatMagicCasterTargetEffect_at_10;
extern void* registerCombatMagicCasterTargetEffect_at_18;
extern void* registerCombatMagicCasterTargetEffect_at_20;

void* atexit_registerCombatMagicCasterTargetEffect()
{
    registerCombatMagicCasterTargetEffect_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterTargetEffect = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterTargetEffect

// @f4 0x142beaac0
namespace ns_atexit_registerCombatMagicCasterWard {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatMagicCasterWard;
extern void* registerCombatMagicCasterWard_at_8;
extern void* registerCombatMagicCasterWard_at_10;
extern void* registerCombatMagicCasterWard_at_18;
extern void* registerCombatMagicCasterWard_at_20;

void* atexit_registerCombatMagicCasterWard()
{
    registerCombatMagicCasterWard_at_20 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatMagicCasterWard = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMagicCasterWard
