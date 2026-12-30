// Functions of shared/magic/IngredientItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <type_traits>
#include <string.h>
#include <stddef.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "fields/IngredientItem.h"
#include "fields/MagicItem.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESIcon.h"
#include "types/TESWeightForm.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"

// @f4 0x140074fe0  bsmain/Setting.h:704
namespace ns_IngredientItem_lambda_b4f61d57_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Add() = 0;
    virtual void Remove() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstFormStatus(ObjectStatusAccumulator* context, const void* key, const void* apSetting)
{
    (void)key;
    if (apSetting)
        *context->result &= context->processor->ProcessFirst(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_IngredientItem_lambda_b4f61d57_operator_call

// @f4 0x140075040  bsmain/Setting.h:728
namespace ns_IngredientItem_lambda_8070c6ed_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Add() = 0;
    virtual void Remove() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondFormStatus(ObjectStatusAccumulator* context, const void* key, const void* apSetting)
{
    (void)key;
    if (apSetting)
        *context->result &= context->processor->ProcessSecond(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_IngredientItem_lambda_8070c6ed_operator_call

// @f4 0x140075080  shared/magic/IngredientItem.cpp:61
#pragma push_macro("INGREDIENT_BASES")
namespace ns_IngredientItem_ctor {
// addr: 0x140075080
// src: reasoned name -- IngredientItem constructor

extern "C" {
void MagicItem_ctor(void*);
void BGSModelMaterialSwap_ctor(void*);
void TESIcon_ctor(void*);
void TESWeightForm_ctor(void*);
void BGSEquipType_ctor(void*);
void BGSDestructibleObjectForm_ctor(void*);
void BGSPickupPutdownSounds_ctor(void*);
void TESValueForm_ctor(void*);
void MagicItem_InitializeData(void*);
}

struct __declspec(novtable) TESBoundObject {
    virtual void mf();
    char pad0[0x12];
    uint8_t formType;
    char pad1[0x4d];
    TESBoundObject() { MagicItem_ctor(this); }
};

struct __declspec(novtable) TESFullName { virtual void f1(); char pad[8]; };
struct __declspec(novtable) BaseFormComponent { virtual void f2(); };
struct __declspec(novtable) IKeywordFormBase { virtual void f3(); char pad[0x48]; };
struct __declspec(novtable) BGSModelMaterialSwap {
    virtual void f4(); char pad[0x38];
    BGSModelMaterialSwap() { BGSModelMaterialSwap_ctor(this); }
};
struct __declspec(novtable) TESIcon {
    virtual void f5(); char pad[8];
    TESIcon() { TESIcon_ctor(this); }
};
struct __declspec(novtable) TESWeightForm {
    virtual void f6(); char pad[8];
    TESWeightForm() { TESWeightForm_ctor(this); }
};
struct __declspec(novtable) BGSEquipType {
    virtual void f7(); char pad[8];
    BGSEquipType() { BGSEquipType_ctor(this); }
};
struct __declspec(novtable) BGSDestructibleObjectForm {
    virtual void f8(); char pad[8];
    BGSDestructibleObjectForm() { BGSDestructibleObjectForm_ctor(this); }
};
struct __declspec(novtable) BGSPickupPutdownSounds {
    virtual void f9(); char pad[0x10];
    BGSPickupPutdownSounds() { BGSPickupPutdownSounds_ctor(this); }
};
struct __declspec(novtable) TESValueForm {
    virtual void f10(); char pad[8];
    TESValueForm() { TESValueForm_ctor(this); }
};

typedef volatile uint8_t vbyte;
static inline vbyte* byteAt(void* p, uintptr_t off) { return (vbyte*)p + off; }

#define INGREDIENT_BASES TESBoundObject, TESFullName, BaseFormComponent, IKeywordFormBase, BGSModelMaterialSwap, TESIcon, TESWeightForm, BGSEquipType, BGSDestructibleObjectForm, BGSPickupPutdownSounds, TESValueForm

struct IngredientItem : INGREDIENT_BASES {
    IngredientItem();
    volatile uint32_t unk178;
    uint32_t data_iFlags;
    uint32_t unk180;
};

IngredientItem::IngredientItem()
{
    unk178 = 0xffffffffu;
    data_iFlags = 0;
    unk180 = 0;
    *byteAt(this, 0x1a) = 0x21;
    unk178 = 0xffffffffu;
    MagicItem_InitializeData(this);
}
}   // namespace ns_IngredientItem_ctor
#pragma pop_macro("INGREDIENT_BASES")

// @f4 0x140075330  shared/magic/IngredientItem.cpp:76
namespace ns_IngredientItem_InitializeData {
class IngredientItem;
extern "C" void MagicItem_InitializeData(void* self);

void IngredientItem_InitializeData(IngredientItem* self) {
    ((fields::IngredientItem *)self)->data_iCostOverride = -1;
    *(int *)&((fields::IngredientItem *)self)->data_iFlags = 0;
    MagicItem_InitializeData(self);
}
}   // namespace ns_IngredientItem_InitializeData

// @f4 0x140075350  shared/magic/IngredientItem.cpp:89
void MagicItem_RemoveAllEffects(void*);
void TESForm_ClearData(void*);

void IngredientItem_ClearData(void* apArg1)
{
    MagicItem_RemoveAllEffects(apArg1);
    TESForm_ClearData(apArg1);
}

// @f4 0x140075380  shared/magic/IngredientItem.cpp:99
extern "C" void MagicItem_InitItemImpl(void* self);

void IngredientItem_InitItemImpl(void* self) {
    uint8_t b = (uint8_t)((((fields::IngredientItem *)self)->iFormFlags) >> 3);
    if (!(b & 1)) MagicItem_InitItemImpl(self);
}

// @f4 0x1400753a0  shared/magic/IngredientItem.cpp:174
namespace ns_IngredientItem_GetDefaultKeyword {
struct GlobalData;

GlobalData* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class IngredientItem
{
public:
    void* GetDefaultKeyword();
};

// Returns the pointer held at +0x768 of the lazily created global singleton.
void* IngredientItem::GetDefaultKeyword()
{
    GlobalData* data = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + 0x768);
}
}   // namespace ns_IngredientItem_GetDefaultKeyword

// @f4 0x1400753c0  shared/magic/IngredientItem.cpp:202
typedef void (*Fn)(void*, int);

void IngredientItem_SetIngredientEffectLearned(void* self, int shift) {
    ((fields::IngredientItem *)self)->gamedata_usKnownEffectFlags |= (uint16_t)(1u << (shift & 0xff));
    Fn fn = ((Fn*)*(void***)self)[13];
    fn(self, (int)0x80000000);
}

// @f4 0x1400753f0  shared/magic/IngredientItem.cpp:212
// A game object whose virtual entry at +0x68 takes a flag mask and whose 16-bit
// mask at +0x180 collects one bit per step.
class UnkFlagOwner
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t mask);

    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0
    uint64_t unk0D8; // 0D8
    uint64_t unk0E0; // 0E0
    uint64_t unk0E8; // 0E8
    uint64_t unk0F0; // 0F0
    uint64_t unk0F8; // 0F8
    uint64_t unk100; // 100
    uint64_t unk108; // 108
    uint64_t unk110; // 110
    uint64_t unk118; // 118
    uint64_t unk120; // 120
    uint64_t unk128; // 128
    uint64_t unk130; // 130
    uint64_t unk138; // 138
    uint64_t unk140; // 140
    uint64_t unk148; // 148
    uint64_t unk150; // 150
    uint64_t unk158; // 158
    uint64_t unk160; // 160
    uint64_t unk168; // 168
    uint64_t unk170; // 170
    uint64_t unk178; // 178

    uint16_t unk180; // 180
};

// Marks the owner's four steps one after another.
void IngredientItem_LearnAllIngredientEffects(UnkFlagOwner* owner)
{
    for (uint32_t index = 0; index < 4; ++index)
    {
        owner->unk180 |= (uint16_t)(1 << index);
        owner->unk68(0x80000000);
    }
}

// @f4 0x140075440  shared/magic/IngredientItem.cpp:219
namespace ns_IngredientItem_LearnNextIngredientEffect {
class TESForm {
public:
    virtual ~TESForm();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent();
    virtual void CopyComponent2();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual TESForm* CreateDuplicateForm();
    virtual bool AddChange(unsigned int);
};

class IngredientItem : public TESForm {
    uint8_t magicItemData[0xc8];
    uint8_t modelMaterialSwap[0x40];
    uint8_t icon[0x10], weightForm[0x10], equipType[0x10], destructibleObject[0x10];
    uint8_t pickupPutdownSounds[0x18], valueForm[0x10];
    struct Data { int value; unsigned int flags; } data;
    struct GameData { uint16_t knownEffectFlags; } gamedata;

    bool IsEffectKnown(unsigned int index) const {
        return (gamedata.knownEffectFlags & (1u << index)) != 0;
    }

    void SetIngredientEffectLearned(unsigned int index) {
        gamedata.knownEffectFlags |= static_cast<uint16_t>(1u << index);
        AddChange(0x80000000u);
    }

public:
    unsigned int LearnNextIngredientEffect();
};

// src: PC_PDB_2019 0x140075440
unsigned int IngredientItem::LearnNextIngredientEffect() {
    unsigned int learned = ~0u;
    unsigned int index = 0;
    for (; index < 4; ++index) {
        if (!IsEffectKnown(index))
            break;
    }
    if (index < 4) {
        SetIngredientEffectLearned(index);
        learned = index;
    }
    return learned;
}
}   // namespace ns_IngredientItem_LearnNextIngredientEffect

// @f4 0x1400754b0  shared/magic/IngredientItem.cpp:236
namespace ns_IngredientItem_AddIngredientUse {
struct IngredientItem
{
    enum
    {
        kAddChangeSlot = 13,
        kEffectCount = 4
    };

    void** formDispatch;
    std::aligned_storage<0xC8, 8>::type magicItemData;
    std::aligned_storage<0x40, 8>::type modelMaterialSwap;
    std::aligned_storage<0x10, 8>::type icon;
    std::aligned_storage<0x10, 8>::type weight;
    std::aligned_storage<0x10, 8>::type equipType;
    std::aligned_storage<0x10, 8>::type destructibleObject;
    std::aligned_storage<0x18, 8>::type pickupPutdownSounds;
    std::aligned_storage<0x10, 8>::type value;
    int32_t ingredientValue;
    uint32_t ingredientFlags;
    uint16_t knownEffects;
    uint16_t consumptionProgress;

    void MarkEffectsChanged()
    {
        typedef void (*AddChange)(IngredientItem*, uint32_t);
        reinterpret_cast<AddChange>(formDispatch[kAddChangeSlot])(this, 0x80000000);
    }

    int LearnNextIngredientEffect();
    int AddIngredientUse(uint16_t consumed);
};

extern int32_t IngredientItem_iIngredientUseEffectThreshold_uValue_str;

int IngredientItem::AddIngredientUse(uint16_t asUses)
{
    int learnedEffect = -1;
    consumptionProgress += asUses;
    const int32_t remaining = consumptionProgress - IngredientItem_iIngredientUseEffectThreshold_uValue_str;
    if (remaining >= 0)
    {
        learnedEffect = LearnNextIngredientEffect();
        consumptionProgress = static_cast<uint16_t>(remaining);
    }
    MarkEffectsChanged();
    return learnedEffect;
}
}   // namespace ns_IngredientItem_AddIngredientUse

// @f4 0x140075540  shared/magic/IngredientItem.cpp:278
namespace ns_IngredientItem_IsKnownFailure {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

extern uint32_t KnownFailures_uiSize;
extern uint64_t KnownFailures_pTerminator;
extern uint64_t KnownFailures_pTable;

struct IngredientItem
{
    uint8_t pad0[0x14];
    uint32_t formID;

    static bool IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2);
};

struct IngredientFailureEntry
{
    uint64_t key;
    IngredientFailureEntry* next;
};

// src: PC_PDB_2019 0x140075540
bool IngredientItem::IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2)
{
    uint32_t high = arItem1.formID;
    uint32_t low = arItem2.formID;
    if (high < low) {
        uint32_t tmp = high;
        high = low;
        low = tmp;
    }
    uint64_t key = ((uint64_t)high << 32) | low;

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    IngredientFailureEntry* result = nullptr;
    IngredientFailureEntry* table = (IngredientFailureEntry*)KnownFailures_pTable;
    if (table) {
        IngredientFailureEntry* entry = &table[hash & (KnownFailures_uiSize - 1)];
        if (entry && entry->next) {
            uint64_t end = KnownFailures_pTerminator;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while ((uint64_t)entry != end);
        }
    }
    return result ? true : false;
}
}   // namespace ns_IngredientItem_IsKnownFailure

