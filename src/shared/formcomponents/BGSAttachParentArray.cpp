// Functions of shared/formcomponents/BGSAttachParentArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "TESForm.h"
#include <typeinfo>
#include "shared/BucketNode.h"
#include "shared/HashEntry.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/Task.h"
#include "MemoryManager.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"

// @f4 0x140046dd0  shared/formcomponents/BGSAttachParentArray.cpp:63
namespace ns_BGSAttachParentArray_ctor {
struct AttachParentArrayBase {
    uint64_t unk08;
    uint32_t unk10;
    AttachParentArrayBase();
};

AttachParentArrayBase::AttachParentArrayBase() : unk08(0), unk10(0) {}

class BGSAttachParentArray : public AttachParentArrayBase {
public:
    virtual ~BGSAttachParentArray() {}
    BGSAttachParentArray();
};

BGSAttachParentArray::BGSAttachParentArray() {}

BGSAttachParentArray* BGSAttachParentArray_ctor(BGSAttachParentArray* self)
{
    self->BGSAttachParentArray::BGSAttachParentArray();
    return self;
}
}   // namespace ns_BGSAttachParentArray_ctor

// @f4 0x140046df0  shared/formcomponents/BGSAttachParentArray.cpp:71
namespace ns_BGSAttachParentArray_dtor {
extern "C" char BGSAttachParentArray_vftable[];
extern "C" char BaseFormComponent_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void BGSAttachParentArray_ClearAllParentGroups(void* self);

struct BGSAttachParentArray { void* vtbl; void* p8; uint32_t f10; };

void BGSAttachParentArray_dtor(BGSAttachParentArray* self)
{
    self->vtbl = BGSAttachParentArray_vftable;
    BGSAttachParentArray_ClearAllParentGroups(self);
    void* p = self->p8;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    self->p8 = nullptr;
    self->f10 = 0;
    self->vtbl = BaseFormComponent_vftable;
}
}   // namespace ns_BGSAttachParentArray_dtor

// @f4 0x140046e70  shared/formcomponents/BGSAttachParentArray.cpp:77
namespace ns_BGSAttachParentArray_ClearDataComponent {
struct AttachParent;
struct MemoryManager;

struct BGSAttachParentArray
{
    const void* vtable;
    AttachParent** parents;
    uint32_t count;

    void ClearDataComponent();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BGSAttachParentArray_ClearAllParentGroups(BGSAttachParentArray* parents);

inline void FreeParents(AttachParent** parents)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, parents, false);
}

void BGSAttachParentArray::ClearDataComponent()
{
    FreeParents(parents);
    parents = nullptr;
    count = 0;
    return BGSAttachParentArray_ClearAllParentGroups(this);
}
}   // namespace ns_BGSAttachParentArray_ClearDataComponent

// @f4 0x140046ed0  shared/formcomponents/BGSAttachParentArray.cpp:110
namespace ns_BGSAttachParentArray_GetParentGroupNumber {
// src: PC_PDB_2019 0x140046ed0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

struct AttachParentGroups;


class BGSAttachParentArray : public BaseFormComponent
{
public:
    unsigned int GetParentGroupNumber(BGSKeyword* apParent) const;
    char pad08[0x18 - 0x08];
};

extern "C" BSTHashMap<const BGSAttachParentArray*, const AttachParentGroups*> AttachParentGroupArrayMap;

unsigned int FindGroupForParent(BGSKeyword* apParent, const AttachParentGroups* apGroups);

unsigned int BGSAttachParentArray::GetParentGroupNumber(BGSKeyword* apParent) const
{
    const AttachParentGroups* pGroups;
    if (AttachParentGroupArrayMap.GetAt(this, pGroups)) {
        return FindGroupForParent(apParent, pGroups);
    }
    return 0;
}
}   // namespace ns_BGSAttachParentArray_GetParentGroupNumber

// @f4 0x140047310  shared/formcomponents/BGSAttachParentArray.cpp:169
namespace ns_BGSAttachParentArray_GetParentGroup {
class BGSKeyword;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiKey, uint32_t auiSeed);
}

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    BGSKeyword** pEntries;
    uint32_t uiCapacity;
    uint32_t uiCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct KeywordGroupItem
{
    BGSKeyword* pKeyword;
    uint32_t uiGroupId;
    uint32_t uiPad0C;
};

