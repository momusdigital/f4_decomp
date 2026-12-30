// Functions of game/savegame/BGSSaveLoadReferencesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140cfd120  game/savegame/BGSSaveLoadReferencesMap.cpp:123
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

// The allocator part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

// The count part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool RemoveAt(Entry* apTable, unsigned int aHashValue, const Key& aKey, Value& arValue)
    {
        if (!apTable)
            return false;
        Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (!entry->pNext)
            return false;
        Entry* prev = 0;
        do {
            if (entry->key == aKey) {
                Entry* next = entry->pNext;
                arValue = entry->value;
                if (next == pTerminator) {
                    if (prev)
                        prev->pNext = pTerminator;
                    entry->pNext = 0;
                } else {
                    entry->pNext = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->pNext = 0;
                }
                ++uiFree;
                return true;
            }
            prev = entry;
            entry = entry->pNext;
        } while (entry != pTerminator);
        return false;
    }

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
    static void CalculateHashOut(unsigned int& arHash, const Key& aKey)
    {
        BSCRC32::GenerateCRC(arHash, aKey, 0);
    }
    __forceinline bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline bool RemoveAt(const Key& aKey, Value& arValue)
    {
        unsigned int hash = CalculateHash(aKey);
        return Kernel::RemoveAt(this->pTable, hash, aKey, arValue);
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BGSCellNumericIDArrayMap : public BSTHashMap<uint32_t, BSTArray<uint32_t>*> {
};

class TESFileArray;
class TESForm {
public:
    void* vtable;          // 00
    TESFileArray* pSourceFiles;    // 08
    uint32_t iFormFlags;   // 10
    uint32_t iFormID;      // 14
    char pad18[0x18];      // 18
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsCellFlag13() const { return (iFormFlags >> 13) & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char pad30[0x10];               // 30
    uint16_t sCellFlags;            // 40
    char pad42[0x86];               // 42
    TESWorldSpace* pWorldSpace;     // c8
};

class BGSReconstructFormsInAllFilesMap;

class BGSSaveLoadReferencesMap {
public:
    void LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms);
    void LoadChangedReference(uint32_t auiFormID, BGSReconstructFormsInAllFilesMap* apReconstructForms);

    static uint32_t MakeCellID(int aiX, int aiY) { return (uint32_t)(aiX << 16) | (uint16_t)aiY; }

    BSTHashMap<uint32_t, uint32_t> MovedReferencesMap;                           // 00
    BGSCellNumericIDArrayMap InteriorReferencesMap;                             // 30
    BSTHashMap<uint32_t, BGSCellNumericIDArrayMap*> WorldspaceReferencesMap;    // 60
    uint64_t Lock;                                                              // 90
};

// src: PC_PDB_2019 0x140cfd120
void BGSSaveLoadReferencesMap::LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms)
{
    BGSCellNumericIDArrayMap* pMap = 0;
    uint32_t uiID;
    if (apCell->IsInterior() || apCell->IsCellFlag13()) {
        uiID = apCell->iFormID;
        pMap = &InteriorReferencesMap;
    } else {
        uiID = MakeCellID((int16_t)apCell->GetDataX(), (int16_t)apCell->GetDataY());
        uint32_t uiWorldSpaceID = apCell->GetWorldSpace()->iFormID;
        WorldspaceReferencesMap.GetAt(uiWorldSpaceID, pMap);
    }
    if (pMap) {
        BSTArray<uint32_t>* pArray = 0;
        if (pMap->RemoveAt(uiID, pArray) && pArray) {
            for (uint32_t i = 0; i < pArray->size; ++i)
                LoadChangedReference((*pArray)[i], apReconstructForms);
            delete pArray;
        }
    }
}
