// Functions of shared/formcomponents/TESLeveledList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/ArrayEqualFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "shared/Member8_Object.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "shared/Form.h"
#include "types/ScrapHeap.h"
#include "types/ContainerItemExtra.h"
#include "types/BGSKeyword.h"
#include "types/TESLeveledList.h"
#include "enums/BSContainer.h"

// @f4 0x14015b170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLeveledList_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLeveledList_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLeveledList_lambda_3917b636_operator_call

// @f4 0x14015b1c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLeveledList_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x14015b230  bsmain/Setting.h:704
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

int TESLeveledList_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14015b290  bsmain/Setting.h:728
namespace ns_TESLeveledList_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESLeveledList_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_TESLeveledList_lambda_8070c6ed_operator_call

// @f4 0x14015b2d0  shared/formcomponents/TESLeveledList.cpp:1389
namespace ns_INSTANCE_FILTER_operator_assign {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Arg1 k8;
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Object k8;
};

void BSTArray_CopyTo_BGSKeyword_uint(void*, void*);

Object* INSTANCE_FILTER_operator_assign(Object* apThis, Arg1* arSource)
{
	apThis->u0 = arSource->u0;
	apThis->u4 = (unsigned char)arSource->u4;
	apThis->u5 = (unsigned char)arSource->u5;
	BSTArray_CopyTo_BGSKeyword_uint(&arSource->k8, &apThis->k8);
	apThis->u6 = (unsigned char)arSource->u6;
	return apThis;
}
}   // namespace ns_INSTANCE_FILTER_operator_assign

// @f4 0x14015b320  shared/formcomponents/TESLeveledList.cpp:1401
namespace ns_INSTANCE_FILTER_operator_eq {
extern "C" bool CompareArrays_BSTTuple(const void* a, const void* b);

struct INSTANCE_FILTER_operator_eq_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

extern "C" bool INSTANCE_FILTER_operator_eq(const INSTANCE_FILTER_operator_eq_Struct* self, const INSTANCE_FILTER_operator_eq_Struct* arComp)
{
    if (self->unk00 != arComp->unk00)
        goto fail;
    if (self->unk04 != arComp->unk04)
        goto fail;
    if (self->unk05 != arComp->unk05)
        goto fail;
    if (self->unk06 != arComp->unk06)
        goto fail;
    if (!CompareArrays_BSTTuple(reinterpret_cast<const uint8_t*>(self) + 8, reinterpret_cast<const uint8_t*>(arComp) + 8))
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_INSTANCE_FILTER_operator_eq

// @f4 0x14015b370  shared/formcomponents/TESLeveledList.cpp:1413
namespace ns_INSTANCE_FILTER_AddKeywordChance {
class BGSKeyword;

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};


template <class T, class Alloc>
struct BSTArray {
    void* allocator;
    T* items;
    void* reserved;
    unsigned int count;

    template <class K, class V>
    unsigned int Add(K key, V value);
};

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator> KeywordChanceA;

    void AddKeywordChance(BGSKeyword* apKeyword, unsigned int auiChance);
};

// src: PC_PDB_2019 0x14015b370
void INSTANCE_FILTER::AddKeywordChance(BGSKeyword* apKeyword, unsigned int auiChance)
{
    BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator>* array = &KeywordChanceA;
    int foundIndex = -1;
    unsigned int count = array->count;
    for (unsigned int i = 0; i < count; ++i) {
        if (foundIndex != -1)
            break;
        if (apKeyword == array->items[i].first)
            foundIndex = static_cast<int>(i);
    }
    if (foundIndex != -1)
        return;
    array->Add<BGSKeyword*, unsigned int>(apKeyword, auiChance);
}
}   // namespace ns_INSTANCE_FILTER_AddKeywordChance

// @f4 0x14015b3d0  shared/formcomponents/TESLeveledList.cpp:1426
namespace ns_INSTANCE_FILTER_GetKeywordChance {
// src: PC_PDB_2019 0x14015b3d0
// Shared/FormComponents/TESLeveledList.cpp

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t uiIndex) const { return static_cast<T*>(pBuffer)[uiIndex]; }

    template <class K>
    uint32_t GetIndexOfKey(const K& kKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (kKey == (*this)[i].first)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class TESFile;

// TESForm, only the members this function reads.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    bool GetFormFlag15() const { return ((uiFormFlags >> 15) & 1) != 0; }

    TESFile** pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class BGSKeyword : public TESForm
{
};

extern const unsigned int iDefaultLLKeywordChance_uValue_str;  // the default keyword chance

struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

unsigned int INSTANCE_FILTER::GetKeywordChance(BGSKeyword* apKeyword) const
{
    unsigned int uiChance = 0;
    if (apKeyword)
    {
        uint32_t uiIndex = KeywordChanceA.GetIndexOfKey(apKeyword);
        if (uiIndex != (uint32_t)-1)
            uiChance = KeywordChanceA[uiIndex].second;
        else if (!apKeyword->GetFormFlag15())
            uiChance = iDefaultLLKeywordChance_uValue_str;
    }
    return uiChance;
}
}   // namespace ns_INSTANCE_FILTER_GetKeywordChance

// @f4 0x14015b460  shared/formcomponents/TESLeveledList.cpp:1377
namespace ns_CALCED_OBJECT_operator_assign {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x18];
};

struct Member38_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Arg1 k18;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	unsigned char u36;
	char pad37[0x1];
	Member38_Arg1 k38;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	unsigned char u36;
	char pad37[0x1];
	Member38_Object k38;
};

void ContainerItemExtra_Copy(void*, void*);
void BSTArray_CopyTo_BGSKeyword_uint(void*, void*);

Object* CALCED_OBJECT_operator_assign(Object* apThis, Arg1* aC)
{
	apThis->u0 = aC->u0;
	apThis->u8 = aC->u8;
	apThis->u10 = aC->u10;
	ContainerItemExtra_Copy(&apThis->k18, &aC->k18);
	apThis->u30 = aC->u30;
	apThis->u34 = (unsigned char)aC->u34;
	apThis->u35 = (unsigned char)aC->u35;
	BSTArray_CopyTo_BGSKeyword_uint(&aC->k38, &apThis->k38);
	apThis->u36 = (unsigned char)aC->u36;
	return apThis;
}
}   // namespace ns_CALCED_OBJECT_operator_assign

// @f4 0x14015b560  shared/formcomponents/TESLeveledList.cpp:1365
namespace ns_LEVELED_OBJECT_Swap {

// The thread's memory context id.
extern __declspec(thread) volatile uint32_t etMemContextS;

struct LEVELED_OBJECT {
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint16_t sCount;
    uint16_t sLevel;
    uint8_t cChanceNone;

    LEVELED_OBJECT(const LEVELED_OBJECT& o) : pForm(o.pForm), pItemExtra(o.pItemExtra), sCount(o.sCount), sLevel(o.sLevel), cChanceNone(o.cChanceNone) {}
    LEVELED_OBJECT& operator=(const LEVELED_OBJECT& o)
    {
        pForm = o.pForm;
        sCount = o.sCount;
        sLevel = o.sLevel;
        cChanceNone = o.cChanceNone;
        pItemExtra = o.pItemExtra;
        return *this;
    }

    void Swap(LEVELED_OBJECT& arObj);
};

// src: PC_PDB_2019 0x14015b560
void LEVELED_OBJECT::Swap(LEVELED_OBJECT& arObj)
{
    LEVELED_OBJECT temp(*this);
    *this = arObj;
    arObj = temp;
    uint32_t context = etMemContextS;
    etMemContextS = context;
}
}   // namespace ns_LEVELED_OBJECT_Swap

