// Functions of game/savegame/BGSSaveLoadGlobalData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/Calendar.h"

// @f4 0x140ce50b0  game/savegame/BGSSaveLoadGlobalData.cpp:336
namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile_2 {
class BSStorage;
extern "C" void BSStorage_dtor(BSStorage* storage);  // BSStorage destructor.

class BSStorage {
    const void* storageVtable;
    uint32_t streamBufferSize;
    void* streamBuffer;
    bool ownsStreamBuffer;
public:
    ~BSStorage() { BSStorage_dtor(this); }
};

class LoadStorageWrapper : public BSStorage {
    BGSSaveLoadFile* file;
    uint32_t startPosition;
public:
    LoadStorageWrapper(BGSSaveLoadFile& file);
};

class BSInputEnableManager {
public:
    bool LoadGame(const BSStorage& storage);
};
class GameVM {
public:
    void LoadGame(const BSStorage& storage);
};

extern "C" BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" const char str_Unknown_global_data_type_u_in_LoadGlobal[];
void SaveGameWarning(const char* format, ...);

class BGSSaveLoadGlobalData {
public:
    static bool LoadGlobalData(uint32_t type, BGSSaveLoadFile* file);
};

// src: PC_PDB_2019 0x140ce50b0
bool BGSSaveLoadGlobalData::LoadGlobalData(uint32_t auiGlobalDataType, BGSSaveLoadFile* apFile) {
    LoadStorageWrapper kstorage(*apFile);
    bool loaded = false;
    switch (auiGlobalDataType) {
    case 9:
        loaded = BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->LoadGame(kstorage);
        break;
    case 1001:
        BSTSingletonSDMBase_pinstanceS_GameVM->LoadGame(kstorage);
        loaded = true;
        break;
    default:
        SaveGameWarning(str_Unknown_global_data_type_u_in_LoadGlobal, auiGlobalDataType);
        break;
    }
    return loaded;
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile_2

// @f4 0x140ce64e0  game/savegame/BGSSaveLoadGlobalData.cpp:851
namespace ns_BGSSaveLoadGlobalData_LoadGlobals {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

class TESGlobal : public TESForm {
public:
    unsigned char pad20[0x10];
    float fValue;   // 0x30

    bool TestBoolFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
    ScrapHeap* pHeap;
    E* pEntries;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

extern unsigned char BSTScatterTableKernel_deadbeef_TESGlobal_bool;

template <class T>
class BSTScatterTableKernel {
public:
    typedef typename T::key_type key_type;
    typedef typename T::mapped_type mapped_type;
    typedef typename T::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    BSTScatterTableKernel()
    {
        uiCapacity = 0;
        uiFreeCount = 0;
        uiFreeIdx = 0;
        pEOL = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_TESGlobal_bool);
    }

    template <class F>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, F& arFunctor);

    unsigned int uiPad;         // 0x0
    unsigned int uiCapacity;    // 0x4
    unsigned int uiFreeCount;   // 0x8
    unsigned int uiFreeIdx;     // 0xc
    entry_type* pEOL;           // 0x10
};


class BGSSaveLoadGlobalData;

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T> {
    friend class BGSSaveLoadGlobalData;
protected:
    BSTScatterTableBase() {}
    __declspec(noalias) ~BSTScatterTableBase();
private:
    __declspec(noalias) void Rehash();
protected:
    typename T::allocator_type kAllocator;   // 0x18
};

struct BSTHashMapHeader_ce64e0 {
    unsigned __int64 uiHeader;
};

template <class K, class V>
class BSTScrapHashMap
    : public BSTHashMapHeader_ce64e0, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};


class BGSConstructFormsInAllFilesMap {
public:
    void AddForm(TESForm* apForm, unsigned int auiFile);
};


struct GlobalFormArray {
    unsigned char pad00[0x170];
    TESGlobal** pData;
    unsigned int uiCapacity;
    unsigned int pad17c;
    unsigned int uiSize;

    TESGlobal** begin()
    {
        if (!uiSize)
            return 0;
        return pData;
    }
    TESGlobal** end()
    {
        if (!uiSize)
            return 0;
        return pData + uiSize;
    }
};

inline unsigned int CalculateHash(TESGlobal* apKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
    return uiHash;
}

struct FormSystem {
    unsigned char pad00[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsMap;
};

extern GlobalFormArray* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern FormSystem* pSaveLoadGame;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BGSSaveLoadGlobalData {
protected:
    static void LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140ce64e0
void BGSSaveLoadGlobalData::LoadGlobals(BGSLoadGameBuffer* apLoadGameBuffer)
{
    typedef BSTScrapHashMap<TESGlobal*, bool> GlobalsMapType;
    typedef GlobalsMapType::entry_type Entry;

    BGSConstructFormsInAllFilesMap* pConstructMap = &pSaveLoadGame->kConstructFormsMap;
    GlobalsMapType GlobalsMap;

    GlobalFormArray* pArray = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    for (TESGlobal** pIt = pArray->begin(), **pEnd = pArray->end(); pIt != pEnd; ++pIt) {
        TESGlobal* pGlobal = *pIt;
        if (!pGlobal)
            continue;
        TESGlobal* pKey = pGlobal;
        bool bValue = true;
        GlobalsMapType::NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalculateHash(pGlobal);
        while (!GlobalsMap.SetAt(GlobalsMap.kAllocator.pEntries, uiHash, pKey, bValue, kFunctor))
            GlobalsMap.Rehash();
    }

    Entry* pEntries = GlobalsMap.kAllocator.pEntries;
    Entry* pEOL = GlobalsMap.pEOL;
    unsigned int uiRemoved = GlobalsMap.uiFreeCount;
    unsigned int uiCapacity = GlobalsMap.uiCapacity;
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    if (uiCount) {
        for (unsigned int i = 0; i < uiCount; ++i) {
            unsigned int uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            TESGlobal* pGlobal = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(uiFormID));
            float fValue = 0.0f;
            apLoadGameBuffer->LoadDataEndian(&fValue, 4, 4);
            if (!pGlobal)
                continue;
            if (!pGlobal->TestBoolFlag(6))
                pGlobal->fValue = fValue;
            unsigned int uiHash = CalculateHash(pGlobal);
            if (!pEntries)
                continue;
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (!pEntry->next)
                continue;
            Entry* pPrev = 0;
            Entry* pFound = 0;
            do {
                if (pEntry->key == pGlobal) {
                    pFound = pEntry;
                    break;
                }
                pPrev = pEntry;
                pEntry = pEntry->next;
            } while (pEntry != pEOL);
            if (!pFound)
                continue;
            pEntry = pFound;
            Entry* pNext = pEntry->next;
            if (pNext == pEOL) {
                if (pPrev)
                    pPrev->next = pEOL;
                pEntry->next = 0;
            } else {
                pEntry->next = 0;
                memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                pNext->next = 0;
            }
            ++uiRemoved;
        }
        GlobalsMap.uiFreeCount = uiRemoved;
    }

    Entry* pCur = 0;
    Entry* pLimit = 0;
    if (pEntries) {
        pCur = pEntries;
        pLimit = pEntries + uiCapacity;
        for (bool b = true; b;) {
            if (pCur < pLimit && !pCur->next)
                ++pCur;
            else
                b = false;
        }
    }
    while (pCur != (pEntries ? pEntries + uiCapacity : 0)) {
        TESGlobal* pGlobal = 0;
        if (pCur)
            pGlobal = pCur->key;
        if (!pGlobal->TestBoolFlag(6))
            pConstructMap->AddForm(pGlobal, 0);
        do
            ++pCur;
        while (pCur < pLimit && !pCur->next);
    }
    BSTSingletonSDMBase_pinstanceS_Calendar->SetRawDaysPassed();
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobals
