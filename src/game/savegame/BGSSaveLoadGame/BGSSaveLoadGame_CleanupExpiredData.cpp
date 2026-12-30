#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "ENUM_FORM_ID.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "types/BGSSaveLoadReferencesMap.h"
#include "types/BGSSaveLoadHistory.h"

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct ThreadFlags {
    unsigned int bSkip : 1;
    unsigned int unk01 : 31;
};
extern __declspec(thread) ThreadFlags BGSSaveLoadGame_iThreadSpecificFlags;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

class ScrapHeap {
public:
    void Deallocate(void* memory);
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// ---- hash map of change records (layout and SetAt as in BGSSaveLoadChangesMap::AddChangeFlags)

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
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
    uint64_t pScrapHeap;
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
    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    template <class F>
    __forceinline bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        if (functor(entry->GetValue())) {
                            Entry* next = entry->GetNext();
                            removed = true;
                            if (next == sentinel) {
                                if (previous)
                                    previous->SetNext(sentinel);
                                entry->~Entry();
                            } else {
                                entry->~Entry();
                                entry->Relocate(*next);
                                next->SetNext(0);
                            }
                            ++freeCount;
                        }
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t pScrapHeap;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cd8f10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

struct GatherChangedFormsFunctor;

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    uint32_t QSize() const { return this->size - this->freeCount; }

    // ForEachImpl<GatherChangedFormsFunctor>
    void ForEachImpl(GatherChangedFormsFunctor& functor) const;

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    uint32_t size() const { return table.QSize(); }

    uint64_t pScrapHeap;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

// ---- change records

enum INITIAL_DATA_TYPE {
    INITIAL_TYPE_NONE = 0,
};

class BGSChangeFlags {
public:
    BGSChangeFlags() : iFlags(0) {}
    bool QFlag(unsigned int shift) const { return ((iFlags >> shift) & 1) != 0; }

    unsigned int iFlags;
};

class BGSSaveLoadFormInfo {
public:
    ENUM_FORM_ID GetFormType();

    unsigned char cFormTypeAndFlags;
    unsigned char cVersion;
};

class BGSUnloadedFormBuffer {
public:
    BGSUnloadedFormBuffer() : pBuffer(0) {}

    char* QBuffer() const { return pBuffer; }
    BGSSaveLoadFormInfo* GetFormInfo() const { return reinterpret_cast<BGSSaveLoadFormInfo*>(pBuffer); }
    ENUM_FORM_ID GetFormType() const { return GetFormInfo()->GetFormType(); }
    unsigned char GetVersion() const { return GetFormInfo()->cVersion; }
    void Release()
    {
        char* pdata = pBuffer;
        MemoryManager::Instance().Deallocate(pdata, false);
        pBuffer = 0;
    }

    unsigned int CopyData(char* apBuffer, unsigned int auiSize) const;
    void Initialize(char* apData, unsigned int auiSize, ENUM_FORM_ID aeFormType, unsigned char acVersion);
    unsigned int GetUncompressedSize() const;

    char* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() : changeFlags(), Buffer() {}
    BGSFormChanges(const BGSFormChanges& other) : changeFlags(other.changeFlags) { Buffer.pBuffer = other.Buffer.pBuffer; }

    BGSChangeFlags changeFlags;
    BGSUnloadedFormBuffer Buffer;
};


class BGSSaveLoadChangesMap : public BSTHashMap<unsigned int, BGSFormChanges, BSTDefaultScatterTable> {
public:
    BSReadWriteLock RWLock;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int aiFormID, ENUM_FORM_ID aeFormType, BGSChangeFlags aChangeFlags);
    static unsigned int GetInitialDataTypeDataSize(INITIAL_DATA_TYPE aeType);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& arBuffer, INITIAL_DATA_TYPE aeType, void* apData);
};

struct CELL_INITIAL_DATA {
    unsigned int iWorldSpaceID;
    int iCellX;
    int iCellY;
    unsigned int iDetachTime;
};

struct REFR_INITIAL_DATA {
    unsigned int iCellID;
    unsigned int unk04;
    NiPoint3 Angle;
    NiPoint3 Location;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
};