// @f4 0x14015b610  shared/formcomponents/TESLeveledList.cpp:67
namespace ns_TESLeveledList_ctor {
struct TESLeveledList
{
	void** pVtable;
	unsigned __int64 pChanceGlobal;
	unsigned __int64 pKeywordChanceA;
	unsigned __int64 pLeveledListA;
	unsigned __int64 pScriptAddedListA;
	unsigned int u28;
	unsigned char cMaxUseAllCount;
};
extern void* TESLeveledList_vftable[];

TESLeveledList* TESLeveledList_ctor(TESLeveledList* apThis)
{
	apThis->pVtable = TESLeveledList_vftable;
	apThis->pLeveledListA = 0;
	apThis->u28 = 0;
	apThis->cMaxUseAllCount = 0;
	apThis->pScriptAddedListA = 0;
	apThis->pChanceGlobal = 0;
	apThis->pKeywordChanceA = 0;
	return apThis;
}
}   // namespace ns_TESLeveledList_ctor

// @f4 0x14015b640  shared/formcomponents/TESLeveledList.cpp:78
namespace ns_TESLeveledList_dtor {
extern void* TESLeveledList_vftable[];
extern void* BaseFormComponent_vftable[];
void TESLeveledList_ClearDataComponent(void* apThis);

void TESLeveledList_dtor(void** apThis)
{
	*apThis = TESLeveledList_vftable;
	TESLeveledList_ClearDataComponent(apThis);
	*apThis = BaseFormComponent_vftable;
}
}   // namespace ns_TESLeveledList_dtor

// @f4 0x14015b670  shared/formcomponents/TESLeveledList.cpp:87
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields18And28And2CAnd20And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    fields[44] = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
}

// @f4 0x14015b690  shared/formcomponents/TESLeveledList.cpp:105
namespace ns_TESLeveledList_ClearDataComponent {
class TESGlobal;
class TESLeveledList;

template <class Key, class Value> struct BSTTuple;

namespace BGSTypedFormValuePair {
union SharedVal;
typedef BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator> FormValues;
void Clear(FormValues*& values);
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, uint64_t key, unsigned int seed);
}

static inline unsigned int HashLeveledList(const TESLeveledList* list)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(list), 0);
    return hash;
}

struct LeveledListCacheEntry
{
    const TESLeveledList* key;
    void* value;
    LeveledListCacheEntry* next;
};

extern LeveledListCacheEntry* AllSpecialChanceGlobalsMap_pTable;
extern unsigned int AllSpecialChanceGlobalsMap_uiSize;
extern LeveledListCacheEntry* AllSpecialChanceGlobalsMap_pTerminator;
extern unsigned int AllSpecialChanceGlobalsMap_uiFree;

class TESLeveledList
{
public:
    virtual void ClearDataComponent();
    void FreeLeveledList();

private:
    TESGlobal* pChanceGlobal;
    BGSTypedFormValuePair::FormValues* pKeywordChanceA;
};

// src: PC_PDB_2019 0x14015b690
void TESLeveledList::ClearDataComponent()
{
    FreeLeveledList();

    const unsigned int hash = HashLeveledList(this);
    LeveledListCacheEntry* buckets = AllSpecialChanceGlobalsMap_pTable;
    if (buckets) {
        LeveledListCacheEntry* entry = &buckets[hash & (AllSpecialChanceGlobalsMap_uiSize - 1)];
        if (entry->next) {
            LeveledListCacheEntry* end = AllSpecialChanceGlobalsMap_pTerminator;
            LeveledListCacheEntry* previous = nullptr;
            do {
                if (entry->key == this) {
                    LeveledListCacheEntry* next = entry->next;
                    if (next == end) {
                        if (previous)
                            previous->next = end;
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = nullptr;
                    }
                    ++AllSpecialChanceGlobalsMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != end);
        }
    }

    return BGSTypedFormValuePair::Clear(pKeywordChanceA);
}
}   // namespace ns_TESLeveledList_ClearDataComponent

// @f4 0x14015b770  shared/formcomponents/TESLeveledList.cpp:117
namespace ns_TESLeveledList_GetChanceNone {
// The chance of none: the value of the chance global when there is one, else the stored chance.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h and TESForms.h.
class TESGlobal
{
public:
    unsigned char unknown000[0x30];
    float value;
};

// src: RTTI (TESLeveledList); the target is its GetChanceNone (src: CommonLibF4 FormComponents.h, slot 07).
class TESLeveledList
{
public:
    virtual ~TESLeveledList();

    uint8_t GetChanceNone() const;

    TESGlobal* chanceGlobal;
    unsigned char unknown010[0x1A];
    uint8_t chanceNone;
    uint8_t llFlags;
};

uint8_t TESLeveledList::GetChanceNone() const
{
    if (chanceGlobal)
        return static_cast<uint8_t>(chanceGlobal->value);
    return chanceNone;
}
}   // namespace ns_TESLeveledList_GetChanceNone

// @f4 0x14015b790  shared/formcomponents/TESLeveledList.cpp:128
namespace ns_TESLeveledList_SetChanceNone {
// Stand-in for the owner class until include/ defines it.
struct TESLeveledList {
    uint8_t unknown0[42];
    bool cChanceNone;
    void SetChanceNone(bool value);
};

// Stores the incoming value into the object's field.
void TESLeveledList::SetChanceNone(bool acChance) { cChanceNone = acChance; }
}   // namespace ns_TESLeveledList_SetChanceNone

// @f4 0x14015b7a0  shared/formcomponents/TESLeveledList.cpp:137
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; short f028; char f02a;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x2b
bool TESLeveledList_GetCalcAllBelow(Self* self)
{
    if (self->value & 1)
        return true;
    return false;
}

// @f4 0x14015b7b0  shared/formcomponents/TESLeveledList.cpp:147
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x1;
    } else {
        fields[43] &= ~0x1;
    }
}

// @f4 0x14015b7d0  shared/formcomponents/TESLeveledList.cpp:159
namespace ns_TESLeveledList_GetMultCalc {
// Tells whether the leveled list calculates for each item: list flag bit 1.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h and TESForms.h.
class TESGlobal
{
public:
    unsigned char unknown000[0x30];
    float value;
};

// src: RTTI (TESLeveledList); the target is its GetMultCalc (src: CommonLibF4 FormComponents.h, slot 08).
class TESLeveledList
{
public:
    virtual ~TESLeveledList();

    bool GetMultCalc() const;

    TESGlobal* chanceGlobal;
    unsigned char unknown010[0x1A];
    uint8_t chanceNone;
    uint8_t llFlags;
};

bool TESLeveledList::GetMultCalc() const
{
    return ((llFlags >> 1) & 1) ? true : false;
}
}   // namespace ns_TESLeveledList_GetMultCalc

// @f4 0x14015b7e0  shared/formcomponents/TESLeveledList.cpp:169
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x2;
    } else {
        fields[43] &= ~0x2;
    }
}

// @f4 0x14015b800  shared/formcomponents/TESLeveledList.cpp:180
struct Flags
{
	char pad00[0x2b];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool TESLeveledList_GetUseAll(const Flags* apThis)
{
	return apThis->ucField;
}

// @f4 0x14015b810  shared/formcomponents/TESLeveledList.cpp:190
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x4;
    } else {
        fields[43] &= ~0x4;
    }
}