// @f4 0x1400755f0  shared/magic/IngredientItem.cpp:286
namespace ns_IngredientItem_AddKnownFailure {
struct IngredientItem {
    uint8_t pad00[0x14];
    uint32_t iFormID;
};

struct Entry {
    uint64_t key;
    Entry* next;
    __forceinline Entry(uint64_t k, Entry* n) : key(k), next(n) {}
};

extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
    void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(void* pBase);
    extern uint32_t KnownFailures_at_8;
    extern uint32_t KnownFailures_uiSize;
    extern uint32_t KnownFailures_uiFree;
    extern uint32_t KnownFailures_uiLastFree;
    extern Entry* KnownFailures_pTerminator;
    extern Entry* KnownFailures_pTable;
}

static __forceinline uint32_t Hash(uint64_t k) {
    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, k, 0);
    return uiHash;
}

static __forceinline Entry* GetFreeEntry(Entry* pEntries) {
    Entry* pSpare = 0;
    if (KnownFailures_uiFree) {
        uint32_t uiMask = KnownFailures_uiSize - 1;
        do {
            KnownFailures_uiLastFree = (KnownFailures_uiLastFree - 1) & uiMask;
            Entry* pCand = &pEntries[KnownFailures_uiLastFree];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --KnownFailures_uiFree;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent(Entry* pEntries, uint32_t uiHash, uint64_t k) {
    int result = 0;
    if (pEntries) {
        Entry* pSlot = &pEntries[(KnownFailures_uiSize - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) Entry(k, KnownFailures_pTerminator);
            --KnownFailures_uiFree;
            result = 1;
        } else {
            Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != KnownFailures_pTerminator);
            if (bFound) {
                result = -1;
            } else {
                Entry* pSpare = GetFreeEntry(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash(pSlot->key);
                    Entry* pHome = &pEntries[(KnownFailures_uiSize - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(Entry), pSlot, sizeof(Entry));
                        pPrev->next = pSpare;
                        new (pSlot) Entry(k, KnownFailures_pTerminator);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Records a known failed ingredient pair in the global failure scatter set.
// src: PC_PDB_2019 0x1400755f0
void AddKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2) {
    uint32_t idA = arItem1.iFormID;
    uint32_t idB = arItem2.iFormID;
    if (idA < idB) {
        uint32_t tmp = idA;
        idA = idB;
        idB = tmp;
    }
    uint64_t key = (static_cast<uint64_t>(idA) << 32) | idB;
    uint32_t uiHash = Hash(key);
    while (!SetAtIfNotPresent(KnownFailures_pTable, uiHash, key)) {
        BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(&KnownFailures_at_8);
    }
}
}   // namespace ns_IngredientItem_AddKnownFailure

// @f4 0x140075790  shared/magic/IngredientItem.cpp:322
namespace ns_IngredientItem_SaveSharedData {
class BGSSaveGameBuffer {
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize, iBufferPosition;
protected:
    void ExpandBuffer(unsigned int);
public:
    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
    void SaveData(const unsigned int* source, unsigned int size, unsigned int flags) {
        if (size == sizeof(*source)) {
            const unsigned int value = *source;
            const unsigned int end = iBufferPosition + sizeof(value);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<unsigned int*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(source, size, sizeof(*source), flags);
        }
    }
};

struct ItemPairSaver {
    BGSSaveGameBuffer* buffer;
};
struct SetForEachShimFunctor {
    ItemPairSaver& visitor;
};
struct IngredientPairSet {
    unsigned int unk00, capacity, freeCount;
};
extern IngredientPairSet KnownFailures_at_8;
void BSTScatterTableBase_ForEachImpl_ItemPairSaver(IngredientPairSet* pairs, SetForEachShimFunctor* visitor);

class IngredientItem {
public:
    static void SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140075790
void IngredientItem::SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer) {
    unsigned int uisize = KnownFailures_at_8.capacity - KnownFailures_at_8.freeCount;
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize), 0);
    ItemPairSaver pairsaver = {apSaveGameBuffer};
    SetForEachShimFunctor shim = {pairsaver};
    BSTScatterTableBase_ForEachImpl_ItemPairSaver(&KnownFailures_at_8, &shim);
}
}   // namespace ns_IngredientItem_SaveSharedData

// @f4 0x140075800  shared/magic/IngredientItem.cpp:333
namespace ns_IngredientItem_LoadSharedData {
// src: PC_PDB_2019 0x140075800

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}


class IngredientItem {
public:
    static void LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    void Insert(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K>
class BSTSet {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

extern BSTSet<uint64_t> KnownFailures;

void IngredientItem::LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    while (uisize) {
        --uisize;
        unsigned int iitem1 = 0;
        apLoadGameBuffer->LoadFormID(iitem1);
        unsigned int iitem2 = 0;
        apLoadGameBuffer->LoadFormID(iitem2);
        KnownFailures.table.Insert((static_cast<uint64_t>(iitem1) << 32) | iitem2);
    }
}
}   // namespace ns_IngredientItem_LoadSharedData

// @f4 0x140075a10  shared/magic/IngredientItem.cpp:350
namespace ns_IngredientItem_RevertSharedData {

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
                                                                                                     unsigned __int64,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    UInt64SetKernel;


extern UInt64SetKernel KnownFailures;   // IngredientItem's shared set of 64-bit keys

// src: PC_PDB_2019 (IngredientItem, reduced)
class IngredientItem
{
public:
    static void RevertSharedData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140075a10 (Shared/Magic/IngredientItem.cpp): on revert, forgets the shared data set.
void IngredientItem::RevertSharedData(BGSLoadGameBuffer* apBuffer)
{
    KnownFailures.Clear();
}
}   // namespace ns_IngredientItem_RevertSharedData

// @f4 0x140075ac0  shared/magic/IngredientItem.cpp:357
namespace ns_IngredientItem_SaveGame {
// IngredientItem virtual function slot 17 (src: RTTI). Serializes the ingredient's
// packed value into the caller's record when the record accepts embedded data.

// Record buffer written by the serialize helpers.  src: layout inferred from use.
#pragma pack(push, 1)
struct BGSSaveFormBuffer {
    char padding[0x1b];
    uint32_t Header_iChangeFlags;
};
#pragma pack(pop)

struct IngredientItem {
    char padding[0x180];
    uint32_t value;

    void SaveGame(BGSSaveFormBuffer* buffer);
};

void TESForm_SaveGame(void* item, void* buffer);
void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* source, uint32_t count, uint32_t flag,
                   uint32_t reserved);

void IngredientItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    TESForm_SaveGame(this, apSaveGameBuffer);
    if (apSaveGameBuffer->Header_iChangeFlags & 0x80000000u) {
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &this->value, 4, 1, 0);
    }
}
}   // namespace ns_IngredientItem_SaveGame

// @f4 0x140075b10  shared/magic/IngredientItem.cpp:367
namespace ns_IngredientItem_LoadGame {
// Virtual slot 18: runs the base form handler on the buffer, then, when the buffer's change flags have bit 31 set,
// reads the 4-byte value at 0x180.

struct BGSLoadFormBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_out, uint32_t a_size, uint32_t a_count);

	uint64_t unk00;        // 00
	uint64_t Buffer_pBuffer;        // 08
	uint64_t Buffer_pScrapHeap;        // 10
	uint64_t unk18;        // 18
	uint64_t unk20;        // 20
	uint64_t unk28;        // 28
	uint64_t unk30;        // 30
	uint64_t pForm;        // 38
	uint32_t iChangeFlags;  // 40
};

class IngredientItem  // src: RTTI
{
public:
	void TESForm_LoadGame(BGSLoadFormBuffer* a_buffer);
	void LoadGame(BGSLoadFormBuffer* a_buffer);

	uint64_t unk000;  // 000
	uint64_t SourceFiles_pArray;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t ObjectTemplate_ItemA_pBuffer;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t PreviewTransform_pTransform;  // 058
	uint64_t SoundTagComponent;  // 060
	uint64_t unk068;  // 068
	uint64_t strFullName_StringData_pData;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t pKeywordsA;  // 088
	uint64_t unk090;  // 090
	uint64_t listOfEffects_pBuffer;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t pAVEffectSetting;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t spPreloadedItem_pPtr;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t cModel_pData;  // 0D8
	uint64_t pTexturesA;  // 0E0
	uint64_t pMaterialsA;  // 0E8
	uint64_t pAddonsA;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t pSwapForm;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t TextureName_pData;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t pEquipSlot;  // 138
	uint64_t unk140;  // 140
	uint64_t pData;  // 148
	uint64_t unk150;  // 150
	uint64_t pPickupSound;  // 158
	uint64_t pPutdownSound;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint32_t unk180;  // 180
};

void IngredientItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	TESForm_LoadGame(apLoadGameBuffer);
	if (apLoadGameBuffer->iChangeFlags & 0x80000000)
		apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&unk180, 4, 1);
}
}   // namespace ns_IngredientItem_LoadGame

