// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "CHUNK_ID.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"
#include "types/FORM_GROUP.h"
#include "types/FILE_HEADER.h"

// @f4 0x1402a4bc0  shared/tesforms/character/BGSCharacterTint.cpp:697
namespace ns_BGSCharacterTint_Entries_Sort {
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
  T *begin() const { return size == 0 ? 0 : static_cast<T *>(data); }
  T *end() const { return size == 0 ? 0 : static_cast<T *>(data) + size; }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> class BSTScatterTableScrapAllocator {
public:
  ScrapHeap *pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef A Allocator;
};
extern char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
namespace BGSCharacterTint {
struct PositionMap;
}
template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase() {
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
    allocator.pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pTable = 0;
  }
  unsigned uiPad;
  unsigned uiSize, uiFree, uiLastFree;
  void *pTerminator;
  typename Traits::Allocator allocator;
  void *pTable;

protected:
  ~BSTScatterTableBase();
  friend struct BGSCharacterTint::PositionMap;
};

namespace BGSCharacterTint {
class Entry;
namespace Template {
class Groups;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<
    Entry *, unsigned, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Entry *>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<
        Entry *, unsigned, BSTScatterTableDefaultKVStorage> >,
    8> >
    PositionTable;

struct PositionMap {
  void *policy;
  PositionTable table;
};

struct PositionFinder {
  Entry **ppEntry;
  PositionMap *pMap;
  unsigned *pCursor;
};
}

extern void BSTArray_ForEach_lambda_0fa61855(const BGSCharacterTint::Template::Groups *self,
                          BGSCharacterTint::PositionFinder *functor);

namespace {
struct PositionSorter {
  BGSCharacterTint::PositionMap *pMap;
};
}

typedef BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> EntryArray;

extern unsigned ArrayPartitionRecursive_lambda_4ca0cd41(EntryArray &, const PositionSorter &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_lambda_4ca0cd41(EntryArray &, const PositionSorter &, unsigned,
                          unsigned);

namespace BGSCharacterTint {
class Entries {
public:
  EntryArray EntriesA;
  void Sort(const Template::Groups *apTemplate);
};

// src: PC_PDB_2019 0x1402a4bc0
void Entries::Sort(const Template::Groups *apTemplate) {
  if (!apTemplate)
    return;
  PositionMap positionInTemplateMap;
  Entry *const *it = EntriesA.begin();
  Entry *const *end = EntriesA.end();
  for (; it != end; ++it) {
    Entry *pentry = *it;
    unsigned uicursor = 0;
    PositionFinder finder = {&pentry, &positionInTemplateMap, &uicursor};
    BSTArray_ForEach_lambda_0fa61855(apTemplate, &finder);
  }
  {
    PositionSorter sorter = {&positionInTemplateMap};
    if (EntriesA.size > 1) {
    unsigned last = EntriesA.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive_lambda_4ca0cd41(EntriesA, sorter, 0, last);
      if (pivot)
        ArrayQuickSortRecursive_lambda_4ca0cd41(EntriesA, sorter, 0, pivot - 1);
      if (pivot < EntriesA.size - 1)
        ArrayQuickSortRecursive_lambda_4ca0cd41(EntriesA, sorter, pivot + 1, last);
    }
    }
  }
}
}
}   // namespace ns_BGSCharacterTint_Entries_Sort

// @f4 0x1402a5330  shared/tesforms/character/BGSCharacterTint.cpp:93
namespace ns_BGSCharacterTint_Entry_Create {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

namespace BGSCharacterTint {

enum EntrySlot {
    kForeheadMask,
    kEyesMask,
    kNoseMask,
    kEarsMask,
    kCheeksMask,
    kMouthMask,
    kNeckMask,
    kLipColor,
    kCheekColor,
    kEyeliner,
    kEyeSocketUpper,
    kEyeSocketLower,
    kSkinTone,
    kPaint,
    kLaughLines,
    kCheekColorLower,
    kNose,
    kChin,
    kNeck,
    kForehead,
    kDirt,
    kScars,
};

enum EntryType {
    kMask,
    kPalette,
    kTextureSet,
};

namespace Template {
class Entry {
public:
    virtual ~Entry();
    char pad08[0x10];
    EntrySlot eSlot;
    const uint16_t usIDLink;
    int8_t cFlags;

    EntryType GetType() const
    {
        if (eSlot < kLipColor)
            return kMask;
        if (eSlot < kScars)
            return kPalette;
        return kTextureSet;
    }
};
}

class __declspec(novtable) Entry {
public:
    Entry(uint16_t ausIDLink) : pTemplate(0), usIDLink(ausIDLink), cTintingValue(0) {}
    virtual ~Entry();
    virtual void Slot01();
    virtual void Slot02();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    static void* operator new(size_t aSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0, false);
    }
    static void operator delete(void* apMem);

    static Entry* Create(const Template::Entry& arTemplate);

    Template::Entry* pTemplate;
    const uint16_t usIDLink;
    uint8_t cTintingValue;
};

class MaskEntry : public Entry {
public:
    MaskEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~MaskEntry();
};

class PaletteEntry : public Entry {
public:
    PaletteEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink), uiColor(0xffffffff), usColorID(0xffff) {}
    virtual ~PaletteEntry();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    uint32_t uiColor;
    uint16_t usColorID;
};