// @f4 0x14015b830  shared/formcomponents/TESLeveledList.cpp:1444
// src: RTTI (class key)
class TESGlobal;

// src: RTTI (class key)

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the leveled list to its global hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpecialGlobalEntry {
    const TESLeveledList* key;
    TESGlobal* value;
    SpecialGlobalEntry* next;
};

// A hash table from leveled list to its global.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpecialGlobalMap {
    SpecialGlobalEntry* Find(const TESLeveledList* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpecialGlobalEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SpecialGlobalEntry* sentinel;
    uint64_t pad20;
    SpecialGlobalEntry* entries;
};

// The leveled list to its global table.  src: reasoned (read by the getter below)
extern SpecialGlobalMap AllSpecialChanceGlobalsMap;


// The global that this leveled list uses for its special count, or none.  src: modding community (Buffout 4 PDB)
TESGlobal* TESLeveledList::GetSpecialGlobal() const
{
    TESGlobal* result = 0;
    SpecialGlobalEntry* entry = AllSpecialChanceGlobalsMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}

// @f4 0x14015b8b0  shared/formcomponents/TESLeveledList.cpp:1452
namespace ns_TESLeveledList_SetSpecialGlobal {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESGlobal;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESLeveledList;

typedef BSTScatterTableTraits<const TESLeveledList*, TESGlobal*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESLeveledList*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESLeveledList*, TESGlobal*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> AllSpecialChanceGlobalsMap_at_8;        // TESLeveledList -> special global

// src: PC_PDB_2019
class TESLeveledList
{
public:
    void SetSpecialGlobal(TESGlobal* apGlobal);
};

// src: PC_PDB_2019 0x14015b8b0
void TESLeveledList::SetSpecialGlobal(TESGlobal* apGlobal)
{
    if (apGlobal)
        AllSpecialChanceGlobalsMap_at_8.SetAt(this, apGlobal);
    else
        AllSpecialChanceGlobalsMap_at_8.Remove(this);
}
}   // namespace ns_TESLeveledList_SetSpecialGlobal

// @f4 0x14015ba20  shared/formcomponents/TESLeveledList.cpp:428
uint64_t BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(uint64_t, uint64_t);

uint64_t TESLeveledList_AddKeywordChancesToInstanceFilter(uint64_t self, uint64_t arFilter)
{
    uint64_t outputValue1;
    outputValue1 = arFilter;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t callResult1 = BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(reinterpret_cast<uintptr_t>(&outputValue1), value2);
    return callResult1;
}

// @f4 0x14015c850  shared/formcomponents/TESLeveledList.cpp:282
namespace ns_TESLeveledList_AppendPointerToScriptAddedList {
struct LEVELED_OBJECT;
class MemoryManager  // src: RTTI
{
public:
	void UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
	void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

struct ListItem
{
	static void* operator new[](size_t a_size) { return GetMemoryManager().Allocate(a_size, 0, false); }
	static void operator delete[](void* a_memory) { GetMemoryManager().Deallocate(a_memory, false); }

	void* item;
};

class TESLeveledList
{
public:
	void TESLeveledList_AppendPointerToScriptAddedList(LEVELED_OBJECT* a_item);

	uint8_t   unk00[0x20];
	ListItem* pScriptAddedListA;  // 20
	uint8_t   count;  // 28
};

void TESLeveledList::TESLeveledList_AppendPointerToScriptAddedList(LEVELED_OBJECT* apObj)
{
	ListItem* old = pScriptAddedListA;
	ListItem* grown = new ListItem[count + 1];
	if (old) {
		uint32_t oldSize = count * static_cast<uint32_t>(sizeof(ListItem));
		memcpy_s(grown, oldSize + sizeof(ListItem), old, oldSize);
	}
	grown[count].item = apObj;
	++count;
	pScriptAddedListA = grown;
	delete[] old;
}
}   // namespace ns_TESLeveledList_AppendPointerToScriptAddedList

// @f4 0x14015cbd0  shared/formcomponents/TESLeveledList.cpp:748
namespace ns_TESLeveledList_CombineCalcedObjects {
struct Entry
{
	uint64_t a;          // 0x00
	uint64_t b;          // 0x08
	uint32_t c;          // 0x10
	char pad14[4];
	char d[0x18];        // 0x18
	char e[0x28];        // 0x30
};

struct Array
{
	uint64_t header;           // 0x00
	Entry* data;     // 0x08
	uint32_t capacity;         // 0x10
	char pad14[4];
	uint32_t size;             // 0x18
};

struct Owner
{
	void TESLeveledList_AddCalcedObject(uint64_t a, uint32_t c, void* d, void* e, uint64_t b);
	void TESLeveledList_CombineCalcedObjects(Array* arr);
};

void Owner::TESLeveledList_CombineCalcedObjects(Array* arInCont)
{
	for (uint32_t i = 0; i < arInCont->size; ++i)
	{
		Entry* e = &arInCont->data[i];
		TESLeveledList_AddCalcedObject(e->a, e->c, e->d, e->e, e->b);
	}
}
}   // namespace ns_TESLeveledList_CombineCalcedObjects

// @f4 0x14015d1b0  shared/formcomponents/TESLeveledList.cpp:386
namespace ns_TESLeveledList_GetFormAsLeveledList {
// src: PC_PDB_2019 0x14015d1b0

class TESForm
{
public:
    char cPad0[0x1a];
    unsigned char ucFormType;
    char cPad1[0x68 - 0x1b];
};

class TESLeveledList
{
public:
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);
};

TESLeveledList* TESLeveledList::GetFormAsLeveledList(TESForm* apForm)
{
    if (apForm != 0)
    {
        const unsigned int uiFormType = apForm->ucFormType;

        switch (uiFormType)
        {
        case 0x2e:
            return (TESLeveledList*)((char*)apForm + 0x68);

        case 0x38:
            return (TESLeveledList*)((char*)apForm + 0x68);

        case 0x55:
            return (TESLeveledList*)((char*)apForm + 0x68);
        }
    }
    else
    {
        return 0;
    }

    return 0;
}
}   // namespace ns_TESLeveledList_GetFormAsLeveledList

// @f4 0x14015d490  shared/formcomponents/TESLeveledList.cpp:1301
namespace ns_TESLeveledList_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* item, uint32_t a);

struct TESLeveledList {
    uint8_t unk00[0x20];
    void** pScriptAddedListA;
    uint8_t ucScriptListCount;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct Item {
    uint8_t unk00[0x10];
    uint16_t u10;
    uint16_t u12;
};

extern "C" void TESLeveledList_SaveGame(TESLeveledList* src, BGSSaveFormBuffer* apSaveGameBuffer)
{
    if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apSaveGameBuffer) + 0x1b) & 0x80000000U) == 0) {
        return;
    }

    uint8_t first = src->ucScriptListCount;
    uint32_t idx = apSaveGameBuffer->iBufferPosition + 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = first;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t i = 0;
    if (src->ucScriptListCount > 0) {
        do {
            void** items = src->pScriptAddedListA;
            Item* item = reinterpret_cast<Item*>(items[i]);
            BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, *reinterpret_cast<void**>(item), 0);

            items = src->pScriptAddedListA;
            item = reinterpret_cast<Item*>(items[i]);
            uint32_t idx2 = apSaveGameBuffer->iBufferPosition + 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint16_t u122 = item->u12;
            if (idx2 > apSaveGameBuffer->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx2);
            }
            *reinterpret_cast<uint16_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u122;
            apSaveGameBuffer->iBufferPosition = idx2;

            items = src->pScriptAddedListA;
            item = reinterpret_cast<Item*>(items[i]);
            uint32_t idx3 = apSaveGameBuffer->iBufferPosition + 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint16_t u102 = item->u10;
            if (idx3 > apSaveGameBuffer->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx3);
            }
            *reinterpret_cast<uint16_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u102;
            apSaveGameBuffer->iBufferPosition = idx3;

            ++i;
        } while (i < src->ucScriptListCount);
    }
}
}   // namespace ns_TESLeveledList_SaveGame