// @f4 0x140075b60  shared/magic/IngredientItem.cpp:377
namespace ns_IngredientItem_Revert {
// Reverts the ingredient as any form; when the use change is reverted, no effect is known and the player has not used it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void Revert(BGSLoadFormBuffer* buffer);   // TESForm's Revert (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (IngredientItem; bases MagicItem ... TESValueForm); gamedata and the change type after CommonLibF4
// MagicItems.h and TESForms.h
class IngredientItem : public TESForm
{
public:
    enum
    {
        kIngredientUse = 1u << 31   // CHANGE_TYPE
    };

    struct GameData
    {
        uint16_t knownEffectFlags;   // 0
        uint16_t playerUses;         // 2
    };

    void Revert(BGSLoadFormBuffer* buffer);   // Revert

    unsigned char unknown020[0x160];
    GameData gamedata;   // 180
};

void IngredientItem::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->revertedChangeFlags & kIngredientUse)
    {
        gamedata.knownEffectFlags = 0;
        gamedata.playerUses = 0;
    }
}
}   // namespace ns_IngredientItem_Revert

// @f4 0x140075c20  shared/magic/IngredientItem.cpp:413
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* IngredientItem_GetAssociatedSkill() { void* p = BSTSingletonImplicit_ActorValue_QInstance(); return *(void**)((char*)p + 0x28); }

