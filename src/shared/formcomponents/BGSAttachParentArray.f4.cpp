// Functions of shared/formcomponents/BGSAttachParentArray in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSKeyword.h"

// @f4 0x140047410  shared/formcomponents/BGSAttachParentArray.cpp:194
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAttachParentArray_ClearAllParentGroups {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class BGSAttachParentArray : public BaseFormComponent
{
public:
    void ClearAllParentGroups();

private:
    char pad08[0x10];
};


template <class T, class U>
struct BSTTuple;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }
};

typedef BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator> AttachParentGroups;


template <class K, class V, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;


template <class K, class V, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumSize> >
{
    static void NoOpFunctor(const K& arKey, const V& arValue);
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
        const entry_type* pFound = 0;
        if (pTable) {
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
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline void RemoveAt(const K& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        if (!pTable)
            return;

        entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;

        entry_type* pEnd = pSentinel;
        entry_type* pPrevious = 0;
        do {
            if (pEntry->key == akKey) {
                entry_type* pNext = pEntry->pNext;
                if (pNext == pEnd) {
                    if (pPrevious)
                        pPrevious->pNext = pEnd;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++counts.uiFree;
                break;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pEnd);
    }

    __forceinline void ReleaseIfEmpty()
    {
        unsigned int uiRemaining = uiCapacity;
        if (uiRemaining == counts.uiFree) {
            if (pTable) {
                entry_type* pEntry = pTable;
                while (uiRemaining) {
                    --uiRemaining;
                    if (pEntry->pNext) {
                        typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<K>,
                            BSTScatterTableHeapAllocator<entry_type>, 8> Traits;
                        BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->key, pEntry->value);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                }
                entry_type* pBlock = pTable;
                MemoryManager::Instance().Deallocate(pBlock, false);
                pTable = 0;
            }
            uiCapacity = 0;
            uiPackedCounts = 0;
        }
    }

    struct Counts
    {
        unsigned int uiFree;
        unsigned int uiGood;
    };

    char pad00[0x0c];
    unsigned int uiCapacity;
    union {
        Counts counts;
        uint64_t uiPackedCounts;
    };
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<const BGSAttachParentArray*, AttachParentGroups*> AttachParentGroupArrayMap;

// src: PC_PDB_2019 0x140047410
void BGSAttachParentArray::ClearAllParentGroups()
{
    AttachParentGroups* pGroups;
    if (AttachParentGroupArrayMap.GetAt(this, pGroups)) {
        AttachParentGroupArrayMap.RemoveAt(this);
        delete pGroups;
        AttachParentGroupArrayMap.ReleaseIfEmpty();
    }
}
}   // namespace ns_BGSAttachParentArray_ClearAllParentGroups
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140047620  shared/formcomponents/BGSAttachParentArray.cpp:209
namespace ns_BGSAttachParentArray_Load_TESFile {

// Reads a form's attach parent slots (APPR/PNAM) and their parent groups (GNAM/APGD) from a plugin record.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // A temporary block from the scrap heap, freed when it goes out of scope.  src: PC_PDB_2019
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* GetPtr() const { return data; }

        void* data;
    };
};

// The record chunk types.  src: PC_PDB_2019 (CHUNK_ID; the enumerator names are reasoned)
enum CHUNK_ID {
    kAttachParentGroupChunk = 0x44475041,  // APGD
    kGroupChunk = 0x4D414E47,              // GNAM
    kParentChunk = 0x4D414E50,             // PNAM
    kAttachParentChunk = 0x52505041        // APPR
};

class TESForm;

// A plugin file being loaded.  src: PC_PDB_2019
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* buffer, uint32_t size);

    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t actualChunkSize;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator name is reasoned)
enum ENUM_FORM_ID {
    kKeywordForm = 4  // KYWD
};

// A form record.  src: PC_PDB_2019
class TESForm {
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140153690
    TESFile* GetFile(int index);
    // src: PC_PDB_2019 0x1401549f0
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

// A keyword form.  src: PC_PDB_2019
class BGSKeyword : public TESForm {
};


// A list of keywords of one keyword type.  src: PC_PDB_2019
template <int KEYWORD_TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 0x1400491d0 (for type 2)
    void LoadData(TESFile* file, TESForm* form);

    void* array;
    uint32_t size;
};

// The attach parent slots of a form.  src: PC_PDB_2019
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {
public:
    // src: PC_PDB_2019 0x140046f80
    void SetParentGroupNumber(BGSKeyword* keyword, uint32_t group);

    void Load(TESFile* file, TESForm* form);
};

// src: PC_PDB_2019 0x140047620
void BGSAttachParentArray::Load(TESFile* apFile, TESForm* apOwner)
{
    switch (apFile->GetTESChunk()) {
    case kAttachParentChunk:
    case kParentChunk:
        LoadData(apFile, apOwner);
        break;
    case kGroupChunk:
    case kAttachParentGroupChunk: {
        uint32_t size = apFile->actualChunkSize;
        MemoryManager::AutoScrapBuffer buff(size, 8);
        uint32_t* data = static_cast<uint32_t*>(buff.GetPtr());
        uint32_t count = size / 4;
        apFile->GetChunkData(data, count * 4);
        for (uint32_t i = 0; i < count;) {
            uint32_t uiid = data[i++];
            uint32_t group = data[i++];
            if (group) {
                TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
                TESForm* keyword = TESForm::GetFormByNumericID(uiid);
                if (keyword && keyword->formType == kKeywordForm) {
                    SetParentGroupNumber(static_cast<BGSKeyword*>(keyword), group);
                }
            }
        }
        break;
    }
    }
}
}   // namespace ns_BGSAttachParentArray_Load_TESFile

// @f4 0x1400491d0  shared/tesforms/character/BGSKeyword.h:422
namespace ns_BGSTypedKeywordValueArray_2_LoadData_TESFile {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 2 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1400491d0
template <>
void BGSTypedKeywordValueArray<2>::LoadData(TESFile* apFile, TESForm* apOwner) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer buff(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(buff.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apOwner);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(2));
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_LoadData_TESFile
