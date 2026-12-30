#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/ReferenceHandle.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSMessage.h"

// src: PC_PDB_2019 0x14057b9d0, Shared/TESForms/Character/BGSRefAlias.cpp (names, layouts, local names).

class BGSKeyword;
class BGSRefAlias;
class BGSVoiceType;
class SpellItem;
class TESFaction;
class TESLevItem;
class TESPackage;
class TESObjectREFR;

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* data, uint32_t size);
    unsigned char storage[0x2b8];
    uint32_t chunkSize;                   // 0x2b8
};
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    const char* QString() const;
    const void* pData;
};
namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned start); }

// ---- arrays
template <class T, class U> struct BSTTuple { T first; U second; };
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned Add(T&& item);
    template <class A, class B> unsigned Add(A first, B second);
    bool SetAllocSize(unsigned count);
    __forceinline void PushBack(const T& item)
    {
        const unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + index) T(item);
    }
};
typedef BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSTArrayHeapAllocator> KeywordDataArray;
typedef BSTArray<TESFaction*, BSTArrayHeapAllocator> FactionArray;
typedef BSTArray<TESPackage*, BSTArrayHeapAllocator> PackageArray;
typedef BSTArray<SpellItem*, BSTArrayHeapAllocator> SpellArray;

// ---- what an alias may carry
class BGSKeywordForm
{
public:
    BGSKeywordForm() throw();
    void Load(TESFile* file);
    void* storage[4];
};
class BGSOverridePackCollection
{
public:
    BGSOverridePackCollection() throw();
    void LoadOverridePack(TESFile* file);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void* storage[7];
};
class TESConditionItem;
class TESCondition
{
public:
    TESCondition() throw();
    void Load(TESFile* file);
    bool IsEmpty() const { return pHead == nullptr; }
    TESConditionItem* pHead;
};
class ContainerItemExtra
{
public:
    ContainerItemExtra() throw();
    bool Load(TESFile* file);
    unsigned char storage[0x18];
};
class ContainerObject
{
public:
    void* storage[2];
    ContainerItemExtra* pExtra;
};
// The count and the form ID as the file has them; also cleared as one value.
union CONTAINER_OBJECT_FILE
{
    struct { int iCount; unsigned uiFormID; };
    uint64_t uiBits;
};
extern "C" ContainerObject* TESContainer_AddObject_CONTAINER_OBJECT_FILE(void*, CONTAINER_OBJECT_FILE*);      // TESContainer::AddObject
extern "C" ContainerObject* plastloaded_BGSRefAlias;     // the container entry being read

// Tags the allocations of one scope with a memory context.
extern "C" __declspec(thread) unsigned etMemContextS;
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned previous;
};

class TESContainer
{
public:
    TESContainer() throw();
    void AllocateNewContainerArray(unsigned count);
    __forceinline void Load(TESFile* apFile)
    {
        MemoryContextScope context(98);
        switch (static_cast<int>(apFile->GetTESChunk())) {
        case 'TCOC': {
            unsigned uicount = 0;
            apFile->GetChunkData(&uicount, sizeof(uicount));
            if (uicount)
                AllocateNewContainerArray(uicount);
            break;
        }
        case 'OTNC': {
            CONTAINER_OBJECT_FILE cfile;
            memset(&cfile, 0, sizeof(cfile));
            apFile->GetChunkData(&cfile, sizeof(cfile));
            plastloaded_BGSRefAlias = TESContainer_AddObject_CONTAINER_OBJECT_FILE(this, &cfile);
            break;
        }
        case 'DEOC':
            if (plastloaded_BGSRefAlias) {
                plastloaded_BGSRefAlias->pExtra = new ContainerItemExtra();
                plastloaded_BGSRefAlias->pExtra->Load(apFile);
                plastloaded_BGSRefAlias = nullptr;
            }
            break;
        }
    }
    void* storage[3];
};