// @f4 0x140075c70  shared/magic/IngredientItem.cpp:401
namespace ns_IngredientItem_InitFromChunk {
extern "C" void TESFile_GetChunkData_uint(void* destination, const void* data, uint32_t count);

// src: reasoned name
void CopyReportedData(void* source, void* apFile)
{
    typedef uint64_t (*GetCount)(void*);
    typedef const void* (*GetData)(void*);

    const uint64_t count = reinterpret_cast<GetCount>(
        (*static_cast<void***>(source))[0x410 / sizeof(void*)])(source);
    const void* data = reinterpret_cast<GetData>(
        (*static_cast<void***>(source))[0x408 / sizeof(void*)])(source);
    TESFile_GetChunkData_uint(apFile, data, static_cast<uint32_t>(count));
}
}   // namespace ns_IngredientItem_InitFromChunk

// @f4 0x140075cd0  shared/magic/IngredientItem.cpp:113
namespace ns_IngredientItem_LoadMagicItemChunk {
struct TESFile;
struct BaseFormComponent {
  virtual ~BaseFormComponent();
};
struct MagicItem : BaseFormComponent {
  unsigned char magicItemState[0xc8];
};
struct BGSModelMaterialSwap : BaseFormComponent {
  void *modelData[5];
  void *materialSwap;
  float colorRemapping;
};
struct BGSEquipType : BaseFormComponent {
  virtual void componentMethod1();
  virtual void componentMethod2();
  virtual void componentMethod3();
  virtual void componentMethod4();
  virtual void componentMethod5();
  virtual void componentMethod6();
  virtual void componentMethod7();
  virtual void setSlot(unsigned);
  void *slot;
};
struct BGSPickupPutdownSounds : BaseFormComponent {
  void *pickupSound, *dropSound;
};
struct IngredientItem : MagicItem,
                        BGSModelMaterialSwap,
                        TESIcon,
                        TESWeightForm,
                        BGSEquipType,
                        BGSDestructibleObjectForm,
                        BGSPickupPutdownSounds {};
extern void TESFile_GetChunkData_uint(TESFile *, void *, unsigned);
extern void TESForm_LoadData(IngredientItem *, TESFile *, void *, unsigned short);
extern void TESModel_LoadModelChunk(BGSModelMaterialSwap *, TESFile *);
extern void TESTexture_LoadTextureChunk(TESIcon *, TESFile *);
extern void BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm *, TESFile *);