namespace BGSSaveLoadUtilities {
template <int SIZE>
class ScrapBuffer {
public:
    ScrapBuffer(unsigned int auiSize);
    ~ScrapBuffer()
    {
        if (pBuffer != cBuffer)
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
    }

    char cBuffer[SIZE];
    char* pBuffer;
};
}

unsigned int LoadVariableSizedValueFromBuffer(char* apBuffer, unsigned int& auiValue);
void SaveGameWarning(const char* apFormat, ...);

// ---- forms

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    void GetDataXandY(int& aiX, int& aiY) const;
    static unsigned int GetHoursToClearCorpses();
    unsigned int GetDetachTime() const; // GetDetachTime

    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    unsigned short cCellFlags;
    uint16_t sCellGameFlags;
    uint32_t unk044;
    uint64_t spExtraList_pPtr;
    uint64_t pCellDataInterior;
    uint64_t pCellLand;
    uint64_t unk060;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t spAutoWater_pPtr;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t WaterSet_pTerminator;
    uint64_t unk0b0;
    uint64_t WaterSet_pTable;
    uint64_t unk0c0;
    TESWorldSpace* pWorldSpace;
};

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int aiFormID);
};

class Calendar {
public:
    unsigned int GetHoursPassed() const;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern const char str_During_cleanup_form_08X_with_changeflags[];
extern const char str_CleanupExpiredData_removed_havok_from_u[];

TESForm* TESForm_GetFormByNumericID(unsigned int aiFormID);                         // TESForm::GetFormByNumericID
bool TESObjectREFR_IsReferenceFormType(ENUM_FORM_ID aeFormType);                           // TESObjectREFR::IsReferenceFormType
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRef);                    // TESObjectREFR::GetWorldspace
bool TESObjectREFR_MoveToEditorLocation(TESObjectREFR* apRef, TESForm* apForm, bool abFlag); // TESObjectREFR::MoveToEditorLocation

inline int Floor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (value - whole >= 0.0f)
        return static_cast<int>(whole);
    whole -= 1.0f;
    return static_cast<int>(whole);
}

// ---- the expired-cell tree (BSTBTree<__int64, int>, nodes of 128 bytes from an object arena)

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    uint64_t pScrapHeap;
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apMemory) const;
};

struct ExpiredCellMapEntry {
    __int64 key;
    int value;
};

struct ExpiredCellNode {
    ExpiredCellMapEntry entries[4];
    ExpiredCellNode* children[5];
    uint32_t count;
};

class ExpiredCellMap : public BSTObjectArenaScrapAlloc {
public:
    struct NoOpFunctor {
    };

    ExpiredCellMap() : uiSize(0), uiNodeBytes(4), pRoot(0), pFree(0)
    {
        ExpiredCellNode* pnode = static_cast<ExpiredCellNode*>(Allocate(128));
        pnode->count = 0;
        pnode->children[0] = 0;
        pRoot = pnode;
    }

    ~ExpiredCellMap()
    {
        ExpiredCellNode* proot = pRoot;
        if (proot) {
            NoOpFunctor functor;
            uint32_t count = proot->count;
            if (count) {
                ExpiredCellNode** pchild = proot->children;
                do {
                    BSTBTreePolicy_ClearNode_int64(pchild, functor, true);
                    ++pchild;
                } while (--count);
                BSTBTreePolicy_ClearNode_int64(pchild, functor, true);
            }
            Deallocate(proot);
            uiNodeBytes -= 4;
        }
        ExpiredCellNode* pfree = pFree;
        pRoot = 0;
        while (pfree) {
            ExpiredCellNode* pcurrent = pfree;
            pfree = pfree->children[0];
            Deallocate(pcurrent);
        }
        uiSize = 0;
    }

    bool Contains(const __int64& key) const
    {
        ExpiredCellNode* pnode = pRoot;
        while (pnode) {
            uint32_t count = pnode->count;
            uint32_t low = 0;
            uint32_t high = count;
            while (low < high) {
                uint32_t mid = (high + low) >> 1;
                if (key <= pnode->entries[mid].key)
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && pnode->entries[high].key == key)
                return true;
            pnode = pnode->children[high];
        }
        return false;
    }