// ---- maps from an alias to its data: a power-of-two array of entries, chained by pointers
struct NoOpPreviousValue {};
class BGSBaseAlias;
inline unsigned HashKey(const BGSRefAlias* const& key) { return static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3); }
inline unsigned HashKey(const BGSBaseAlias* const& key)
{
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key), 0);
    return hash;
}
template <class K, class T> class ScatterTable
{
public:
    struct Entry
    {
        Entry(const K& entryKey, const T& entryValue, Entry* next) : key(entryKey), value(entryValue), pNext(next) {}
        bool IsFree() const { return pNext == nullptr; }
        K key;
        T value;
        Entry* pNext;
    };
    struct Iterator
    {
        Iterator(Entry* entry, Entry* end) : pEntry(entry), pEnd(end) {}
        Entry* pEntry;
        Entry* pEnd;
    };
    __forceinline Iterator Find(const K& key)
    {
        Entry* result = nullptr;
        if (pEntries) {
            Entry* entry = pEntries + (HashKey(key) & (uiCapacity - 1));
            if (entry && !entry->IsFree()) {
                do {
                    if (entry->key == key)
                        {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pEnd);
            }
        }
        return Iterator(result, pEntries + uiCapacity);
    }
    __forceinline bool GetAt(const K& key, T& value)
    {
        const Iterator found = Find(key);
        if (!found.pEntry)
            return false;
        value = found.pEntry->value;
        return true;
    }
    // Searches backwards from the last entry given out.
    __forceinline Entry* GetNewEntry(Entry* entries)
    {
        Entry* free = nullptr;
        if (uiFree) {
            do {
                --uiLastFree;
                uiLastFree &= uiCapacity - 1;
                Entry* const entry = entries + uiLastFree;
                if (entry->IsFree())
                    free = entry;
            } while (!free);
            --uiFree;
        }
        return free;
    }
    // Uses a free home slot, the key's own entry or a chained entry; false when the table is full.
    __forceinline bool Insert(Entry* entries, unsigned hash, const K& key, const T& value)
    {
        if (!entries)
            return false;
        Entry* const home = entries + (hash & (uiCapacity - 1));
        if (home->IsFree()) {
            new (home) Entry(key, value, pEnd);
            --uiFree;
            return true;
        }
        Entry* entry = home;
        do {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
            entry = entry->pNext;
        } while (entry != pEnd);
        Entry* const spare = GetNewEntry(entries);
        if (!spare)
            return false;
        Entry* previous = entries + (HashKey(home->key) & (uiCapacity - 1));
        if (home == previous) {
            new (spare) Entry(key, value, home->pNext);
            home->pNext = spare;
        } else {
            while (previous->pNext != home)
                previous = previous->pNext;
            memcpy_s(spare, sizeof(Entry), home, sizeof(Entry));
            previous->pNext = spare;
            new (home) Entry(key, value, pEnd);
        }
        return true;
    }
    __forceinline void SetAt(const K& key, const T& value)
    {
        NoOpPreviousValue previousValue;
        const unsigned hash = HashKey(key);
        while (!InsertEntry(*this, pEntries, hash, key, value, previousValue))
            Rehash(*this);
    }
    unsigned pad0;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pEnd;
    void* pad18;
    Entry* pEntries;
};
typedef ScatterTable<const BGSRefAlias*, KeywordDataArray*> KeywordDataMap;
typedef ScatterTable<const BGSRefAlias*, BGSOverridePackCollection*> OverridePackMap;
typedef ScatterTable<const BGSRefAlias*, TESContainer*> ContainerMap;
typedef ScatterTable<const BGSRefAlias*, BGSKeywordForm*> KeywordMap;
typedef ScatterTable<const BGSRefAlias*, FactionArray*> FactionMap;
typedef ScatterTable<const BGSRefAlias*, PackageArray*> PackageMap;
typedef ScatterTable<const BGSRefAlias*, SpellArray*> SpellMap;
typedef ScatterTable<const BGSRefAlias*, BGSMessage*> MessageMap;
typedef ScatterTable<const BGSBaseAlias*, unsigned> ForceIntoMap;
extern "C" {
extern ForceIntoMap BGSBaseAlias_AllForceIntoMap_at_8;
extern ContainerMap BGSRefAlias_AllContainersMap_at_8;
extern SpellMap BGSRefAlias_AllSpellArraysMap_at_8;
extern FactionMap BGSRefAlias_AllFactionArraysMap_at_8;
extern PackageMap BGSRefAlias_AllPackageArraysMap_at_8;
extern KeywordMap BGSRefAlias_AllKeywordDataMap_at_8;
extern MessageMap BGSRefAlias_AllDisplayNamesMap_at_8;
extern OverridePackMap BGSRefAlias_AllOverridePacksMap_at_8;
extern KeywordDataMap BGSRefAlias_AllLinkedAliasAMap_at_8;
void BSTScatterTableBase_Rehash_BGSBaseAlias_uint(ForceIntoMap*);
void BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(ContainerMap*);
void BSTScatterTableBase_Rehash_SpellItem(SpellMap*);
void BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(FactionMap*);
void BSTScatterTableBase_Rehash_TESPackage(PackageMap*);
void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(KeywordMap*);
void BSTScatterTableBase_Rehash_BGSMessage(MessageMap*);
void BSTScatterTableBase_Rehash_BGSOverridePackCollection(OverridePackMap*);
void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(KeywordDataMap*);
}
inline void Rehash(ForceIntoMap& map) { BSTScatterTableBase_Rehash_BGSBaseAlias_uint(&map); }
inline void Rehash(ContainerMap& map) { BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(&map); }
inline void Rehash(SpellMap& map) { BSTScatterTableBase_Rehash_SpellItem(&map); }
inline void Rehash(FactionMap& map) { BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(&map); }
inline void Rehash(PackageMap& map) { BSTScatterTableBase_Rehash_TESPackage(&map); }
inline void Rehash(KeywordMap& map) { BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(&map); }
inline void Rehash(MessageMap& map) { BSTScatterTableBase_Rehash_BGSMessage(&map); }
inline void Rehash(OverridePackMap& map) { BSTScatterTableBase_Rehash_BGSOverridePackCollection(&map); }
inline void Rehash(KeywordDataMap& map) { BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(&map); }
template <class K, class T> __forceinline bool InsertEntry(ScatterTable<K, T>& map, typename ScatterTable<K, T>::Entry* entries, unsigned hash, const K& key, const T& value, NoOpPreviousValue&) { return map.Insert(entries, hash, key, value); }
extern "C" bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(FactionMap* map, FactionMap::Entry* entries, unsigned hash, const BGSRefAlias* const& key, FactionArray* const& value, NoOpPreviousValue&) { return map->Insert(entries, hash, key, value); }
extern "C" bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(PackageMap* map, PackageMap::Entry* entries, unsigned hash, const BGSRefAlias* const& key, PackageArray* const& value, NoOpPreviousValue&) { return map->Insert(entries, hash, key, value); }
extern "C" bool BSTScatterTableKernel_SetAt_BGSBaseAlias_NoOpPreviousValueFunctor(ForceIntoMap* map, ForceIntoMap::Entry* entries, unsigned hash, const BGSBaseAlias* const& key, const unsigned& value, NoOpPreviousValue&) { return map->Insert(entries, hash, key, value); }
inline bool InsertEntry(FactionMap& map, FactionMap::Entry* entries, unsigned hash, const BGSRefAlias* const& key, FactionArray* const& value, NoOpPreviousValue& previous) { return BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(&map, entries, hash, key, value, previous); }
inline bool InsertEntry(PackageMap& map, PackageMap::Entry* entries, unsigned hash, const BGSRefAlias* const& key, PackageArray* const& value, NoOpPreviousValue& previous) { return BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(&map, entries, hash, key, value, previous); }
inline bool InsertEntry(ForceIntoMap& map, ForceIntoMap::Entry* entries, unsigned hash, const BGSBaseAlias* const& key, const unsigned& value, NoOpPreviousValue& previous) { return BSTScatterTableKernel_SetAt_BGSBaseAlias_NoOpPreviousValueFunctor(&map, entries, hash, key, value, previous); }

extern "C" const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;               // the null handle
extern "C" const ReferenceHandle& TESObjectREFR_GetHandle(TESObjectREFR*, ReferenceHandle*);     // TESObjectREFR::GetHandle
// The reference count of a reference is in its second base class.
inline BSHandleRefObject* QRefObject(TESObjectREFR* reference) { return reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<unsigned char*>(reference) + 0x20); }
class ReferencePointer
{
public:
    explicit ReferencePointer(TESObjectREFR* reference) : pReference(reference) { if (pReference) QRefObject(pReference)->IncRefCount(); }
    ~ReferencePointer() { if (pReference) QRefObject(pReference)->DecRefCount(); }
    TESObjectREFR* Get() const { return pReference; }
private:
    ReferencePointer(const ReferencePointer&);
    void operator=(const ReferencePointer&);
    TESObjectREFR* pReference;
};
class BGSStoryEventManager
{
public:
    unsigned GetEventIndex(unsigned event) const;
    unsigned GetEventMemberIndex(unsigned event, unsigned member) const;
};