// src: IngredientItem RTTI and record tags in its loading switch
void LoadIngredientChunk(IngredientItem *item, TESFile *apFile, int type) {
  // Record tags are stored with their first character in the low byte.
  switch (type) {
  case 'ATAD':
    TESForm_LoadData(item, apFile, 0, 0);
    break;
  case 'CDOM': {
    float color = 0.0f;
    TESFile_GetChunkData_uint(apFile, &color, sizeof(color));
    static_cast<BGSModelMaterialSwap *>(item)->colorRemapping = color;
    break;
  }
  case 'CMAD':
  case 'DTSD':
  case 'TSED':
    BGSDestructibleObjectForm_LoadChunk(item, apFile);
    break;
  case 'DDOM':
  case 'DSOM':
  case 'LDOM':
  case 'TDOM':
    TESModel_LoadModelChunk(item, apFile);
    break;
  case 'MANY': {
    unsigned formID = 0;
    TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
    item->pickupSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'MANZ': {
    unsigned formID = 0;
    TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
    item->dropSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'NOCI':
    TESTexture_LoadTextureChunk(item, apFile);
    break;
  case 'PYTE': {
    unsigned formID = 0;
    TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
    item->setSlot(formID);
    break;
  }
  case 'SDOM': {
    unsigned formID = 0;
    TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
    static_cast<BGSModelMaterialSwap *>(item)->materialSwap =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  }
}
}   // namespace ns_IngredientItem_LoadMagicItemChunk

// @f4 0x140075fd0  shared/magic/IngredientItem.cpp:155
void IngredientItem_CopyMagicItemData(void* self, void* other) {
    if (!other) return;
    if (((fields::MagicItem *)other)->cFormType != ((fields::IngredientItem *)self)->cFormType) return;
    ((fields::IngredientItem *)self)->data_iCostOverride = *(int*)((char*)other + 0x178);
    *(int *)&((fields::IngredientItem *)self)->data_iFlags = *(int*)((char*)other + 0x17c);
}

// @f4 0x140076000  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* IngredientItem_lambda_6d84c717_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140076010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_IngredientItem_lambda_6d84c717_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool IngredientItem_lambda_6d84c717_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_IngredientItem_lambda_6d84c717_operator_call

// @f4 0x140076090  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool IngredientItem_lambda_715864e0_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140076120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IngredientItem_lambda_b2e6bb4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool IngredientItem_lambda_b2e6bb4f_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_IngredientItem_lambda_b2e6bb4f_operator_call

// @f4 0x140076140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IngredientItem_lambda_b2e6bb4f_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool IngredientItem_lambda_b2e6bb4f_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_IngredientItem_lambda_b2e6bb4f_helper_func_cdecl

// @f4 0x140076170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_IngredientItem_lambda_e72fb014_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IngredientItem_lambda_e72fb014_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_IngredientItem_lambda_e72fb014_operator_call

// @f4 0x1400761c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IngredientItem_lambda_e72fb014_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140076220  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_unsigned_int64_IngredientItem {
void BSCRC32_GenerateCRC_uint64(void*, void*, uint32_t);

uint32_t BSCRC32_CRC_unsigned_int64_IngredientItem(void** aData, uint32_t aInitialValue)
{
    uint32_t out;
    BSCRC32_GenerateCRC_uint64(&out, *aData, aInitialValue);
    return out;
}
}   // namespace ns_BSCRC32_CRC_unsigned_int64_IngredientItem

// @f4 0x140076240  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_unsigned_int64_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_unsigned_int64_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_unsigned_int64_BSIntToType

// @f4 0x140076260  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_ItemPairSaver {
void BSTScatterTableBase_ForEachImpl_ItemPairSaver(uint64_t* next, uint64_t* value);

void BSTSetBase_ForEach_ItemPairSaver(uint64_t* object, uint64_t arFunctor)
{
    uint64_t copy = arFunctor;
    BSTScatterTableBase_ForEachImpl_ItemPairSaver(object + 1, &copy);
}
}   // namespace ns_BSTSetBase_ForEach_ItemPairSaver

// @f4 0x140076280  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ItemPairSaver {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
};

// A hash table: a set of pairs of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ItemPairSet {
public:
    struct Entry {
        uint64_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<unsigned___int64,BSTScatterTableDefaultHashPolicy,BSTS  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_ItemPairSaver(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves both form ids of each pair.  src: modding community (Buffout 4 PDB, name)
struct ItemPairSaver {
    void operator()(const uint64_t& pair)
    {
        uint64_t ids = pair;
        buffer->BGSSaveGameBuffer_SaveFormID(uint32_t(ids >> 32), 0);
        buffer->BGSSaveGameBuffer_SaveFormID(uint32_t(ids), 0);
    }

    BGSSaveGameBuffer* buffer;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4
// PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(const uint64_t& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ItemPairSet::BSTScatterTableBase_ForEachImpl_ItemPairSaver<SetForEachShimFunctor<ItemPairSaver>>(SetForEachShimFunctor<ItemPairSaver>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ItemPairSaver

// @f4 0x1400763a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSTSetKeyValuePolicy {
struct HashSlot
{
    uint64_t value;
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slots, false);
}

typedef void (*ClearSlot)(HashSlot* value, HashSlot* storage);

void BSTScatterTableBase_KillTable_uint64_BSTSetKeyValuePolicy(HashTable* table, ClearSlot aFunctor, bool abFreeMemory)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                aFunctor(slot, slot);
                slot->next = 0;
            }
            ++slot;
        }

        if (abFreeMemory)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSTSetKeyValuePolicy

// @f4 0x140076460  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140076590  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(table);
    }
}

// @f4 0x140076700  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_IngredientItem_33_ctor {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; registers the named form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(33, this);
}
}   // namespace ns_ConcreteFormFactory_IngredientItem_33_ctor

// @f4 0x140076730  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_ctor {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<IngredientItem, 33>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_ctor

// @f4 0x1400767c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy {
// Empties a scatter table whose entries hold one item (a set: the item is both key and value): destroys the item of
// every used entry, frees the entry array and resets the counts.

typedef unsigned int uint32_t;

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char item[8];
        Entry* next;
    };

    void BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy(void* key, void* value);  // destroys an entry's key and value

void ScatterTable::BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy()
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy(entry->item, entry->item);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy

// @f4 0x1400768f0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_IngredientItem_33_dtor {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; unregisters the form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_IngredientItem_33_dtor

// @f4 0x140076920
namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_dtor {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_dtor

// @f4 0x1400769c0  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_ItemPairSaver_operator_call {
// Object that receives the id halves.
struct IdHalfCarrier
{
    void* target;   // 0x00
};

// Object holding the carrier the id is sent through.
struct IdHalfSource
{
    IdHalfCarrier* carrier;   // 0x00
};

void BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t reserved);