// @f4 0x14015d5a0  shared/formcomponents/TESLeveledList.cpp:1317
namespace ns_TESLeveledList_LoadGame {
struct SavedForm;

struct BGSLoadFormData
{
    uint32_t iFormID;
    uint32_t uiDataSize;
    void* owningPlugin;
    SavedForm* pForm;
    uint32_t iChangeFlags;
    uint32_t iOldChangeFlags;
    uint8_t resolutionFlags;
};

struct BGSLoadFormBuffer
{
    void* operations;
    const uint8_t* Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t chunkSize;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    BGSLoadFormData owner;
};

class TESGlobal;
class LEVELED_OBJECT;
struct TESLeveledList
{
    void* operations;
    TESGlobal* pChanceGlobal;
    void* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    void* pScriptAddedListA;
    uint8_t ucScriptListCount;
    void LoadGame(BGSLoadFormBuffer* stream);
};

void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList* table);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* stream, void* output, uint32_t size, uint32_t outputSize);
void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* stream, uint32_t* formId);
SavedForm* TESForm_GetFormByNumericID(uint32_t formId);
SavedForm* BGSLoadFormData_GetForm(BGSLoadFormData* reference);
void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* table, SavedForm* owner, uint16_t firstIndex,
                  uint16_t secondIndex, SavedForm* form);

void TESLeveledList::LoadGame(BGSLoadFormBuffer* stream)
{
    if (stream->owner.iChangeFlags & 0x80000000u)
    {
        if (ucScriptListCount > 0)
            TESLeveledList_RemoveAllScriptAddedLeveledObjects(this);

        uint8_t remaining = 0;
        BGSLoadGameBuffer_LoadDataEndian(stream, &remaining, sizeof(remaining), sizeof(remaining));
        while (remaining != 0)
        {
            --remaining;
            uint16_t uscount = 0;
            uint16_t uslevel = 0;
            uint32_t formId = 0;
            BGSLoadGameBuffer_LoadFormID(stream, &formId);

            SavedForm* form = TESForm_GetFormByNumericID(formId);
            BGSLoadGameBuffer_LoadDataEndian(stream, &uslevel, sizeof(uslevel), sizeof(uslevel));
            BGSLoadGameBuffer_LoadDataEndian(stream, &uscount, sizeof(uscount), sizeof(uscount));
            if (form)
                TESLeveledList_AddScriptAddedLeveledObject(this, BGSLoadFormData_GetForm(&stream->owner), uslevel, uscount, form);
        }
    }
}
}   // namespace ns_TESLeveledList_LoadGame

// @f4 0x14015d6b0  shared/formcomponents/TESLeveledList.cpp:1345
struct TESLeveledList_Revert_Item
{
    uint8_t  unk00[0x44];
    uint32_t flags; // 0x44
};

// Reasoned: handles the item only when its top flag bit is set.
struct TESLeveledList_Revert_Owner
{
    void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList_Revert_Item* item);
    void TESLeveledList_Revert(TESLeveledList_Revert_Item* item);
};

void TESLeveledList_Revert_Owner::TESLeveledList_Revert(TESLeveledList_Revert_Item* item)
{
    if (item->flags & 0x80000000)
        TESLeveledList_RemoveAllScriptAddedLeveledObjects(item);
}

// @f4 0x14015da90  shared/formcomponents/TESLeveledList.cpp:430
// Visitor step: forms of type 4 are passed to the captured target; always continues.
// src: reasoned name unknown; kept as the placeholder.


void INSTANCE_FILTER_AddKeywordChance(void* target, Form* form);

struct LocalVisitor {
    void* target;

    uint32_t TESLeveledList_lambda_41c785e8_operator_call(Form* form);
};

uint32_t LocalVisitor::TESLeveledList_lambda_41c785e8_operator_call(Form* form)
{
    if (form && form->formType == 4)
        INSTANCE_FILTER_AddKeywordChance(target, form);
    return 1;
}

// @f4 0x14015dac0  shared/formcomponents/TESLeveledList.cpp:445
namespace ns_RunEpicAdjustment {
extern float fSpecialLootMinPCLevelBase_uValue_str;
extern float fSpecialLootMinPCLevelMult_uValue_str;
extern float fSpecialLootMinZoneLevelBase_uValue_str;
extern float fSpecialLootMinZoneLevelMult_uValue_str;
extern float fSpecialLootMaxPCLevelBase_uValue_str;
extern float fSpecialLootMaxPCLevelMult_uValue_str;
extern float fSpecialLootMaxZoneLevelBase_uValue_str;
extern float fSpecialLootMaxZoneLevelMult_uValue_str;
extern float fSpecialLootWeighting_uValue_str;
extern int32_t iSpecialLootEpicKeywordChance_uValue_str;

extern BGSKeyword* EpicLootEpicKeyword_pForm;

namespace BSRandom {
    float Float0To1();
    unsigned int UnsignedInt(unsigned int aMax);
}

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond)
        : first(aFirst), second(aSecond)
    {}

    T1 first;
    T2 second;
};


class BSScrapArrayAllocator {
public:
    ScrapHeap* pAllocator;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(this->pData); }
    const T* Data() const { return static_cast<const T*>(this->pData); }

    uint32_t Find(const BGSKeyword* aKeyword) const
    {
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (aKeyword == Data()[i].first) {
                found = i;
            }
        }
        return found;
    }

    template <class A1, class A2>
    uint32_t Add(const A1& a1, const A2& a2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (&Data()[index]) T(a1, a2);
        }
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int>> KeywordChanceA;
};

// src: PC_PDB_2019 0x14015dac0
namespace {
void RunEpicAdjustment(unsigned short aPlayerLevel, int& arTargetLevel, INSTANCE_FILTER& arOutInstanceFilter)
{
    float playerLevel = static_cast<float>(aPlayerLevel);
    float targetLevel = static_cast<float>(arTargetLevel);

    float minLevel = fSpecialLootMinPCLevelMult_uValue_str * playerLevel + fSpecialLootMinPCLevelBase_uValue_str + fSpecialLootMinZoneLevelBase_uValue_str + fSpecialLootMinZoneLevelMult_uValue_str * targetLevel;
    float maxLevel = fSpecialLootMaxPCLevelMult_uValue_str * playerLevel + fSpecialLootMaxPCLevelBase_uValue_str + fSpecialLootMaxZoneLevelBase_uValue_str + fSpecialLootMaxZoneLevelMult_uValue_str * targetLevel;
    float curve = fSpecialLootWeighting_uValue_str;
    float roll = powf(BSRandom::Float0To1(), curve);
    arTargetLevel = static_cast<int>(minLevel + roll * (maxLevel - minLevel));

    if (EpicLootEpicKeyword_pForm && static_cast<int>(BSRandom::UnsignedInt(100)) < iSpecialLootEpicKeywordChance_uValue_str) {
        BGSKeyword* keyword = EpicLootEpicKeyword_pForm;
        if (arOutInstanceFilter.KeywordChanceA.Find(keyword) == 0xFFFFFFFF) {
            arOutInstanceFilter.KeywordChanceA.Add(keyword, 100u);
        }
    }
}
}
}   // namespace ns_RunEpicAdjustment