class TESQuest;
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    BSFixedString cAliasName;             // 0x08
    TESQuest* pOwnerQuest;                    // 0x10
    unsigned uiAliasID;                   // 0x18
    unsigned uiFlags;                     // 0x1c
    unsigned short sFillType;             // 0x20
};
// Until the forms are linked, a form pointer holds the form ID.
template <class T> inline T* AsPointer(unsigned formID) { return reinterpret_cast<T*>(static_cast<uintptr_t>(formID)); }

class BGSRefAlias : public BGSBaseAlias
{
public:
    virtual bool Load(TESFile* apFile);

    enum FILL_TYPE { FILL_CONDITIONS, FILL_FORCED, FILL_FROM_ALIAS, FILL_FROM_EVENT, FILL_CREATED, FILL_FROM_EXTERNAL, FILL_UNIQUE_ACTOR, FILL_NEAR_ALIAS };
    struct ConditionFillData { TESForm* pClosestTo; };
    struct FromAliasFillData { unsigned uiAlias; TESForm* pRefType; };
    struct FromEventFillData { uint64_t uiEvent; uint64_t uiData; };
    struct CreatedFillData { TESForm* pObject; uint64_t uiCreateAt; uint64_t uiLevel; };
    struct FromExternalFillData { TESForm* pQuest; uint64_t uiAlias; };
    struct UniqueActorFillData { TESForm* pActor; };
    struct NearAliasFillData { uint64_t uiAlias; uint64_t uiType; };
    union GenericFillData
    {
        ReferenceHandle Forced;
        uint64_t uiBits[3];
    };
    unsigned QForcedEventData() const;
    unsigned QForcedFromEvent() const;
    bool QRunOnAllEventRefs() const;
protected:
    void SetDeathItem(TESLevItem* item);
    void SetForcedVoiceType(BGSVoiceType* voice);
    CreatedFillData* QCreatedFillData();
    FromAliasFillData* QFromAliasFillData();
    FromEventFillData* QFromEventFillData();
    NearAliasFillData* QNearAliasFillData();
    UniqueActorFillData* QUniqueActorFillData();