// Splits the id found through the carrier into its two halves and hands each to the target.
int32_t BSTSetBase_SetForEachShimFunctor_ItemPairSaver_operator_call(IdHalfSource* source, uint64_t* akKey)
{
    IdHalfCarrier* carrier = source->carrier;
    uint64_t value = *akKey;
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)(value >> 32), 0);
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)value, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_ItemPairSaver_operator_call

// @f4 0x140076a00  shared/magic/IngredientItem.cpp:299
namespace ns_ItemPairSaver_operator_call {
// Holder whose first field points at the object that receives the id halves.
struct IdCarrier
{
    void* target;   // 0x00
};

void BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t reserved);

// Splits the id into its two halves and hands each to the target.
int32_t ItemPairSaver_operator_call(IdCarrier* carrier, uint64_t aiVal)
{
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)(aiVal >> 32), 0);
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)aiVal, 0);
    return BSContainer::Continue;
}
}   // namespace ns_ItemPairSaver_operator_call

// @f4 0x140076a54
namespace ns_IngredientItem_vector_deleting_dtor {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x128];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a54
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor

// @f4 0x140076a60
namespace ns_IngredientItem_vector_deleting_dtor_2 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x138];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a60
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_2

// @f4 0x140076a6c
namespace ns_IngredientItem_vector_deleting_dtor_3 {
// src: RTTI and reasoned layout of the form components preceding the sound component.
// Only the primary and sound interfaces participate in this destructor adjustment.
class IngredientFormLayout : public TESForm
{
public:
    IngredientFormLayout();
    virtual ~IngredientFormLayout();

    struct Bounds
    {
        short min[3];
        short max[3];
    } bounds;

    struct ObjectTemplate
    {
        BSTArrayHeapAllocator items;
        BSTArrayBase count;
        void* defaultInstance;
    } objectTemplate;

    struct Component
    {
        const void* vtable;
        void* data;
    } previewTransform;

    const void* soundTagVtable;
    const void* fullNameVtable;
    BSFixedString fullName;
    const void* keywordFormVtable;
    const void* keywordInterface;
    class BGSKeyword** keywords;
    unsigned int keywordCount;

    struct EffectList : BSTArrayHeapAllocator, BSTArrayBase
    {
    } effects;
    unsigned int hostileCount;
    class EffectItem* actorValueEffect;
    void* preloadedResources;
    BSSpinLock preloadLock;

    struct Model
    {
        const void* vtable;
        BSFixedString path;
        void* textures;
        void* materials;
        void* addons;
        unsigned int textureCount;
        unsigned int materialCount;
        class BGSMaterialSwap* materialSwap;
        float colorRemappingIndex;
    } model;

    const void* iconVtable;
    BSFixedString icon;
    const void* weightVtable;
    float weight;
    Component equipType;
    Component destructibleObject;
};

static_assert(sizeof(IngredientFormLayout) == 0x150, "Ingredient sound component offset");


// src: RTTI IngredientItem, slot 0
class IngredientItem : public IngredientFormLayout, public BGSPickupPutdownSounds
{
public:
    IngredientItem();
    virtual ~IngredientItem();
};

IngredientItem::IngredientItem()
{
}
}   // namespace ns_IngredientItem_vector_deleting_dtor_3

// @f4 0x140076a78
namespace ns_IngredientItem_vector_deleting_dtor_4 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x160];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a78
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_4

// @f4 0x140076a84
namespace ns_IngredientItem_vector_deleting_dtor_5 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x60];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a84
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_5

// @f4 0x140076a90
namespace ns_IngredientItem_vector_deleting_dtor_6 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x70];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a90
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_6

// @f4 0x140076a9c
namespace ns_IngredientItem_vector_deleting_dtor_7 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0x78];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076a9c
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_7