    // SetAtImpl
    bool BSTBTreePolicy_SetAtImpl_int64_int_ExpiredCellMapEntry_BSTObjectArenaScrapAlloc(const __int64& key, const int& value);
    // ClearNode<NoOpFunctor>
    void BSTBTreePolicy_ClearNode_int64(ExpiredCellNode** apNode, NoOpFunctor& functor, bool abFree);

    uint32_t uiSize;
    uint32_t uiNodeBytes;
    ExpiredCellNode* pRoot;
    ExpiredCellNode* pFree;
};

struct ChangedFormData {
    unsigned int iFormID;
    BGSChangeFlags kChangeFlags;
};

struct GatherChangedFormsFunctor {
    GatherChangedFormsFunctor(uint32_t count) : kFormIDs(count) {}

    BSTArray<ChangedFormData, BSScrapArrayAllocator> kFormIDs;
};

// ---- the save game



class BGSSaveLoadGame {
public:
    void CleanupExpiredData();

    uint64_t SavedFiles_FileA_pBuffer;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t SavedFiles_SmallFileA_pBuffer;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t WorldspaceFormIDMap_FormIDToIndexMap_pTerminator;
    uint64_t unk050;
    uint64_t WorldspaceFormIDMap_FormIDToIndexMap_pTable;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t WorldspaceFormIDMap_IndexToFormIDMap_pTerminator;
    uint64_t unk080;
    uint64_t WorldspaceFormIDMap_IndexToFormIDMap_pTable;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t QueuedInitPackageLocationsActorMap_pTerminator;
    uint64_t unk0b8;
    uint64_t QueuedInitPackageLocationsActorMap_pTable;
    uint64_t QueuedMoveToEditorLocationArray_pBuffer;
    uint64_t unk0d0;
    uint64_t unk0d8;
    BGSSaveLoadReferencesMap ReferencesMap;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t ChangedFormIDMap_pTerminator;
    uint64_t unk198;
    uint64_t ChangedFormIDMap_pTable;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t ReconstructForms_pTerminator;
    uint64_t unk1c8;
    uint64_t ReconstructForms_pTable;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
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
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t FormIDMap_FormIDToIndexMap_pTerminator;
    uint64_t unk2d8;
    uint64_t FormIDMap_FormIDToIndexMap_pTable;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t FormIDMap_IndexToFormIDMap_pTerminator;
    uint64_t unk308;
    uint64_t FormIDMap_IndexToFormIDMap_pTable;
    uint64_t unk318;
    BGSSaveLoadHistory History;
    uint64_t FormDataArray_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned int iGlobalFlags;
};