// @f4 0x14015dc60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLeveledList_lambda_880c9dca_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLeveledList_lambda_880c9dca_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLeveledList_lambda_880c9dca_operator_call

// @f4 0x14015dce0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLeveledList_lambda_f93723b7_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14015dd70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLeveledList_lambda_17daca21_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLeveledList_lambda_17daca21_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESLeveledList_lambda_17daca21_operator_call

// @f4 0x14015ddc0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLeveledList_lambda_17daca21_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x14015de40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLeveledList_lambda_eeb6b8a8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESLeveledList_lambda_eeb6b8a8_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLeveledList_lambda_eeb6b8a8_operator_call

// @f4 0x14015de60  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESLeveledList_lambda_eeb6b8a8_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14015deb0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator {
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

    uint32_t BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator(void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator

// @f4 0x14015df30  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESLeveledList: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESLeveledList(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14015df50  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESLeveledList_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x14015df70  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_BSTTuple_BGSKeyword_uint_ArrayEqualFunctor {
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x14015df70
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTTuple<BGSKeyword*, unsigned> KeywordItem;
typedef BSTArray<KeywordItem, BSScrapArrayAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, ArrayEqualFunctor<KeywordItem, KeywordItem>, BSScrapArrayAllocator, BSScrapArrayAllocator>(
    const KeywordArray&, const KeywordArray&, const ArrayEqualFunctor<KeywordItem, KeywordItem>&);
}   // namespace ns_CompareArrays_BSTTuple_BGSKeyword_uint_ArrayEqualFunctor

// @f4 0x14015dfe0  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator {
struct Element
{
    uint64_t first;             // 0x00
    uint32_t second;            // 0x08
    uint32_t pad;

    bool operator==(const Element& other) const
    {
        return first == other.first && second == other.second;
    }
};

struct Array
{
    char pad[8];
    Element* data;    // 0x08
    char pad2[0x18 - 0x10];
    uint32_t size;              // 0x18

    bool CompareArrays_BSTTuple(const Array* other) const;
};

bool Array::CompareArrays_BSTTuple(const Array* arOtherArray) const
{
    bool equal = false;
    if (arOtherArray->size == size)
    {
        equal = true;
        for (uint32_t i = 0; i < size && equal; ++i)
            equal = data[i] == arOtherArray->data[i];
    }
    return equal;
}
}   // namespace ns_CompareArrays_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator

// @f4 0x14015e050  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x14015e2b0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSTTuple_BGSKeyword {
// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// One 16-byte entry of the array.
struct Unknown_Entry {
    Unknown_Entry(const Unknown_Entry& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown_Entry& operator=(const Unknown_Entry& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

struct Unknown_Array;

void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSScrapArray of entries.
struct Unknown_Array {
    Unknown_Iterator begin()
    {
        Unknown_Entry* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown_Entry*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Entry& operator[](uint32_t index) { return static_cast<Unknown_Entry*>(allocator.data)[index]; }

    // Copies every entry of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_BGSKeyword_uint(Unknown_Array& other);

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

bool Unknown_Array::BSTArray_CopyTo_BGSKeyword_uint(Unknown_Array& arDestArray)
{
    if (arDestArray.base.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    } else {
        if (arDestArray.allocator.capacity < base.size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arDestArray.allocator;
            if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, sizeof(Unknown_Entry))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.base.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arDestArray.allocator;
                uint32_t added = arDestArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.allocator.capacity, sizeof(Unknown_Entry));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Entry(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTTuple_BGSKeyword

// @f4 0x14015e440  bscore/bstarrayalg.h:197
namespace ns_Find_uchar_BSScrapArrayAllocator {
struct Data
{
    uint8_t unknown000[8];
    uint8_t* bytes;
    uint8_t unknown010[8];
    uint32_t count;
};

int Find_uchar_BSScrapArrayAllocator(Data* arArray, uint8_t* arValue, unsigned int aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    unsigned int index = aiStartIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->bytes[index] == *arValue)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_uchar_BSScrapArrayAllocator

// @f4 0x14015e4d0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_41c785e8 {
struct Keyword
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

struct Object
{
    Keyword* keyword;
    uint32_t value;
};

struct PairArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Object* begin() const { if (!size) return 0; return (Object*)data; }
    Object* end() const { if (!size) return 0; return (Object*)data + size; }
};

struct KeywordPair
{
    Keyword* keyword;
    uint32_t value;
};

struct KeywordAlloc
{
    void* scrapHeap;
    KeywordPair* items;
    uint32_t capacity;
};

struct KeywordArray : KeywordAlloc, BSTArrayBase
{
};

struct INSTANCE_FILTER
{
    void* unk00;
    KeywordArray KeywordChanceA;
};

struct ForEachFunc
{
    INSTANCE_FILTER* holder;
};

uint32_t BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator(KeywordArray* array, Keyword* keyword, uint32_t value);

static inline void TryAdd(INSTANCE_FILTER* holder, Keyword* keyword, uint32_t value)
{
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    uint32_t itemCount = holder->KeywordChanceA.size;
    KeywordArray* array = &holder->KeywordChanceA;

    while (index < itemCount)
    {
        if (found != UINT32_MAX)
            break;
        if (keyword == array->items[index].keyword)
            found = index;
        ++index;
    }
    if (found == UINT32_MAX)
        BSTArray_Add_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator(array, keyword, value);
}

void BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(ForEachFunc* arFunc, PairArray* apPairs)
{
    if (apPairs == 0)
        return;

    for (Object& pair : *apPairs)
    {
        Keyword* keyword = pair.keyword;
        if (keyword == 0)
            continue;
        if (keyword->unk1a != 4)
            continue;

        TryAdd(arFunc->holder, keyword, pair.value);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_41c785e8

// @f4 0x14015e590  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x14015e600  bscore/bstarrayalg.h:305
bool IsInArray_uchar(uint8_t* arr, const uint8_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x18);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* buf = *reinterpret_cast<const uint8_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x14015e660  bscore/bstarrayalg.h:310
bool IsInArray_unsigned_char_BSScrapArrayAllocator_unsigned_char(uint8_t* arr, const uint8_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* buf = *reinterpret_cast<const uint8_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x14015e6c0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESLeveledList {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_TESLeveledList(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESLeveledList
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015e780  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESLeveledList(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESLeveledList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor

// @f4 0x14015e8f0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TESLeveledList(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESLeveledList_TESGlobal_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESLeveledList(table);
    }
}

// @f4 0x14015e980  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_unsigned_char_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_unsigned_char_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_unsigned_char_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_unsigned_char_ctor

// @f4 0x14015e9b0  bscore/BSScrapArray.inl:72
namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_TESLeveledList {
void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(void* apThis);

void* BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_TESLeveledList(void* apThis)
{
	BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_TESLeveledList

// @f4 0x14015e9d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_unsigned_char_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_unsigned_char_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_ctor

// @f4 0x14015ea00  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 0x14015ea00 (element type)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    BGSKeyword* first;
    uint32_t second;
};

// A BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14015ea00
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14015ea00
    Unknown* BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(const Unknown& aCopy);

    const Unknown_Tuple* begin() const
    {
        const Unknown_Tuple* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Tuple*>(pBuffer);
        }
        return first;
    }
    const Unknown_Tuple* end() const
    {
        const Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(pBuffer) + size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(pBuffer) + index) Unknown_Tuple(item);
        }
    }
};

Unknown* Unknown::BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(const Unknown& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    const Unknown_Tuple* item = aCopy.begin();
    const Unknown_Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList

// @f4 0x14015ec30  shared/formcomponents/TESLeveledList.h:94
uint64_t ContainerItemExtra_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t ContainerItemExtra_Copy(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_BGSKeyword_uint(uint64_t, uint64_t);

uint64_t CALCED_OBJECT_ctor(uint64_t self, uint64_t arCopy)
{
    ContainerItemExtra_ctor((self + 0x18));
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    *reinterpret_cast<uint16_t*>(self + 0x34) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>(self + 0x36) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x40) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x48) = 0;
    BSTArrayBase_ctor(self + 0x50);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arCopy);
    *reinterpret_cast<uint64_t*>(self) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arCopy + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arCopy + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value13;
    ContainerItemExtra_Copy(self + 0x18, arCopy + 0x18);
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arCopy + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value16;
    const uint8_t value18 = *reinterpret_cast<const uint8_t*>(arCopy + 0x34);
    *reinterpret_cast<uint8_t*>(self + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint8_t value20 = *reinterpret_cast<const uint8_t*>(arCopy + 0x35);
    *reinterpret_cast<uint8_t*>(self + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(value20));
    BSTArray_CopyTo_BGSKeyword_uint(arCopy + 0x38, self + 0x38);
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arCopy + 0x36);
    *reinterpret_cast<uint8_t*>(self + 0x36) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return self;
}

// @f4 0x14015ece0  shared/formcomponents/TESLeveledList.h:91
namespace ns_CALCED_OBJECT_ctor_TESLeveledList {
// A composite record built from a counter pair, a scaled block, a flag triple,
// an indexed block and a tail counter. The scaled block and the tail counter are
// constructed by their own entry points; the remaining members are zeroed as
// they are brought up.
//
// src: reasoned name from the member layout
void ContainerItemExtra_ctor(void* block);
void BSTArrayBase_ctor(void* block);

struct CompositeBlock {
    struct CounterPair {
        uint64_t first;
        uint64_t second;
        uint32_t count;

        CounterPair() : first(0), second(0), count(0) {}
    };

    struct ScaledBlock {
        uint64_t first;
        uint64_t second;
        float scale;

        ScaledBlock() { ContainerItemExtra_ctor(this); }
    };

    struct FlagTriple {
        uint32_t wide;
        uint16_t narrow;
        uint8_t tiny;

        FlagTriple() : wide(0), narrow(0), tiny(0) {}
    };

    struct IndexedBlock {
        uint64_t first;
        uint64_t second;
        uint32_t count;

        IndexedBlock() : first(0), second(0), count(0) {}
    };

    struct TailBlock {
        uint32_t count;

        TailBlock() { BSTArrayBase_ctor(this); }
    };

    CounterPair counters;
    ScaledBlock scaled;
    FlagTriple flags;
    IndexedBlock indexed;
    TailBlock tail;

    CompositeBlock();
};

CompositeBlock::CompositeBlock() {}
}   // namespace ns_CALCED_OBJECT_ctor_TESLeveledList

// @f4 0x14015ed30
namespace ns_INSTANCE_FILTER_ctor_INSTANCE_FILTER {
struct Arg1;
struct INSTANCE_FILTER;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Arg1 k8;
};

struct INSTANCE_FILTER
{
	unsigned int uiLevelOverride;
	unsigned char cTierStartLevel;
	unsigned char cAltLevelsPerTier;
	unsigned char bEpic;
	char pad07[0x1];
	Member8_Object k8;
};

void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(void*, void*);

INSTANCE_FILTER* INSTANCE_FILTER_ctor(INSTANCE_FILTER* apThis, Arg1* apArg1)
{
	apThis->uiLevelOverride = apArg1->u0;
	apThis->cTierStartLevel = (unsigned char)apArg1->u4;
	apThis->cAltLevelsPerTier = (unsigned char)apArg1->u5;
	apThis->bEpic = (unsigned char)apArg1->u6;
	BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(&apThis->k8, &apArg1->k8);
	return apThis;
}
}   // namespace ns_INSTANCE_FILTER_ctor_INSTANCE_FILTER

// @f4 0x14015edc0
namespace ns_BSScrapArray_unsigned_char_dtor {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_unsigned_char_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UcharArrayScrap::BSScrapArray_unsigned_char_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_unsigned_char_dtor

// @f4 0x14015edf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_unsigned_char_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_unsigned_char_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_dtor

// @f4 0x14015ee60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESLeveledList {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESLeveledList(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESLeveledList(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESLeveledList(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESLeveledList

// @f4 0x14015f000
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLeveledList {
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESLeveledList(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESLeveledList(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLeveledList

// @f4 0x14015f050
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char TESLeveledList_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void TESLeveledList_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct TESLeveledList_scalar_deleting_dtor {
    void* vptr;

    TESLeveledList_scalar_deleting_dtor(int flag);
};

TESLeveledList_scalar_deleting_dtor::TESLeveledList_scalar_deleting_dtor(int flag)
{
    vptr = TESLeveledList_vftable;
    TESLeveledList_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x14015f0c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Add {
class ScrapHeap;

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const uint8_t& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UcharArrayScrap::Add(const uint8_t& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint8_t));
    if (index != (uint32_t)-1) {
        new (&static_cast<uint8_t*>(data)[index]) uint8_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Add

// @f4 0x14015f120  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add_TESLeveledList {
// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::Add(const BSTTupleBGSKeywordUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add_TESLeveledList

// @f4 0x14015f190  bscore/BSTArray.inl:584
// Appends a copy of a_value to a scrap-heap array of 0x58-byte elements; returns the new element's index, or -1 when
// the array could not grow.

struct ArrayElement58
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
};

struct ScrapElementArray
{
	void BSTArray_ConstructItems_CALCED_OBJECT(uint32_t a_index, uint32_t a_count, const ArrayElement58& a_value);
	uint32_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Add(const ArrayElement58& a_value);

	BSScrapArrayAllocator allocator;  // 00
	BSTArrayBase base;                // 18
};

uint32_t ScrapElementArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_Add(const ArrayElement58& a_value)
{
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(ArrayElement58));
	if (index != (uint32_t)-1)
		BSTArray_ConstructItems_CALCED_OBJECT(index, 1, a_value);
	return index;
}

// @f4 0x14015f200  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_AddUninitialized {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UcharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(uchar) */);
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14015f240  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESLeveledList {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSKeyword(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace ns_BSTArray_AddUninitialized_TESLeveledList

// @f4 0x14015f280  bscore/BSTArray.inl:731
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_AddUninitialized {
struct CALCED_OBJECT;  // CALCED_OBJECT
class ScrapHeap;

// BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>
struct CALCED_OBJECTArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CALCED_OBJECTArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(CALCED_OBJECT) */);
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14015f2c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESLeveledList {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList*, TESGlobal*>>
struct TESLeveledListTESGlobalEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESLeveledList(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLeveledListTESGlobalEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESLeveledList(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESLeveledListTESGlobalEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESLeveledList

// @f4 0x14015f310  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_unsigned_char_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_unsigned_char_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Clear

// @f4 0x14015f370  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESLeveledList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESLeveledList(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESLeveledList

// @f4 0x14015f3e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESLeveledList_TESGlobal_TESLeveledList_2

// @f4 0x14015f440  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESLeveledList {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESLeveledList(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESLeveledList

// @f4 0x14015f4f0  shared/formcomponents/TESLeveledList.h:204
int TESLeveledList_GetMaxLevelDifference()
{
    return 0;
}

// @f4 0x14015f500  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESLeveledList {
// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableKernel for keys TESLeveledList* and values TESGlobal*: the counts of a hash table.
struct TESLeveledListTESGlobalEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* BSTScatterTableKernel_GetNewEntry_TESLeveledList(TESLeveledListTESGlobalEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntryKernel::BSTScatterTableKernel_GetNewEntry_TESLeveledList(TESLeveledListTESGlobalEntry* apTable)
{
    TESLeveledListTESGlobalEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESLeveledList

// @f4 0x14015f560  shared/formcomponents/TESLeveledList.h:205
// TESLeveledList virtual slot 10 (src: RTTI): a stub that always reports zero.
int TESLeveledList_GetOverrideName()
{
    return 0;
}

// @f4 0x14015f570  bscore/BSTScatterTable.h:1634
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESLeveledList_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x14015f5e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_TESLeveledList {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_TESLeveledList(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_TESLeveledList

// @f4 0x14015f640  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_TESLeveledList()
{
}

// @f4 0x14015f650  shared/tesforms/objects/TESObjectWEAP.h:999
struct TESObjectWEAP_QAddAmmoList_Item
{
    uint8_t unk00[0x60];
    void*    value; // 0x60
};

// Reasoned: the item's value, or this object's default (0x1f8) without an item.
struct TESObjectWEAP_QAddAmmoList_Owner
{
    void* TESObjectWEAP_QAddAmmoList(const TESObjectWEAP_QAddAmmoList_Item* item) const;

    uint8_t unk000[0x1f8];
    void*    defaultValue; // 0x1f8
};

void* TESObjectWEAP_QAddAmmoList_Owner::TESObjectWEAP_QAddAmmoList(const TESObjectWEAP_QAddAmmoList_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}

// @f4 0x14015f670  bscore/BSTArray.inl:367
namespace ns_BSTArray_QAllocSize_BGSKeyword {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize_BGSKeyword(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_QAllocSize_BGSKeyword

// @f4 0x14015f680  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESLeveledList_TESGlobal_QKey(void* self) { return self; }

// @f4 0x14015f690  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESLeveledList(void* self) { return self; }

// @f4 0x14015f6a0  shared/formcomponents/TESLeveledList.h:200
namespace ns_TESLeveledList_QKeywordChanceData {
struct TESLeveledList {
    uint64_t unk00;
    uint64_t pChanceGlobal;
    void* pKeywordChanceA;
    void* QKeywordChanceData();
};

void* TESLeveledList::QKeywordChanceData() {
    return pKeywordChanceA;
}
}   // namespace ns_TESLeveledList_QKeywordChanceData

// @f4 0x14015f6b0  shared/formcomponents/TESLeveledList.h:193
namespace ns_TESLeveledList_QLeveledListSize {
struct TESLeveledList {
    uint64_t unk00;
    uint64_t pChanceGlobal;
    uint64_t pKeywordChanceA;
    uint64_t pLeveledListA;
    uint64_t pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    unsigned int QLeveledListSize();
};

unsigned int TESLeveledList::QLeveledListSize() {
    return ucBaseListCount;
}
}   // namespace ns_TESLeveledList_QLeveledListSize

// @f4 0x14015f6c0  shared/formcomponents/TESLeveledList.h:197
// Largest value this record's byte-sized field can hold.
uint32_t TESLeveledList_QMaxListIndex()
{
    return 0xff;
}

// @f4 0x14015f6d0  shared/formcomponents/TESLeveledList.h:195
namespace ns_TESLeveledList_QScriptAddedListSize {
struct TESLeveledList {
    uint64_t unk00;
    uint64_t pChanceGlobal;
    uint64_t pKeywordChanceA;
    uint64_t pLeveledListA;
    uint64_t pScriptAddedListA;
    uint8_t ucScriptListCount;
    unsigned int QScriptAddedListSize();
};

unsigned int TESLeveledList::QScriptAddedListSize() {
    return ucScriptListCount;
}
}   // namespace ns_TESLeveledList_QScriptAddedListSize

// @f4 0x14015f6e0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESLeveledList[];

void* BSTScatterTableKernel_QTerminatorAddr_TESLeveledList()
{
    return BSTScatterTableKernel_deadbeef_TESLeveledList;
}

// @f4 0x14015f6f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESLeveledList_TESGlobal_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESLeveledList_TESGlobal_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESLeveledList_TESGlobal_QValue

// @f4 0x14015f700  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESLeveledList {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESLeveledList(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESLeveledList

// @f4 0x14015f710  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESLeveledList {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct RecordChunkMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag> RecordChunkScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator(
    RecordChunkScatterTable* table,
    RecordChunkScatterTable::Entry* entries,
    uint32_t hash,
    RecordChunkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESLeveledList

// @f4 0x14015f820  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESLeveledList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESLeveledList(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESLeveledList

// @f4 0x14015f870  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESLeveledList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESLeveledList(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESLeveledList

// @f4 0x14015f890  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESLeveledList {

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, bool* removed);

bool BSTScatterTableBase_RemoveImpl_TESLeveledList(HashTable* table, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESLeveledList(table, table->entries, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESLeveledList

// @f4 0x14015f8e0  bscore/BSTArray.inl:1173
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_RemoveLast {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;      // 0x18
};

class ContainerItemExtra
{
public:
    ~ContainerItemExtra() throw();
    char pad[0x20];
};

struct CALCED_ENTRY { char pad[8]; };

struct CALCED_OBJECT
{
    ~CALCED_OBJECT() throw() {}
    char pad00[0x18];
    ContainerItemExtra extra;               // 0x18
    BSScrapArray<CALCED_ENTRY> entries;     // 0x38
};

template <class T, class A>
class BSTArray : public A
{
public:
    void RemoveLast();

    BSTArrayBase base;      // 0x18
};

// src: PC_PDB_2019 0x14015f8e0
template <>
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::RemoveLast()
{
    CALCED_OBJECT* last = (CALCED_OBJECT*)data + (base.size - 1);
    last->~CALCED_OBJECT();
    --base.size;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_RemoveLast

// @f4 0x14015f940  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_BGSKeyword_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTTuple_BGSKeyword_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTTuple_BGSKeyword_BSScrapArrayAllocator(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_BGSKeyword_BSScrapArrayAllocator

// @f4 0x14015f990  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESLeveledList(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESLeveledList(table, entries);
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

// @f4 0x14015fae0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESLeveledList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESLeveledList_TESGlobal_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESLeveledList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESLeveledList_TESGlobal_BSTScatterTableHeapAllocator

// @f4 0x14015fb70  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_SetSize {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordUintArrayScrap::SetSize(uint32_t aiNewSize)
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
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_SetSize

// @f4 0x1429ac170  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList);
}

// @f4 0x1429ac1a0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESLeveledList(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ac1b0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList);
}

// @f4 0x1429ac1c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList

// @f4 0x1429ac1d0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList);
}

// @f4 0x1429ac1e0  shared/formcomponents/TESLeveledList.cpp:51
namespace ns_init_AllSpecialChanceGlobalsMap {
extern uint8_t atexit_AllSpecialChanceGlobalsMap;
void* atexit_atonexit(void*);

void* init_AllSpecialChanceGlobalsMap(void) {
    return atexit_atonexit(&atexit_AllSpecialChanceGlobalsMap);
}
}   // namespace ns_init_AllSpecialChanceGlobalsMap

// @f4 0x1429ac1f0  bscore/bscoremath.h:47
extern float DEG_1_TESLeveledList;
extern float DEG_15_TESLeveledList;

// Derives one global setting from another at startup.
void init_DEG_15_TESLeveledList()
{
    DEG_15_TESLeveledList = DEG_1_TESLeveledList * 15.0f;
}

// @f4 0x1429ac210  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESLeveledList {
extern float DEG_TO_RAD_TESLeveledList;
extern float DEG_1_TESLeveledList;

void init_DEG_1_TESLeveledList()
{
    DEG_1_TESLeveledList = DEG_TO_RAD_TESLeveledList;
}
}   // namespace ns_init_DEG_1_TESLeveledList

// @f4 0x1429ac230  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESLeveledList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLeveledList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLeveledList, 0);
}

// @f4 0x1429ac240  shared/formcomponents/TESLeveledList.cpp:55
namespace ns_init_EpicLootEpicKeyword {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_atonexit(void* destructor);

extern unsigned char EpicLootEpicKeyword[];
extern unsigned char str_This_keyword_is_tagged_on_epic_mods_so_t[];
extern unsigned char atexit_EpicLootEpicKeyword[];

void init_EpicLootEpicKeyword()
{
    BGSDefaultObject_ctor(EpicLootEpicKeyword, "EpicLootEpicKeyword", 4, str_This_keyword_is_tagged_on_epic_mods_so_t);
    atexit_atonexit(atexit_EpicLootEpicKeyword);
}
}   // namespace ns_init_EpicLootEpicKeyword

// @f4 0x1429ac280  shared/formcomponents/TESLeveledList.cpp:53


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShowLLRandomRolls;   // INISetting "bShowLLRandomRolls:Debug"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShowLLRandomRolls();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowLLRandomRolls:Debug": registers it with the INISettingCollection.
// src: STRING "bShowLLRandomRolls:Debug" (the key of the setting at bShowLLRandomRolls)
void InitINISetting_bShowLLRandomRolls_Debug()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShowLLRandomRolls);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bShowLLRandomRolls);
}

// @f4 0x1429ac2e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLeveledList {
extern float fHk2BSScaleSC_TESLeveledList;
extern float fBS2HkScaleSC_TESLeveledList;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESLeveledList()
{
    fBS2HkScaleSC_TESLeveledList = 1.0f / fHk2BSScaleSC_TESLeveledList;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLeveledList

// @f4 0x1429ac300  bspathfinding/MovementDefines.h:247
extern float DEG_15_TESLeveledList;
extern float fMaxAngleToConsiderForwardC_TESLeveledList;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLeveledList()
{
    fMaxAngleToConsiderForwardC_TESLeveledList = DEG_15_TESLeveledList;
}

// @f4 0x1429ac320  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESLeveledList {
extern float DEG_1_TESLeveledList;
extern float fSmallAngleS_TESLeveledList;

void init_Movement_Constants_fSmallAngleS_TESLeveledList()
{
    fSmallAngleS_TESLeveledList = DEG_1_TESLeveledList;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESLeveledList

// @f4 0x1429ac340  bspathfinding/MovementDefines.h:208
extern float DEG_1_TESLeveledList;
extern float fSmallAngleSpeedS_TESLeveledList;

void init_Movement_Constants_fSmallAngleSpeedS_TESLeveledList()
{
    fSmallAngleSpeedS_TESLeveledList = DEG_1_TESLeveledList;
}

// @f4 0x1429ac810  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLeveledList {
extern "C" float fBS2HkScaleSC_TESLeveledList;
extern "C" float vBS2HkScaleSC_TESLeveledList;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESLeveledList;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESLeveledList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESLeveledList()
{
    float v = fBS2HkScaleSC_TESLeveledList;
    vBS2HkScaleSC_TESLeveledList = v;
    vBS2HkScaleSC_m128_f32_1_TESLeveledList = v;
    vBS2HkScaleSC_m128_f32_2_TESLeveledList = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLeveledList

// @f4 0x1429ac840  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_TESLeveledList;
extern "C" float vHk2BSScaleSC_TESLeveledList;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESLeveledList;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESLeveledList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESLeveledList()
{
    float v = fHk2BSScaleSC_TESLeveledList;
    vHk2BSScaleSC_TESLeveledList = v;
    vHk2BSScaleSC_m128_f32_1_TESLeveledList = v;
    vHk2BSScaleSC_m128_f32_2_TESLeveledList = v;
}

// @f4 0x142b57d90
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList {
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

// An entry of the handle table holds an atomically reference-counted object pointer.
struct RefCountedHandle {
    void** vtable;             // object vtable, offset 0
    volatile long refCount;    // reference count, offset 8
};

// HandleEntries is an array of 16-byte slots, each holding one of those pointers.
struct HandleSlot {
    RefCountedHandle* handle;
    char unused[8];
};

typedef void (__fastcall *HandleDestructor)(RefCountedHandle*);

// dynamic atexit destructor for BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries  // src: PDB 1.10.155
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList()
{
    int index = 0x1FFFFF;
    HandleSlot* cursor = reinterpret_cast<HandleSlot*>(BSTSingletonSDMBase_pinstanceS_Pathing);

    do
    {
        HandleSlot* slot = --cursor;
        RefCountedHandle* handle = slot->handle;
        if (handle != nullptr)
        {
            unsigned int remaining = _InterlockedDecrement(&handle->refCount);
            if ((remaining & 0x3FF) == 0)
                ((HandleDestructor*)handle->vtable)[1](handle);
        }
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLeveledList

// @f4 0x142b57df0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLeveledList

// @f4 0x142b57e00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLeveledList()
{
}

// @f4 0x142b57e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLeveledList

// @f4 0x142b57e20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSpecialChanceGlobalsMap_at_8;
void BSTScatterTableBase_dtor_TESLeveledList(void *object);

void atexit_AllSpecialChanceGlobalsMap() { BSTScatterTableBase_dtor_TESLeveledList(&AllSpecialChanceGlobalsMap_at_8); }

// @f4 0x142b57e30
namespace ns_atexit_EpicLootEpicKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EpicLootEpicKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_EpicLootEpicKeyword() { BGSDefaultObject_dtor(&EpicLootEpicKeyword); }
}   // namespace ns_atexit_EpicLootEpicKeyword

// @f4 0x142b57e40
namespace ns_atexit_bShowLLRandomRolls {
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

// The INI setting "bShowLLRandomRolls:Debug".
extern SettingT<INISettingCollection> bShowLLRandomRolls;

// Exit-time destructor of the INI setting "bShowLLRandomRolls:Debug".  src: STRING "bShowLLRandomRolls:Debug" (the setting's key)
void DestroyINISetting_bShowLLRandomRolls_Debug()
{
    bShowLLRandomRolls.~SettingT();
}
}   // namespace ns_atexit_bShowLLRandomRolls