// @f4 0x140076aa8
namespace ns_IngredientItem_vector_deleting_dtor_8 {
struct IngredientItemPrimaryBase {
    virtual ~IngredientItemPrimaryBase();
    char pad[0xc8];
};

struct IngredientItemSecondaryBase {
    virtual ~IngredientItemSecondaryBase();
};

class IngredientItem : public IngredientItemPrimaryBase, public IngredientItemSecondaryBase {
public:
    // src: RTTI 0x140076aa8
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<IngredientItem>();
}   // namespace ns_IngredientItem_vector_deleting_dtor_8

// @f4 0x140076ac0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSTSetKeyValuePolicy {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<unsigned___int64, (a set: no value)>: one slot of the hash table.
struct Unsigned___int64SetEntry {
    uint64_t key;
    Unsigned___int64SetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64SetEntry* BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSTSetKeyValuePolicy(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64SetEntry* Unsigned___int64SetEntry::BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSTSetKeyValuePolicy(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSTSetKeyValuePolicy

// @f4 0x140076b10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_IngredientItem_33_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class IngredientItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<IngredientItem, 33>* ConcreteFormFactory_IngredientItem_33_scalar_deleting_dtor(ConcreteFormFactory<IngredientItem, 33>* object, unsigned int flags)
{
    object->ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_IngredientItem_33_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140076b80
namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_IngredientItem_33_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfIngredientItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfIngredientItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_IngredientItem_33_vftable;
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_scalar_deleting_dtor

// @f4 0x140076bf0
namespace ns_IngredientItem_scalar_deleting_dtor {
class IngredientItem {
public:
    void* IngredientItem_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IngredientItem_dtor(void* object);

void* IngredientItem::IngredientItem_scalar_deleting_dtor(unsigned int flags)
{
    IngredientItem_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_IngredientItem_scalar_deleting_dtor

// @f4 0x140076c60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_uint64_BSTSetKeyValuePolicy(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_uint64_BSTSetKeyValuePolicy

// @f4 0x140076d50  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_IngredientItem_33_Create {
class MemoryManager;
class IngredientItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern IngredientItem* IngredientItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)> {
public:
    virtual IngredientItem* Create();
};

// src: RTTI identifies the form factory specialization.
IngredientItem* ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x188;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return IngredientItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_IngredientItem_33_Create

// @f4 0x140076da0  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

// @f4 0x140076e70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *aKey;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSTSetKeyValuePolicy

// @f4 0x140076f00  shared/magic/IngredientItem.h:92
namespace ns_IngredientItem_GetCastingType {
class IngredientItem;

unsigned int IngredientItem_GetCastingType(const IngredientItem*)
{
    return MagicSystem::FIRE_AND_FORGET;
}
}   // namespace ns_IngredientItem_GetCastingType

// @f4 0x140076f10  game/savegame/buffers/BGSLoadFormBuffer.h:70
// Source record holding the counter at 0x18.
struct CountSource
{
    uint8_t unknown000[0x18];
    uint32_t counter;   // 0x18
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSLoadFormData_GetChangeFlags(CountSource* source, uint32_t* destination)
{
    *destination = source->counter;
    return destination;
}

// @f4 0x140076f20  game/savegame/buffers/BGSSaveFormBuffer.h:38
// Source record whose counter sits at 0x1b (byte aligned).
struct CountSource1b
{
    uint8_t unknown000[0x1b];
    uint8_t counterBytes[4];   // 0x1b
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSSaveFormBuffer_GetChangeFlags(CountSource1b* source, uint32_t* destination)
{
    *destination = *(const uint32_t*)source->counterBytes;
    return destination;
}

// @f4 0x140076f30  shared/magic/IngredientItem.h:170
namespace ns_IngredientItem_GetChunkID {
class IngredientItem;

unsigned int IngredientItem_GetChunkID(const IngredientItem*)
{
    return ENIT_ID;
}
}   // namespace ns_IngredientItem_GetChunkID

// @f4 0x140076f40  shared/magic/IngredientItem.h:174
struct Obj { char m_pad[1]; };
Obj* IngredientItem_GetData(Obj* self) { return (Obj*)((char*)self + 0x178); }

// @f4 0x140076f50  shared/magic/IngredientItem.h:175
void *IngredientItem_GetData_2(void *object) {
  return static_cast<char *>(object) + 0x178;
}

// @f4 0x140076f60  shared/magic/IngredientItem.h:179
class IngredientItem;

unsigned int IngredientItem_GetDataSize(const IngredientItem*)
{
    return 0x8u;
}

// @f4 0x140076f70  shared/magic/IngredientItem.h:95
// Returns zero.
int IngredientItem_GetDelivery() { return 0; }

// @f4 0x140076f80  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_IngredientItem_33_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetIngredientItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x21);
}
}   // namespace ns_ConcreteFormFactory_IngredientItem_33_GetFormID

// @f4 0x140076f90  shared/formcomponents/TESForm.h:215
// src: RTTI ?$ConcreteFormFactory@VIngredientItem@@$0CB@, virtual slot 2 of the
// concrete form factory instantiated for IngredientItem; it hands back the form
// it created, held in the pointer at offset 8.
struct ConcreteFormFactoryIngredientItem
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_IngredientItem_33_GetFormName(ConcreteFormFactoryIngredientItem *self)
{
    return self->unk08;
}

// @f4 0x140076fa0  shared/magic/IngredientItem.h:113
// Tests a single bit in a 16-bit flag field. // src: reasoned name

bool TestFlag(void* self, unsigned int bit)
{
    unsigned short flags = *(unsigned short*)((char*)self + 0x180);
    return (flags & (1u << bit)) != 0;
}

// @f4 0x140076fb0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_uint64 {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_uint64

// @f4 0x140077040  shared/magic/IngredientItem.h:101
class IngredientItem;

unsigned int IngredientItem_GetMaxEffectCount(const IngredientItem*)
{
    return 0x4u;
}

// @f4 0x140077050  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSTSetKeyValuePolicy {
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
HashEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSTSetKeyValuePolicy

// @f4 0x1400770a0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetIngredientItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectCategory

// @f4 0x1400770b0  shared/formcomponents/TESForm.h:233
struct HolderF
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectName(HolderF* self)
{
    return self->unk08;
}

// @f4 0x1400770c0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, IngredientItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(5);
}
}   // namespace ns_ConcreteObjectFormFactory_IngredientItem_33_5_1_GetObjectType

// @f4 0x1400770d0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint64_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_uint64_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_uint64_BSTSetKeyValuePolicy(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint64_BSTSetKeyValuePolicy

// @f4 0x1400770f0  game/savegame/buffers/BGSLoadFormBuffer.h:72
// Source record holding the counter at 0x1c.
struct CountSource1c
{
    uint8_t unknown000[0x1c];
    uint32_t counter;   // 0x1c
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSLoadFormData_GetOldChangeFlags(CountSource1c* source, uint32_t* destination)
{
    *destination = source->counter;
    return destination;
}

// @f4 0x140077100  shared/magic/IngredientItem.h:152
// src: reasoned name (returns a global float constant)
extern float real_bf800000;

float IngredientItem_GetSkillUseModifierUseDefaultValue()
{
    return real_bf800000;
}

// @f4 0x140077110  shared/magic/IngredientItem.h:89
class IngredientItem;

unsigned int IngredientItem_GetSpellType(const IngredientItem*)
{
    return 0x8u;
}

// @f4 0x140077120  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_int64_Hash {
void BSCRC32_GenerateCRC_uint64(void*, void*, int);
uint32_t BSTScatterTableDefaultHashPolicy_unsigned_int64_Hash(void*, void** aKey)
{
    uint32_t out;
    BSCRC32_GenerateCRC_uint64(&out, *aKey, 0);
    return out;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_unsigned_int64_Hash

// @f4 0x1400771c0  shared/magic/IngredientItem.h:84
struct FakeVtbl { void* pad[128]; void* (*vf)(void*); };
struct S { FakeVtbl* vtbl; };
uint32_t IngredientItem_IsFood(S* self)
{
    void* p = self->vtbl->vf(self);
    return (*(uint8_t*)((char*)p + 4) >> 1) & 1;
}

// @f4 0x1400771e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy {
void BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy

// @f4 0x1400771f0  bscore/BSTScatterTable.h:77
// Returns the object pointer unchanged.
void* BSTScatterTableEntry_QKey_uint64_BSTSetKeyValuePolicy(void* object)
{
    return object;
}

// @f4 0x140077200  bscore/bstset.h:32
// Returns the object pointer unchanged.
void* BSTSetKeyValuePolicy_unsigned_int64_unsigned_int64_QKey(void* object)
{
    return object;
}

// @f4 0x140077210  bscore/bstset.h:91
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize_uint64(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x140077220  bscore/BSTScatterTable.h:1243
// src: reasoned name (returns the difference between two counters stored four
// bytes apart in the same object)
struct CountPair
{
    int unk00;
    int unk04;
    int unk08;
};

int BSTScatterTableBase_QSizeImpl_uint64_BSTSetKeyValuePolicy(CountPair* counts)
{
    return counts->unk04 - counts->unk08;
}

// @f4 0x140077230  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy[];

void* BSTScatterTableKernel_QTerminatorAddr_uint64_BSTSetKeyValuePolicy()
{
    return BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy;
}

// @f4 0x140077240  bscore/BSTScatterTable.h:78
// Returns the object pointer unchanged.
void* BSTScatterTableEntry_QValue_uint64_BSTSetKeyValuePolicy(void* object)
{
    return object;
}

// @f4 0x140077250  bscore/bstset.h:33
// Returns the object pointer unchanged.
void* BSTSetKeyValuePolicy_unsigned_int64_unsigned_int64_QValue(void* object)
{
    return object;
}

// @f4 0x140077260  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140077370  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140077510  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1429a41f0  shared/magic/IngredientItem.cpp:48
namespace ns_init_IngredientItem_iIngredientAlchemyUses {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char IngredientItem_iIngredientAlchemyUses[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_IngredientItem_iIngredientAlchemyUses();
int atexit_atonexit(void (*callback)());

// src: string iIngredientAlchemyUses; registers the game setting and its exit handler.
int RegisterIIngredientAlchemyUses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(IngredientItem_iIngredientAlchemyUses);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_IngredientItem_iIngredientAlchemyUses);
}
}   // namespace ns_init_IngredientItem_iIngredientAlchemyUses

// @f4 0x1429a4250  shared/magic/IngredientItem.cpp:47
namespace ns_init_IngredientItem_iIngredientUseEffectThreshold {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char IngredientItem_iIngredientUseEffectThreshold[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_IngredientItem_iIngredientUseEffectThreshold();
int atexit_atonexit(void (*callback)());

// src: string iIngredientUseEffectThreshold; registers the game setting and its exit handler.
int RegisterIIngredientUseEffectThreshold() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(IngredientItem_iIngredientUseEffectThreshold);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_IngredientItem_iIngredientUseEffectThreshold);
}
}   // namespace ns_init_IngredientItem_iIngredientUseEffectThreshold

// @f4 0x1429a42b0  shared/magic/IngredientItem.cpp:49
namespace ns_init_IngredientItem_iIngredientWortcraftUses {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char IngredientItem_iIngredientWortcraftUses[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_IngredientItem_iIngredientWortcraftUses();
int atexit_atonexit(void (*callback)());

// src: string iIngredientWortcraftUses; registers the game setting and its exit handler.
int RegisterIIngredientWortcraftUses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(IngredientItem_iIngredientWortcraftUses);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_IngredientItem_iIngredientWortcraftUses);
}
}   // namespace ns_init_IngredientItem_iIngredientWortcraftUses

// @f4 0x1429a4310  shared/magic/IngredientItem.cpp:44
namespace ns_init_KnownFailures {
void atexit_KnownFailures();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_KnownFailures()
{
    return atexit_atonexit(atexit_KnownFailures);
}
}   // namespace ns_init_KnownFailures

// @f4 0x1429a4390  shared/magic/IngredientItem.cpp:56
// Registers the IngredientItem concrete object-form factory at startup.
extern "C" {
    extern void* sIngredientFactory;
    extern char ConcreteObjectFormFactory_IngredientItem_33_5_1_vftable[];
    void IFormFactory_RegisterFormFactory(char aFormType, void* aSlot);
    void atexit_sIngredientFactory();
    void atexit_atonexit(void (*aFactory)());
}

void init_sIngredientFactory() {
    IFormFactory_RegisterFormFactory(0x21, &sIngredientFactory);
    sIngredientFactory = ConcreteObjectFormFactory_IngredientItem_33_5_1_vftable;
    atexit_atonexit(&atexit_sIngredientFactory);
}

// @f4 0x142b53180
namespace ns_atexit_IngredientItem_iIngredientAlchemyUses {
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

// The game setting "iIngredientAlchemyUses".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientAlchemyUses;

// Exit-time destructor of the game setting "iIngredientAlchemyUses".  src: STRING "iIngredientAlchemyUses" (the setting's key)
void DestroyGameSetting_iIngredientAlchemyUses()
{
    IngredientItem_iIngredientAlchemyUses.~SettingT();
}
}   // namespace ns_atexit_IngredientItem_iIngredientAlchemyUses

// @f4 0x142b531c0
namespace ns_atexit_IngredientItem_iIngredientUseEffectThreshold {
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

// The game setting "iIngredientUseEffectThreshold".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientUseEffectThreshold;

// Exit-time destructor of the game setting "iIngredientUseEffectThreshold".  src: STRING "iIngredientUseEffectThreshold" (the setting's key)
void DestroyGameSetting_iIngredientUseEffectThreshold()
{
    IngredientItem_iIngredientUseEffectThreshold.~SettingT();
}
}   // namespace ns_atexit_IngredientItem_iIngredientUseEffectThreshold

// @f4 0x142b53200
namespace ns_atexit_IngredientItem_iIngredientWortcraftUses {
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

// The game setting "iIngredientWortcraftUses".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientWortcraftUses;

// Exit-time destructor of the game setting "iIngredientWortcraftUses".  src: STRING "iIngredientWortcraftUses" (the setting's key)
void DestroyGameSetting_iIngredientWortcraftUses()
{
    IngredientItem_iIngredientWortcraftUses.~SettingT();
}
}   // namespace ns_atexit_IngredientItem_iIngredientWortcraftUses

// @f4 0x142b53240
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KnownFailures_at_8;
void BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy(void *object);

void atexit_KnownFailures() { BSTScatterTableBase_dtor_uint64_BSTSetKeyValuePolicy(&KnownFailures_at_8); }

// @f4 0x142b53290
namespace ns_atexit_sIngredientFactory {
class IngredientItem;

void IFormFactory_UnregisterFormFactory(uint8_t formType);

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void IFormFactory_dtor(IFormFactory* factory);

// src: RTTI
template <class T, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(FormType));
        IFormFactory_dtor(this);
    }
    virtual void unk00();
};

typedef ConcreteFormFactory<IngredientItem, 33> IngredientFactory;

extern IngredientFactory sIngredientFactory;

// Start-up initialiser: constructs the factory for ingredient forms (form type 0x21) in its static storage.
void atexit_sIngredientFactory()
{
    sIngredientFactory.ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory();
}
}   // namespace ns_atexit_sIngredientFactory