    GenericFillData FillData;             // 0x28
    TESCondition* pConditions;            // 0x40
};
extern "C" BGSRefAlias::ConditionFillData* BGSRefAlias_QConditionalFillData(BGSRefAlias*);
extern "C" ReferenceHandle* BGSRefAlias_QForcedFillData(BGSRefAlias*);
extern "C" BGSRefAlias::FromExternalFillData* BGSRefAlias_QFromExternalFillData(BGSRefAlias*);      // QFromExternalFillData
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned);                 // TESForm::GetFormByNumericID
extern "C" void TESForm_AddCompileIndex(unsigned&, TESFile*);          // TESForm::AddCompileIndex

bool BGSRefAlias::Load(TESFile* apFile)
{
    if (!apFile || apFile->GetTESChunk() != 'TSLA')
        return false;
    if (!apFile->NextChunk())
        return false;

    sFillType = FILL_CONDITIONS;
    FillData.uiBits[0] = 0xffffffff;
    BGSKeywordForm* pKeywords = nullptr;
    TESContainer* pContainer = nullptr;
    BGSOverridePackCollection* pOverridePacks = nullptr;
    KeywordDataArray* pKeywordDataA = nullptr;
    for (unsigned chunk = apFile->GetTESChunk(); chunk != 'DELA'; chunk = apFile->GetTESChunk()) {
        // Make sure that the data which the chunk goes to exists.
        switch (static_cast<int>(chunk)) {
        case 'ALLA':
            BGSRefAlias_AllLinkedAliasAMap_at_8.GetAt(this, pKeywordDataA);
            if (!pKeywordDataA) {
                pKeywordDataA = new KeywordDataArray();
                BGSRefAlias_AllLinkedAliasAMap_at_8.SetAt(this, pKeywordDataA);
            }
            break;
        case 'ROCE': case 'LPCF': case 'RLCR': case 'ROCO': case 'ROPS': case 'ROWG':
            BGSRefAlias_AllOverridePacksMap_at_8.GetAt(this, pOverridePacks);
            if (!pOverridePacks) {
                pOverridePacks = new BGSOverridePackCollection();
                BGSRefAlias_AllOverridePacksMap_at_8.SetAt(this, pOverridePacks);
            }
            break;
        case 'DEOC': case 'OTNC': case 'TCOC':
            BGSRefAlias_AllContainersMap_at_8.GetAt(this, pContainer);
            if (!pContainer) {
                pContainer = new TESContainer();
                BGSRefAlias_AllContainersMap_at_8.SetAt(this, pContainer);
            }
            break;
        case 'ZISK':
            BGSRefAlias_AllKeywordDataMap_at_8.GetAt(this, pKeywords);
            if (!pKeywords) {
                pKeywords = new BGSKeywordForm();
                BGSRefAlias_AllKeywordDataMap_at_8.SetAt(this, pKeywords);
            }
            break;
        case 'IDLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            SetDeathItem(AsPointer<TESLevItem>(uitempint));
            break;
        }
        case 'VFLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            SetForcedVoiceType(AsPointer<BGSVoiceType>(uitempint));
            break;
        }
        }
        switch (static_cast<int>(chunk)) {
        case 'MANF':
            if (apFile->chunkSize == 4) {
                apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
            } else {
                unsigned uiflags = 0;
                apFile->GetChunkData(&uiflags, sizeof(uiflags));
                uiFlags = static_cast<unsigned short>(uiflags);
            }
            break;
        case 'DILA': {
            char temp[0x104];
            apFile->GetChunkData(temp, sizeof(temp));
            cAliasName = temp;
            break;
        }
        case 'MANQ':
            uiFlags |= 4;
            break;
        case 'MANO':
            uiFlags |= 2;
            break;
        case 'MANB':
            uiFlags |= 1;
            break;
        case 'RFLA': {
            sFillType = FILL_FORCED;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            TESForm_AddCompileIndex(uitempint, apFile);
            const TESForm* const pform = TESForm_GetFormByNumericID(uitempint);
            const ReferencePointer ptemp(pform ? const_cast<TESForm*>(pform)->IsReference() : nullptr);
            if (ptemp.Get()) {
                ReferenceHandle handle;
                *BGSRefAlias_QForcedFillData(this) = TESObjectREFR_GetHandle(ptemp.Get(), &handle);
            } else {
                cAliasName.QString();
            }
            break;
        }
        case 'AFLA': {
            sFillType = FILL_FROM_ALIAS;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QFromAliasFillData()->uiAlias = uitempint;
            break;
        }
        case 'TRLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QFromAliasFillData()->pRefType = AsPointer<TESForm>(uitempint);
            break;
        }
        case 'EFLA': {
            sFillType = FILL_FROM_EVENT;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QFromEventFillData()->uiEvent = uitempint;
            QFromEventFillData()->uiEvent = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventIndex(QForcedFromEvent());
            break;
        }
        case 'DFLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QFromEventFillData()->uiData = uitempint;
            if (QForcedEventData() != 0xffffffff && !QRunOnAllEventRefs())
                QFromEventFillData()->uiData = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(QForcedFromEvent(), QForcedEventData());
            break;
        }
        case 'OCLA': {
            sFillType = FILL_CREATED;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QCreatedFillData()->pObject = AsPointer<TESForm>(uitempint);
            break;
        }
        case 'ACLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QCreatedFillData()->uiCreateAt = uitempint;
            break;
        }
        case 'LCLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QCreatedFillData()->uiLevel = uitempint;
            break;
        }
        case 'QELA': {
            sFillType = FILL_FROM_EXTERNAL;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            BGSRefAlias_QFromExternalFillData(this)->pQuest = AsPointer<TESForm>(uitempint);
            break;
        }
        case 'AELA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            BGSRefAlias_QFromExternalFillData(this)->uiAlias = uitempint;
            break;
        }
        case 'AULA': {
            sFillType = FILL_UNIQUE_ACTOR;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QUniqueActorFillData()->pActor = AsPointer<TESForm>(uitempint);
            break;
        }
        case 'ANLA': {
            sFillType = FILL_NEAR_ALIAS;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QNearAliasFillData()->uiAlias = uitempint;
            break;
        }
        case 'TNLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            QNearAliasFillData()->uiType = uitempint;
            break;
        }
        case 'CCLA': {
            sFillType = FILL_CONDITIONS;
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            BGSRefAlias_QConditionalFillData(this)->pClosestTo = AsPointer<TESForm>(uitempint);
            break;
        }
        case 'IFLA': {
            unsigned uiforceinto = 0xffffffff;
            apFile->GetChunkData(&uiforceinto, sizeof(uiforceinto));
            if (uiforceinto != 0xffffffff)
                BGSBaseAlias_AllForceIntoMap_at_8.SetAt(this, uiforceinto);
            break;
        }
        case 'ADTC':
            if (!pConditions)
                pConditions = new TESCondition();
            pConditions->Load(apFile);
            break;
        case 'ZISK':
            pKeywords->Load(apFile);
            break;
        case 'DEOC': case 'OTNC': case 'TCOC':
            pContainer->Load(apFile);
            break;
        case 'ROCE': case 'LPCF': case 'RLCR': case 'ROCO': case 'ROPS': case 'ROWG':
            pOverridePacks->LoadOverridePack(apFile);
            break;
        case 'NDLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            if (BGSMessage* const pmessage = AsPointer<BGSMessage>(uitempint))
                BGSRefAlias_AllDisplayNamesMap_at_8.SetAt(this, pmessage);
            break;
        }
        case 'PSLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            SpellArray* pSpellsA = nullptr;
            BGSRefAlias_AllSpellArraysMap_at_8.GetAt(this, pSpellsA);
            if (!pSpellsA) {
                pSpellsA = new SpellArray();
                BGSRefAlias_AllSpellArraysMap_at_8.SetAt(this, pSpellsA);
            }
            pSpellsA->PushBack(AsPointer<SpellItem>(uitempint));
            break;
        }
        case 'CFLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            FactionArray* pFactionDataA = nullptr;
            BGSRefAlias_AllFactionArraysMap_at_8.GetAt(this, pFactionDataA);
            if (!pFactionDataA) {
                pFactionDataA = new FactionArray();
                BGSRefAlias_AllFactionArraysMap_at_8.SetAt(this, pFactionDataA);
            }
            pFactionDataA->Add(AsPointer<TESFaction>(uitempint));
            break;
        }
        case 'CPLA': {
            unsigned uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            PackageArray* pPackagesA = nullptr;
            BGSRefAlias_AllPackageArraysMap_at_8.GetAt(this, pPackagesA);
            if (!pPackagesA) {
                pPackagesA = new PackageArray();
                BGSRefAlias_AllPackageArraysMap_at_8.SetAt(this, pPackagesA);
            }
            pPackagesA->Add(AsPointer<TESPackage>(uitempint));
            break;
        }
        case 'ALLA': {
            MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
            unsigned* const uidata = static_cast<unsigned*>(buffer.pPtr);
            unsigned uicount = apFile->chunkSize / sizeof(unsigned);
            apFile->GetChunkData(uidata, uicount * sizeof(unsigned));
            uicount /= 2;
            pKeywordDataA->SetAllocSize(uicount);
            unsigned uiindex = 0;
            for (unsigned i = 0; i < uicount; ++i) {
                pKeywordDataA->Add<BGSKeyword*, unsigned>(AsPointer<BGSKeyword>(uidata[uiindex]), uidata[uiindex + 1]);
                uiindex += 2;
            }
            break;
        }
        }
        if (!apFile->NextChunk())
            return false;
    }
    if (sFillType == FILL_CONDITIONS && (!pConditions || pConditions->IsEmpty())) {
        sFillType = FILL_FORCED;
        FillData.Forced = BSUntypedPointerHandle_21_5_hNull;
    }
    return true;
}