// src: PC_PDB_2019 0x140cdd220
void BGSSaveLoadGame::CleanupExpiredData()
{
    bool wasClear = !BGSSaveLoadGame_iThreadSpecificFlags.bSkip;
    BGSSaveLoadGame_iThreadSpecificFlags.bSkip = true;

    GatherChangedFormsFunctor functor(pChangesMap->size());
    pChangesMap->table.ForEachImpl(functor);

    ExpiredCellMap ExpiredCells;
    unsigned int uiCurrentTime = BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed();
    unsigned int uiExpiredCells = 0;
    for (unsigned int i = 0; i < functor.kFormIDs.size; ++i) {
        unsigned int iformID = functor.kFormIDs[i].iFormID;
        BGSFormChanges changes;
        pChangesMap->GetAt(iformID, changes);
        if (changes.changeFlags.QFlag(30)) {
            int idetachTime = 0;
            int icellX = 0x7fffffff;
            int icellY = 0x7fffffff;
            unsigned int uiLocationID = iformID;
            if (changes.Buffer.QBuffer()) {
                ENUM_FORM_ID eformType = changes.Buffer.GetFormType();
                if (eformType == CELL_ID) {
                    INITIAL_DATA_TYPE etype = BGSSaveLoadInitialData::GetInitialDataType(iformID, eformType, changes.changeFlags);
                    if (etype) {
                        CELL_INITIAL_DATA cellData;
                        BGSSaveLoadInitialData::LoadInitialDataStruct(changes.Buffer, etype, &cellData);
                        idetachTime = cellData.iDetachTime;
                        if (etype != 3) {
                            uiLocationID = cellData.iWorldSpaceID;
                            icellX = cellData.iCellX;
                            icellY = cellData.iCellY;
                        }
                    }
                }
            } else {
                TESObjectCELL* pcell = static_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(iformID));
                if (pcell && pcell->cFormType == 0x3f) {
                    idetachTime = pcell->GetDetachTime();
                    if (!pcell->IsInterior()) {
                        uiLocationID = pcell->pWorldSpace->GetFormID();
                        pcell->GetDataXandY(icellX, icellY);
                    }
                }
            }
            if (idetachTime && uiCurrentTime - idetachTime > TESObjectCELL::GetHoursToClearCorpses()) {
                __int64 ilocationKey = uiLocationID;
                if (icellX != 0x7fffffff)
                    ilocationKey |= ((__int64)((int)(short)icellX << 16) | (unsigned short)icellY) << 32;
                ExpiredCells.BSTBTreePolicy_SetAtImpl_int64_int_ExpiredCellMapEntry_BSTObjectArenaScrapAlloc(ilocationKey, idetachTime);
                ++uiExpiredCells;
            }
        }
    }

    if (uiExpiredCells) {
        unsigned int uiProcessed = 0;
        unsigned int uiRemoved = 0;
        unsigned int uiHavokRemoved = 0;
        for (unsigned int i = 0; i < functor.kFormIDs.size; ++i) {
            unsigned int iformID = functor.kFormIDs[i].iFormID;
            BGSFormChanges changes;
            pChangesMap->GetAt(iformID, changes);
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iformID))
                continue;

            int icellX = 0;
            int icellY = 0;
            TESObjectREFR* pref = 0;
            ENUM_FORM_ID eformType = NO_FORM;
            if (changes.Buffer.QBuffer()) {
                eformType = changes.Buffer.GetFormType();
            } else {
                TESForm* pform = TESForm_GetFormByNumericID(iformID);
                if (pform) {
                    eformType = (ENUM_FORM_ID)pform->cFormType;
                    pref = pform->IsReference();
                } else {
                    SaveGameWarning(str_During_cleanup_form_08X_with_changeflags, iformID, changes.changeFlags.iFlags);
                }
            }
            if (!TESObjectREFR_IsReferenceFormType(eformType))
                continue;

            REFR_INITIAL_DATA refData;
            unsigned int uiLocationID = 0;
            if (changes.Buffer.QBuffer()) {
                INITIAL_DATA_TYPE etype = BGSSaveLoadInitialData::GetInitialDataType(iformID, eformType, changes.changeFlags);
                if (etype) {
                    BGSSaveLoadInitialData::LoadInitialDataStruct(changes.Buffer, etype, &refData);
                    uiLocationID = refData.iCellID;
                    icellX = Floor(refData.Location.x) >> 12;
                    icellY = Floor(refData.Location.y) >> 12;
                }
            } else if (pref) {
                TESObjectCELL* pcell = pref->pParentCell;
                TESWorldSpace* pworldSpace = TESObjectREFR_GetWorldSpace(pref);
                if (pcell && pcell->IsInterior()) {
                    uiLocationID = pcell->GetFormID();
                } else if (pworldSpace) {
                    float fx = pref->data.Location.x;
                    float fy = pref->data.Location.y;
                    uiLocationID = pworldSpace->GetFormID();
                    icellX = Floor(fx) >> 12;
                    icellY = Floor(fy) >> 12;
                }
            }
            if (!uiLocationID)
                continue;

            __int64 ilocationKey = uiLocationID;
            TESForm* plocation = TESForm_GetFormByNumericID(uiLocationID);
            if (!plocation || plocation->cFormType == 0x4a)
                ilocationKey |= ((__int64)((int)(short)icellX << 16) | (unsigned short)icellY) << 32;
            if (!ExpiredCells.Contains(ilocationKey))
                continue;

            bool bmoved = changes.changeFlags.QFlag(2);
            if (bmoved && !changes.changeFlags.QFlag(1) && !changes.changeFlags.QFlag(25)) {
                ++uiProcessed;
                INITIAL_DATA_TYPE etype = BGSSaveLoadInitialData::GetInitialDataType(iformID, eformType, changes.changeFlags);
                if (changes.Buffer.QBuffer() && etype == 6) {
                    BGSSaveLoadInitialData::LoadInitialDataStruct(changes.Buffer, etype, &refData);
                    ReferencesMap.RemoveMovedReference(iformID);
                    TESForm* pcellForm = TESForm_GetFormByNumericID(refData.iCellID);
                    if (pcellForm && pcellForm->cFormType == 0x4a)
                        ReferencesMap.RemoveReference(refData.iCellID, iformID, refData.Location);
                    else
                        if (iformID & 1) ReferencesMap.RemoveReference(refData.iCellID, iformID); else ReferencesMap.RemoveReference(refData.iCellID, iformID);
                }
                if (changes.changeFlags.iFlags == 4) {
                    pChangesMap->RemoveAt(iformID);
                    changes.Buffer.Release();
                    ++uiRemoved;
                } else {
                    if (changes.Buffer.QBuffer() && etype) {
                        unsigned int uiSize = changes.Buffer.GetUncompressedSize();
                        if (uiSize) {
                            unsigned char cversion = changes.Buffer.GetVersion();
                            BGSSaveLoadUtilities::ScrapBuffer<4096> originalBuffer(uiSize);
                            changes.Buffer.CopyData(originalBuffer.pBuffer, uiSize);
                            changes.Buffer.Release();
                            char* pbuffer = originalBuffer.pBuffer;
                            unsigned int uiDataSize = BGSSaveLoadInitialData::GetInitialDataTypeDataSize(etype);
                            size_t uiOffset = (size_t)uiDataSize + 1;
                            if (iformID & 1) uiOffset = uiOffset; else uiOffset = uiOffset;
                            char* pdata = pbuffer + uiOffset;
                            unsigned int uihavokDataSize = 0;
                            unsigned int uiread = LoadVariableSizedValueFromBuffer(pdata, uihavokDataSize);
                            pdata += uihavokDataSize + uiread;
                            changes.Buffer.Initialize(pdata, uiSize - (unsigned int)(pdata - pbuffer), eformType, cversion);
                        }
                        ++uiHavokRemoved;
                    }
                    changes.changeFlags.iFlags &= ~0xC;
                    pChangesMap->SetAt(iformID, changes);
                }
                if (pref)
                    TESObjectREFR_MoveToEditorLocation(pref, 0, false);
            } else if (eformType == ACHR_ID && bmoved) {
                INITIAL_DATA_TYPE etype = BGSSaveLoadInitialData::GetInitialDataType(iformID, eformType, changes.changeFlags);
                if (changes.Buffer.QBuffer() && etype) {
                    unsigned int uiSize = changes.Buffer.GetUncompressedSize();
                    if (uiSize) {
                        unsigned char cversion = changes.Buffer.GetVersion();
                        BGSSaveLoadUtilities::ScrapBuffer<4096> originalBuffer(uiSize);
                        changes.Buffer.CopyData(originalBuffer.pBuffer, uiSize);
                        char* pbuffer = originalBuffer.pBuffer;
                        size_t uiDataSize = BGSSaveLoadInitialData::GetInitialDataTypeDataSize(etype);
                        pbuffer += uiDataSize;
                        char* pdest = pbuffer;
                        ++pbuffer;
                        unsigned int uihavokDataSize = 0;
                        unsigned int uiread = LoadVariableSizedValueFromBuffer(pbuffer, uihavokDataSize);
                        if (uihavokDataSize) {
                            changes.changeFlags.iFlags = (changes.changeFlags.iFlags & ~4) | 2;
                            pbuffer += uihavokDataSize + uiread;
                            unsigned int uiNewSize = uiSize - (unsigned int)(pbuffer - pdest);
                            memmove_s(pdest, uiSize - (unsigned int)uiDataSize, pbuffer, uiNewSize - (unsigned int)uiDataSize);
                            changes.Buffer.Release();
                            changes.Buffer.Initialize(originalBuffer.pBuffer, uiNewSize, eformType, cversion);
                            pChangesMap->SetAt(iformID, changes);
                            ++uiProcessed;
                            ++uiHavokRemoved;
                        }
                    }
                }
            }
        }
        if (uiProcessed)
            History.AddNote(str_CleanupExpiredData_removed_havok_from_u, uiProcessed, uiRemoved, uiHavokRemoved);
    }

    if (!wasClear)
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = true;
    else
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = false;
}