class BGSAttachParentArray;

struct AttachParentEntry
{
    const BGSAttachParentArray* pKey;
    BSTArray<KeywordGroupItem>* pValue;
    AttachParentEntry* pNext;
};

struct AttachParentMap
{
    uint32_t uiField00;
    uint32_t uiField04;
    uint32_t uiField08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AttachParentEntry* pSentinel;
    uint64_t uiField20;
    AttachParentEntry* pEntries;

    static uint32_t CalcHash(const BGSAttachParentArray* const& arKey)
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey), 0);
        return uiCRC;
    }

    AttachParentEntry* FindEntryInChain(AttachParentEntry* apEntry, const BGSAttachParentArray* const& arKey) const
    {
        AttachParentEntry* pResult = 0;
        if (apEntry && apEntry->pNext)
        {
            do
            {
                if (apEntry->pKey == arKey)
                {
                    pResult = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry && apEntry != pSentinel);
        }
        return pResult;
    }

    AttachParentEntry* FindEntry(const BGSAttachParentArray* const& arKey) const
    {
        uint32_t uiHash = CalcHash(arKey);
        AttachParentEntry* pTable = pEntries;
        if (!pTable)
            return 0;
        return FindEntryInChain(&pTable[uiHash & (uiCapacity - 1)], arKey);
    }

    bool GetAt(const BGSAttachParentArray* const& arKey, BSTArray<KeywordGroupItem>*& arOut) const
    {
        AttachParentEntry* pFound = FindEntry(arKey);
        bool bResult = (pFound != 0);
        if (bResult)
            arOut = pFound->pValue;
        return bResult;
    }
};

extern AttachParentMap AttachParentGroupArrayMap;

uint32_t FindGroupForParent(BGSKeyword* apParent, BSTArray<KeywordGroupItem>* apList);

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    bool GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const;
};

// src: PC_PDB_2019 0x140047310
bool BGSAttachParentArray::GetParentGroup(BGSKeyword* apParent, BSScrapArray<BGSKeyword*>& arOutArray) const
{
    bool bFound = false;
    BSTArray<KeywordGroupItem>* pList;
    if (AttachParentGroupArrayMap.GetAt(this, pList))
    {
        uint32_t uiGroup = FindGroupForParent(apParent, pList);
        for (KeywordGroupItem* pIt = pList->begin(), *pEnd = pList->end(); pIt != pEnd; ++pIt)
        {
            if (pIt->uiGroupId == uiGroup)
            {
                AddUnique(arOutArray, pIt->pKeyword);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace ns_BGSAttachParentArray_GetParentGroup

// @f4 0x140047740  shared/formcomponents/BGSAttachParentArray.cpp:252
namespace ns_BGSAttachParentArray_Load_BSStreamer {
// src: PC_PDB_2019 0x140047740
// Shared/FormComponents/BGSAttachParentArray.cpp

class TESFile;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& arValue)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&arValue);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

class TESFileArray;
class TESForm
{
public:
    void* pVftable;                  // 0x00
    TESFileArray* SourceFiles;               // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSTypedKeywordValue
{
public:
    unsigned short uiIndex; // 0x00
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    void LoadData(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

class BGSAttachParentArray
{
public:
    void* pVftable;                        // 0x00
    BGSTypedKeywordValueArray<2> Keywords; // 0x08

    void Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
    void SetParentGroupNumber(BGSKeyword* apKeyword, unsigned int auiGroup);
};

void BGSAttachParentArray::Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
    Keywords.LoadData(arStream, apOwner);

    if (arStream.usVersion >= 0x39)
    {
        unsigned int uisize = 0;
        arStream >> uisize;

        for (unsigned int i = 1; i <= uisize; ++i)
        {
            unsigned int uiid;
            unsigned int uinum;

            arStream >> uiid;
            arStream >> uinum;

            if (uinum == 0)
                continue;

            TESFile* pFile = apOwner->GetFile(-1);
            TESForm::AddCompileIndex(uiid, pFile);

            TESForm* pForm = TESForm::GetFormByNumericID(uiid);
            if (!pForm || pForm->cFormType != 4)
                continue;

            SetParentGroupNumber((BGSKeyword*)pForm, uinum);
        }
    }
}
}   // namespace ns_BGSAttachParentArray_Load_BSStreamer

// @f4 0x1400478b0  shared/formcomponents/BGSAttachParentArray.cpp:85
namespace ns_BGSAttachParentArray_CopyComponent_TESForm {
// src: PC_PDB_2019 0x1400478b0
// Shared/FormComponents/BGSAttachParentArray.cpp


class BGSKeyword
{
public:
    enum KeywordType
    {
        kType0 = 0,
        kType1 = 1,
        kType2 = 2,
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausFormID);
};

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
};

template <uint32_t N>
class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arSource, TESForm* apOwner);

    uint16_t* data;         // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
public:
    uint32_t GetParentGroupNumber(BGSKeyword* apKeyword) const;
    void SetParentGroupNumber(BGSKeyword* apKeyword, uint32_t aiGroup);
    void ClearAllParentGroups();

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};


void BGSAttachParentArray::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    if (apCopyFC->GetComponentType() != GetComponentType())
        return;

    BGSAttachParentArray* pCopy = static_cast<BGSAttachParentArray*>(apCopyFC);
    BGSTypedKeywordValueArray<2>* pKeywords = pCopy;

    Copy(*pKeywords, apOwner);
    ClearAllParentGroups();

    for (uint32_t i = 0; i < pKeywords->size; ++i)
    {
        BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType2, pKeywords->data[i]);
        uint32_t uiGroup = pCopy->GetParentGroupNumber(pKeyword);
        if (uiGroup)
            SetParentGroupNumber(pKeyword, uiGroup);
    }
}
}   // namespace ns_BGSAttachParentArray_CopyComponent_TESForm

// @f4 0x140047980  shared/formcomponents/BGSAttachParentArray.cpp:46
namespace ns_FindGroupForParent {
struct Form;

struct FormValue
{
    const Form* form;
    uint32_t value;
};

struct FormValues
{
    const FormValue* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t FindIndex(const Form* form) const
    {
        const uint32_t missing = UINT32_MAX;
        uint32_t found = missing;
        uint32_t index = 0;
        const uint32_t length = count;
        if (index < length)
        {
            size_t byteOffset = 0;
                do
            {
                if (found != missing)
                    break;
                const FormValue* entry = reinterpret_cast<const FormValue*>(
                    reinterpret_cast<const char*>(data) + byteOffset);
                if (form == entry->form)
                    found = index;
                byteOffset += sizeof(FormValue);
            } while (++index < length);
        }
        return found;
    }
};

uint32_t FindGroupForParent(const Form* apParent, const FormValues* apArray)
{
    uint32_t value = 0;
    if (apParent && apArray)
    {
        const uint32_t index = apArray->FindIndex(apParent);
        if (index != UINT32_MAX)
            value = apArray->data[index].value;
    }
    return value;
}
}   // namespace ns_FindGroupForParent

// @f4 0x140047a20  shared/formcomponents/BGSAttachParentArray.cpp:96
namespace ns_BGSAttachParentArray_lambda_930cf47e_operator_call {
struct H_47a20 { void* f0; void* f8; };
extern "C" uint32_t BGSAttachParentArray_GetParentGroupNumber(void*, void*);
extern "C" void BGSAttachParentArray_SetParentGroupNumber(void*, void*, uint32_t);
int BGSAttachParentArray_lambda_930cf47e_operator_call(H_47a20* self, void* apKeyword)
{
    void** p = (void**)self->f0;
    uint32_t r = BGSAttachParentArray_GetParentGroupNumber(*p, apKeyword);
    if (r)
        BGSAttachParentArray_SetParentGroupNumber(self->f8, apKeyword, r);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAttachParentArray_lambda_930cf47e_operator_call

// @f4 0x140047a90  shared/formcomponents/BGSAttachParentArray.cpp:178
namespace ns_BGSAttachParentArray_lambda_a08bec8d_operator_call {
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(void* p);

struct S { void* p0; void* p8; void* p10; };
struct T { char pad[8]; uint32_t f8; };

int BGSAttachParentArray_lambda_a08bec8d_operator_call(S* self, T* arPair)
{
    uint32_t v = *(uint32_t*)self->p0;
    if (arPair->f8 == v) {
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(self->p8);
        *(uint8_t*)self->p10 = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAttachParentArray_lambda_a08bec8d_operator_call

// @f4 0x140047b10  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BGSKeyword {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BSTTuple_BGSKeyword(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BGSKeyword

// @f4 0x140047b80  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray {
// AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray: returns the index of a value in a scrap array, appending the value first when it is not there yet;
// -1 when the array cannot grow. The array is a private stand-in of BSScrapArray (field names after CommonLibF4
// BSTArray.h); BSTArrayBase and the allocator functor come from include/.

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

const uint32_t kInvalidIndex = 0xFFFFFFFF;

template <class T>
struct ScrapArray
{
    T* data() { return static_cast<T*>(allocator._data); }

    uint32_t Find(const T& value)
    {
        uint32_t index = kInvalidIndex;
        for (uint32_t i = 0; i < base.size && index == kInvalidIndex; ++i)
        {
            if (data()[i] == value)
                index = i;
        }
        return index;
    }

    uint32_t PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator._capacity, sizeof(T));
        if (index != kInvalidIndex)
            new (&data()[index]) T(value);
        return index;
    }

    uint32_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(const T& value);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

template <class T>
uint32_t ScrapArray<T>::AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(const T& arValue)
{
    uint32_t index = Find(arValue);
    if (index == kInvalidIndex)
        index = PushBack(arValue);
    return index;
}

class Item;

template uint32_t ScrapArray<Item*>::AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(Item* const& value);
}   // namespace ns_AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray

// @f4 0x140047c30  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BGSAttachParentArray {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSAttachParentArray: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSAttachParentArray(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSAttachParentArray

// @f4 0x140047c50  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSAttachParentArray_BSIntToType {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t*, void*, uint32_t);
uint32_t BSCRC32_CRC_BGSAttachParentArray_BSIntToType(void** aData, uint32_t aInitialValue, uint32_t a3)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSAttachParentArray_BSIntToType

// @f4 0x140047c70  bscore/BSTScatterTable.h:606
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

// @f4 0x140047da0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSAttachParentArray {
struct Resource;
struct ArrayAllocator;
struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BGSAttachParentArray(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_BGSAttachParentArray(Resource* const& arValue, uint32_t aiStartIndex) const
{
    int32_t found = -1;
    for (uint32_t index = aiStartIndex; index < count && found == -1; ++index)
    {
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSAttachParentArray

// @f4 0x140047df0  bscore/bstarrayalg.h:220
// Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSAttachParentArray: linear search over a qword array; stand-in fields at the disassembly offsets (L11).
struct Arr {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSAttachParentArray(const Arr* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}

// @f4 0x140047e80  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a08bec8d {
class BGSKeyword;


template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    uint32_t size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor);
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, T const& item);

// src: PC_PDB_2019 0x140047e80
// The lambda from BGSAttachParentArray.cpp that collects the keywords whose
// parent group equals the captured group number.
struct lambda_a08bec8d9d8283b63a5fcbeb641e115a {
    uint32_t const* groupNumber;
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>* collected;
    bool* found;

    void operator()(BSTTuple<BGSKeyword*, uint32_t> const& entry) const {
        if (entry.second == *groupNumber) {
            AddUnique(*collected, entry.first);
            *found = true;
        }
    }
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor const& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end) {
        functor(*iter);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<BSTTuple<BGSKeyword*, uint32_t>, BSTArrayHeapAllocator>::ForEach<lambda_a08bec8d9d8283b63a5fcbeb641e115a>(lambda_a08bec8d9d8283b63a5fcbeb641e115a const&);
}   // namespace ns_BSTArray_ForEach_lambda_a08bec8d

// @f4 0x140047ef0  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_930cf47e {
struct Source
{
    void* first;
};

struct Context
{
    void** source;
    void* sink;
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t value);
uint32_t BGSAttachParentArray_GetParentGroupNumber(void* source, void* item);
void BGSAttachParentArray_SetParentGroupNumber(void* sink, void* item, uint32_t count);

struct Array
{
    uint16_t* data;
    uint32_t size;

    void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_930cf47e(Context* ctx);
};

void Array::BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_930cf47e(Context* aFunc)
{
    for (uint32_t i = 0; i < size; ++i) {
        void* item = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, data[i]);
        uint32_t count = BGSAttachParentArray_GetParentGroupNumber(*aFunc->source, item);
        if (count)
            BGSAttachParentArray_SetParentGroupNumber(aFunc->sink, item, count);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_930cf47e

// @f4 0x140047f70  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSAttachParentArray {
bool BSTScatterTableKernel_GetAt_BGSAttachParentArray(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAttachParentArray

// @f4 0x140048000  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")
namespace ns_TESForm_InitItemTT_BGSKeyword_TESForm_DefaultFormIDResolver_BGSKeyword {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSKeyword_DEFINED
#define F4_FORM_REFERENCE_BGSKeyword_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSKeyword_TESForm_DefaultFormIDResolver_BGSKeyword(FormReference<BGSKeyword>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSKeyword*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSKeyword_TESForm_DefaultFormIDResolver_BGSKeyword
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")

// @f4 0x140048080  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSAttachParentArray_BGSKeyword {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSAttachParentArray_BGSKeyword(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAttachParentArray_BGSKeyword
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140048140  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAttachParentArray {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSAttachParentArray(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSAttachParentArray(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAttachParentArray

// @f4 0x1400482b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAttachParentArray {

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
bool BSTScatterTableKernel_SetAt_BGSAttachParentArray(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                  void* const& value, bool* inserted);
void BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSAttachParentArray(HashTable* table, const uint64_t& aKey, void* const& aValue, bool* arPreviousValue)
{
    const uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BGSAttachParentArray(table, table->entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAttachParentArray

// @f4 0x140048360  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

Task* BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_ctor(Task* task)
{
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return task;
}

// @f4 0x1400484f0  shared/tesforms/character/BGSKeyword.h:377
namespace ns_BGSTypedKeywordValueArray_2_dtor {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_2_dtor(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_dtor

// @f4 0x140048550  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordUintArray::BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x1400485f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSAttachParentArray_BGSKeyword {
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

void BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSAttachParentArray_BGSKeyword(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSAttachParentArray_BGSKeyword

// @f4 0x140048790  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSKeyword_operator_call {
// TESForm_DefaultFormIDResolver_BGSKeyword_operator_call: looks up the form for *a_formID and returns it if it is a BGSKeyword.


TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct KeywordLookup
{
    BGSKeyword* TESForm_DefaultFormIDResolver_BGSKeyword_operator_call(const uint32_t* a_formID);
};

BGSKeyword* KeywordLookup::TESForm_DefaultFormIDResolver_BGSKeyword_operator_call(const uint32_t* auiID)
{
    return dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSKeyword_operator_call

// @f4 0x1400487e0
namespace ns_BSTArray_scalar_deleting_dtor_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BGSKeyword(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BGSKeyword

// @f4 0x140048860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttachParentArray_BGSKeyword {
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSAttachParentArray_BGSKeyword(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSAttachParentArray_BGSKeyword(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttachParentArray_BGSKeyword

// @f4 0x1400488b0
namespace ns_BGSAttachParentArray_scalar_deleting_dtor {
class BGSAttachParentArray {
public:
    void* BGSAttachParentArray_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAttachParentArray_dtor(void* object);

void* BGSAttachParentArray::BGSAttachParentArray_scalar_deleting_dtor(unsigned int flags)
{
    BGSAttachParentArray_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSAttachParentArray_scalar_deleting_dtor

// @f4 0x140048910
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BaseFormComponent_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BaseFormComponent_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BaseFormComponent_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140048960  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSAttachParentArray {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSAttachParentArray(ScrapArray* array, void** aValue)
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
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSAttachParentArray

// @f4 0x1400489c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSAttachParentArray {
class BSScrapArrayAllocator;

struct Outer {
    uint64_t f0;
    uint64_t f8;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSAttachParentArray(Outer* self)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    return self->array.AddUninitialized(f, count, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSAttachParentArray

// @f4 0x140048a00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSAttachParentArray {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSAttachParentArray

// @f4 0x140048a40  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAttachParentArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>>
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSAttachParentArray(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSAttachParentArray(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAttachParentArray

// @f4 0x140048aa0  shared/tesforms/character/BGSKeyword.h:383
namespace ns_BGSTypedKeywordValueArray_2_Clear {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void BGSTypedKeywordValueArray_2_Clear(void* self)
{
    void* p = *(void**)self;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    *(uint64_t*)self = 0;
    *(uint32_t*)((char*)self + 8) = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_Clear

// @f4 0x140048b00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140048cb0  shared/formcomponents/BGSAttachParentArray.h:50
// Does nothing (an empty override or callback).
void BGSAttachParentArray_CopyComponent()
{
}

// @f4 0x140048cc0  bscore/BSTScatterTable.h:1666
struct MemoryManager;
struct ContainerAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSAttachParentArray(ContainerAllocator*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

// @f4 0x140048d40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSAttachParentArray_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BGSAttachParentArray_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSAttachParentArray_2

// @f4 0x140048da0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttachParentArray_BGSKeyword {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t nextFree;
    uint32_t allocatorFlags;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

inline bool FindEntry(const ScatterTable* table, const uint32_t& hash,
                      const void* const& key, Entry*& found)
{
    Entry* entries = table->entries;
    found = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        Entry* entry = entries + (mask & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found != 0;
}

bool BSTScatterTableBase_GetAtImpl_BGSAttachParentArray_BGSKeyword(const ScatterTable* table, const void* const& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);

    Entry* found;
    const bool exists = FindEntry(table, hash, aKey, found);
    if (exists)
        aValue = found->value;
    return exists;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttachParentArray_BGSKeyword

// @f4 0x140048e50  shared/formcomponents/BGSAttachParentArray.h:36
namespace ns_BGSAttachParentArray_GetFormComponentType {
class BGSAttachParentArray;

unsigned int BGSAttachParentArray_GetFormComponentType(const BGSAttachParentArray*)
{
    return 0x41505041u;
}
}   // namespace ns_BGSAttachParentArray_GetFormComponentType

// @f4 0x140048e60  shared/formcomponents/BaseFormComponent.h:43
namespace ns_BaseFormComponent_GetFormComponentType {
// Base class of the form data components (RTTI). Only the virtuals this
// function needs are declared here.
class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
	virtual int GetFormComponentType();
};

// Base implementation: returns zero.
int BaseFormComponent::GetFormComponentType()
{
	return 0;
}
}   // namespace ns_BaseFormComponent_GetFormComponentType

// @f4 0x140048e70  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword {
// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys BGSAttachParentArray* and values BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* apTable)
{
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword

// @f4 0x140048ed0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSAttachParentArray_Hash {
extern "C" void BSCRC32_GenerateCRC_uint64(void* out, uint64_t x, int zero);
int BSTScatterTableDefaultHashPolicy_BGSAttachParentArray_Hash(void* a, uint64_t* aKey)
{
    int x;
    BSCRC32_GenerateCRC_uint64(&x, *aKey, 0);
    return x;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSAttachParentArray_Hash

// @f4 0x140048f40  shared/formcomponents/BGSAttachParentArray.h:38
namespace ns_BGSAttachParentArray_InitializeDataComponent {
// Does nothing (an empty override or callback).
void BGSAttachParentArray_InitializeDataComponent()
{
}
}   // namespace ns_BGSAttachParentArray_InitializeDataComponent

// @f4 0x140048f50  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BGSAttachParentArray {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSAttachParentArray(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSAttachParentArray

// @f4 0x140048f70  bssystem/BSBasicStreamer.h:135
struct Record
{
    unsigned short unk00;
    unsigned short unk02;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short unk08;
    unsigned short unk0a;
    unsigned short unk0c;
    unsigned short unk0e;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
};
bool BSStreamer_BaseT_BSStreamer_ScrapAllocator_IsVersionGE(const Record* record, unsigned short expected)
{
    return record->unk18 >= expected;
}

// @f4 0x140048f80  shared/tesforms/character/BGSKeyword.h:261
namespace ns_BGSTypedKeywordValue_2_Load_uint {
struct SaveReader;


void* TESForm_GetFile(SaveReader* reader, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, void* mapping);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
uint16_t BGSKeyword_GetIndexForTypedKeyword(const BGSKeyword* keyword, int32_t category);

void BGSTypedKeywordValue_2_Load_uint(uint16_t* keywordIndex, uint32_t formId, SaveReader* apOwner)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(formId));
    uint32_t adjustedFormId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
    if (formId && apOwner)
    {
        TESForm_AddCompileIndex(&adjustedFormId, TESForm_GetFile(apOwner, -1));
        keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(adjustedFormId));
    }
    if (keyword)
        *keywordIndex = BGSKeyword_GetIndexForTypedKeyword(keyword, BGSKeyword::AttachPoint);
}
}   // namespace ns_BGSTypedKeywordValue_2_Load_uint

// @f4 0x140049000  shared/tesforms/character/BGSKeyword.h:444
namespace ns_BGSTypedKeywordValueArray_2_LoadData_BSStreamer {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int aiIndex) const;
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class BGSKeyword : public TESForm {
public:
  enum KeywordType {};
  static unsigned short GetIndexForTypedKeyword(const BGSKeyword *apKeyword, KeywordType aeType);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

namespace BSStreamer {
class ScrapStreamer {
public:
  char pad00[0x10];
  unsigned char *pCursor;
  template <class T> void Read(T &arValue) {
    for (unsigned int i = 0; i < sizeof(T); ++i)
      reinterpret_cast<unsigned char *>(&arValue)[i] = *pCursor++;
  }
};
}

template <int N> class BGSTypedKeywordValue {
public:
  unsigned short usIndex;
  BGSTypedKeywordValue() : usIndex(0xFFFF) {}
  static void *operator new[](size_t aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
};

template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  void LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner);
};

template <class T> __forceinline void ResolveFormID(T *&rpForm, TESForm *apOwner) {
  unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(rpForm));
  if (uiID && apOwner) {
    TESForm::AddCompileIndex(uiID, apOwner->GetFile(-1));
    rpForm = dynamic_cast<T *>(TESForm::GetFormByNumericID(uiID));
  }
}
// src: PC_PDB_2019 0x140049000
template <> void BGSTypedKeywordValueArray<2>::LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner) {
  arStream.Read(uiSize);
  if (uiSize) {
    pArray = new BGSTypedKeywordValue<2>[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i) {
      unsigned int uiid;
      arStream.Read(uiid);
      BGSTypedKeywordValue<2> &rValue = pArray[i];
      BGSKeyword *pKeyword = reinterpret_cast<BGSKeyword *>(static_cast<unsigned __int64>(uiid)); ResolveFormID(pKeyword, apOwner);
      if (pKeyword)
        rValue.usIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, static_cast<BGSKeyword::KeywordType>(2));
    }
  }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_LoadData_BSStreamer

// @f4 0x140049370  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSKeyword {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordUintArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSKeyword

// @f4 0x1400493a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword {
void BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword

// @f4 0x1400493b0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSAttachParentArray {
// src: reasoned; hands back the object it is given.
void* BSTScatterTableDefaultKVStorage_QKey_BGSAttachParentArray(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSAttachParentArray

// @f4 0x1400493c0  bscore/BSTScatterTable.h:77
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey_BGSAttachParentArray_BSTTuple(void* object)
{
    return object;
}

// @f4 0x1400493d0  bscore/MemoryManager.h:385
namespace ns_MemoryManager_AutoScrapBuffer_QPtr {
// Returns the pointer stored at the start of the object.
void* MemoryManager_AutoScrapBuffer_QPtr(void** object)
{
    return *object;
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_QPtr

// @f4 0x1400493e0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSAttachParentArray(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1400493f0  bscore/BSTScatterTable.h:1243
struct F4Struct
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint32_t unknown008;
};

uint32_t BSTScatterTableBase_QSizeImpl_BGSAttachParentArray(const F4Struct* object)
{
    return object->unknown004 - object->unknown008;
}

// @f4 0x140049400  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSAttachParentArray_BSTTuple[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSAttachParentArray_BSTTuple()
{
    return BSTScatterTableKernel_deadbeef_BGSAttachParentArray_BSTTuple;
}

// @f4 0x140049410  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSAttachParentArray {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSAttachParentArray(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSAttachParentArray

// @f4 0x140049420  bscore/BSTScatterTable.h:78
struct NodeLinksB
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableEntry_QValue_BGSAttachParentArray_BSTTuple(NodeLinksB* self)
{
    return &self->unk08;
}

// @f4 0x140049430  bssystem/BSBasicStreamer.h:284
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_Read {
struct S {
    uint8_t unk00[0x10];
    uint8_t* src;
};

void BSStreamer_BaseT_BSStreamer_ScrapAllocator_Read(S* self, uint8_t* apDest, uint32_t auiSize)
{
    if (!auiSize)
        return;
    uint64_t n = auiSize;
    do {
        *apDest++ = *self->src++;
    } while (--n);
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_Read

// @f4 0x140049460  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSAttachParentArray_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_BGSAttachParentArray_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140049570  bscore/BSTArray.inl:1040
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x1400495d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSAttachParentArray {
// Removes a 64-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);

    bool Remove(const uint64_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool BSTHashMapBase_Remove_BGSAttachParentArray(const uint64_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::BSTHashMapBase_Remove_BGSAttachParentArray(const uint64_t& aKey)
{
    return table.Remove(aKey);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSAttachParentArray

// @f4 0x140049620  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSAttachParentArray {
// BSTScatterTableKernel_Remove_BGSAttachParentArray: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140049620` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void BSTScatterTableKernel_Remove_BGSAttachParentArray(void* object, void* apTable, void* auiHashValue, void* aKey)
{
    TempBuffer functor;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(object, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSAttachParentArray

// @f4 0x140049640  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSAttachParentArray {
// Removes a 64-bit key from a scatter table; returns whether it was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(Entry* table, uint32_t hash, const uint64_t& key, bool& flag);
    bool BSTScatterTableBase_RemoveImpl_BGSAttachParentArray(const uint64_t& key);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_RemoveImpl_BGSAttachParentArray(const uint64_t& aKey)
{
    uint32_t hash = HashKey(aKey);
    bool flag;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSAttachParentArray(entries, hash, aKey, flag);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSAttachParentArray

// @f4 0x1400496d0  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSAttachParentArray_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAttachParentArray_BGSKeyword(table, entries);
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

// @f4 0x140049820  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAttachParentArray_2 {
// The key and value object types are opaque here: only their addresses are used.
struct BGSAttachParentArray;              // src: PDB 1.10.155
struct AttachParentValueArray;            // src: PDB 1.10.155 (BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>)

// src: PDB 1.10.155 (BSTScatterTableBase for BGSAttachParentArray keys)
struct AttachParentScatterTable
{
    char reserved[0x20];
    void* pTable;                         // +0x20
};

unsigned int* BSCRC32_GenerateCRC_uint64(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt_BGSAttachParentArray(AttachParentScatterTable* self, void* table, unsigned int crc,
                   const BGSAttachParentArray** key, AttachParentValueArray** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(AttachParentScatterTable* self);     // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_BGSAttachParentArray_2(AttachParentScatterTable* self, const BGSAttachParentArray** aKey,
                   AttachParentValueArray** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt_BGSAttachParentArray(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(self);
        result = BSTScatterTableKernel_SetAt_BGSAttachParentArray(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAttachParentArray_2

// @f4 0x1429a27f0  shared/formcomponents/BGSAttachParentArray.cpp:39
namespace ns_init_AttachParentGroupArrayMap {
void atexit_AttachParentGroupArrayMap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_AttachParentGroupArrayMap()
{
    return atexit_atonexit(atexit_AttachParentGroupArrayMap);
}
}   // namespace ns_init_AttachParentGroupArrayMap

// @f4 0x142b527b0
namespace ns_atexit_AttachParentGroupArrayMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachParentGroupArrayMap_at_8;
void BSTScatterTableBase_dtor_BGSAttachParentArray_BGSKeyword(void *object);

void atexit_AttachParentGroupArrayMap() { BSTScatterTableBase_dtor_BGSAttachParentArray_BGSKeyword(&AttachParentGroupArrayMap_at_8); }
}   // namespace ns_atexit_AttachParentGroupArrayMap