class TextureSetEntry : public Entry {
public:
    TextureSetEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~TextureSetEntry();
};

// src: PC_PDB_2019 0x1402a5330
Entry* Entry::Create(const Template::Entry& arTemplate)
{
    Entry* pentry = 0;
    switch (arTemplate.GetType()) {
    case kMask:
        pentry = new MaskEntry(arTemplate);
        break;
    case kPalette:
        pentry = new PaletteEntry(arTemplate);
        break;
    case kTextureSet:
        pentry = new TextureSetEntry(arTemplate);
        break;
    }
    if (pentry)
        pentry->SetFromTemplateDefault(arTemplate);
    return pentry;
}

}
}   // namespace ns_BGSCharacterTint_Entry_Create

// @f4 0x1402a6c90  shared/tesforms/character/BGSCharacterTint.cpp:1177
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSCharacterTint_Template_Group_Load {
#define BSTARRAY_SPECIAL_MEMBERS

enum TES_RETURN_CODE {
    kTESReturn_None = 0
};



class TESBitArrayFile;

class BSFile;
class TESFile {
public:
    bool NextChunk();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiMaxBytes);
    uint32_t GetChunkDataSize() const { return m_actualChunkSize; }

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t ThreadSafeFileMap[6];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    uint64_t m_FileInfo[4];
    FILE_HEADER fileHeaderInfo;
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<uint64_t*> listMastersData;
    uint32_t iMasterCount;
    TESFile** m_pMasterPtrs;
    uint64_t DeletedFormTime;
    uint8_t cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    void* cCreatedBy[2];
    void* cSummary[2];
    char* pDecompressedFormBuffer;
    uint32_t iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    uint32_t iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

class BGSLocalizedString {
public:
    void SetString(const char* apStr);
    void LoadChunk(TESFile& arFile);

    const char* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = reinterpret_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                new (pSlot) T(arItem);
            }
        }
        return uiIndex;
    }
};

namespace BGSCharacterTint {

enum EntrySlot {
    kSlot_None = 0
};

namespace Template {

class Entry {
public:
    static Entry* Create(EntrySlot aeSlot, uint16_t ausID, TESForm* apOwner);
    void Load(TESFile* apFile);

    void* vftable;
    BGSLocalizedString Name;
};

class Group {
public:
    void Load(TESFile* apFile, TESForm* apOwner);

    BGSLocalizedString Name;
    uint32_t ID;
    uint32_t ChargenIndex;
    BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
};

}
}

// src: PC_PDB_2019 0x1402a6c90
void BGSCharacterTint::Template::Group::Load(TESFile* apFile, TESForm* apOwner) {
    Name.LoadChunk(*apFile);
    apFile->NextChunk();

    bool bDone = false;
    while (!bDone) {
        uint32_t uislotAndID = 0;
        switch (static_cast<uint32_t>(apFile->GetTESChunk())) {
        case 0x45475454:
            if (apFile->GetChunkDataSize() > 0) {
                apFile->GetChunkData(&ChargenIndex, sizeof(ChargenIndex));
            }
            bDone = true;
            break;

        case 0x49544554:
            apFile->GetChunkData(&uislotAndID, sizeof(uislotAndID));
            {
                EntrySlot eSlot = static_cast<EntrySlot>(static_cast<uint16_t>(uislotAndID));
                Entry* pEntry = Entry::Create(eSlot, static_cast<uint16_t>(uislotAndID >> 16), apOwner);
                if (pEntry) {
                    EntriesA.Add(pEntry);
                    pEntry->Name.SetString("");
                }
                if (!apFile->NextChunk()) {
                    return;
                }
                pEntry->Load(apFile);
            }
            break;
        }
    }
}
}   // namespace ns_BGSCharacterTint_Template_Group_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402a7fa0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_40579570 {
namespace BGSCharacterTint {
namespace Template {
class Entry;
class Group;
}

class Entry
{
public:
    virtual ~Entry();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual bool IsInvalid(Template::Entry* apTemplateEntry);

    uint64_t unk08;
    uint16_t usUniqueID;
};
}

struct FindEntryFunctor
{
    uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppFound;
};

struct GroupForEachFunctor
{
    FindEntryFunctor* pInner;
};

void BSTArray_ForEach_lambda_e19177ee(void* apGroups, const GroupForEachFunctor& aFunctor);

struct GroupContainer
{
    void* pGroups;

    BGSCharacterTint::Template::Entry* GetEntryByUniqueID(uint16_t aUniqueID) const
    {
        BGSCharacterTint::Template::Entry* pFound = 0;
        void* groups = pGroups;
        FindEntryFunctor inner = { &aUniqueID, &pFound };
        GroupForEachFunctor outer = { &inner };
        BSTArray_ForEach_lambda_e19177ee(groups, outer);
        return pFound;
    }
};

struct RemoveInvalidFunctor
{
    GroupContainer* pContainer;

    bool operator()(BGSCharacterTint::Entry* apEntry) const
    {
        BGSCharacterTint::Template::Entry* pFound = pContainer->GetEntryByUniqueID(apEntry->usUniqueID);
        return pFound == 0 || apEntry->IsInvalid(pFound);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
        {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    void ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1402a7fa0
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}

template void BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>::ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_40579570
