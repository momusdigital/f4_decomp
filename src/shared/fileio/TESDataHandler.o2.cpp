// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/TableEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/OwnedObject.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/PlayerRegionState.h"
#include "TESObjectREFR.h"
#include "shared/BSSystemFile.h"

// @f4 0x140128760  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BShkbHkxDB {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_356f3084(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BShkbHkxDB(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_lambda_356f3084((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BShkbHkxDB

// @f4 0x140128780  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases_bool {
namespace BShkbHkxDB
{
  struct DBTraits; // src: PDB 1.10.155
}

// An entry bucket queue drains one released entry per Process call.
struct EntryBucketQueue
{
  char data[0x10];
};

// The database base: a large directory followed by its release queue.
struct EntryDBBase  // src: PDB 1.10.155
{
  char data[0x22600];
  EntryBucketQueue queue;
};

template <class Traits>
struct EntryDB  // src: PDB 1.10.155
{
  char pad00[0x100];
  EntryDBBase base;

  void FlushReleases(bool abFullQueue);
};

void BSResource_EntryBucketQueue_Process_lambda_356f3084(EntryBucketQueue* queue, void* functor);

// Drains the release queue, either all 32 of its buckets or a single entry.
template <class Traits>
void EntryDB<Traits>::FlushReleases(bool abFullQueue)
{
  if ( abFullQueue )
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    for ( __int64 i = 32; i != 0; --i )
      BSResource_EntryBucketQueue_Process_lambda_356f3084(&base->queue, &functor);
  }
  else
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    BSResource_EntryBucketQueue_Process_lambda_356f3084(&base->queue, &functor);
  }
}

template struct EntryDB<BShkbHkxDB::DBTraits>;
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases_bool

// @f4 0x140128890  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_3 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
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
                } while (entry && entry != end);
            }
        }
    }

    HashEntry* BSTScatterTableKernel_GetAt_TESDataHandler_2(HashEntry* buckets, uint32_t hash, const uint32_t& key) const;
};

HashEntry* HashTable::BSTScatterTableKernel_GetAt_TESDataHandler_2(HashEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const
{
    HashEntry* entry;
    Find(entry, apTable, aHashValue, aKey);
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_3

// @f4 0x140128940  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* FindEntry32(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry32(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_4

// @f4 0x1401289a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSResource_Stream_BSTSmartPointerIntrusiveRefCount {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* FindEntry(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSResource_Stream_BSTSmartPointerIntrusiveRefCount

// @f4 0x140128a40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_TESForm {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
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
                }
                while (entry && entry != chainEnd);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl_uint_TESForm(const uint32_t& key, void*& value) const;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

bool HashTable::BSTScatterTableBase_GetAtImpl_uint_TESForm(const uint32_t& aKey, void*& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    HashEntry* entry;
    Find(entry, entries, hash, aKey);
    bool found = entry != 0;
    if (found)
    {
        aValue = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_TESForm

// @f4 0x140128ad0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_char {
// Hash helper: writes the dword hash of key into *out.
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

struct LookupEntry {
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    LookupEntry* terminator;
    uint32_t unk18;
    uint32_t unk1c;
    LookupEntry* buckets;
};

struct LookupKey {
    uint32_t key;
};

bool BSTScatterTableBase_GetAtImpl_BSPointerHandle_char(LookupTable* tableObj, LookupKey* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->key, 0);

    LookupEntry* found = nullptr;
    LookupEntry* buckets = tableObj->buckets;
    if (buckets) {
        size_t index = (size_t)(tableObj->bucketCount - 1) & (size_t)hash;
        LookupEntry* entry = &buckets[index];
        if (entry) {
            if (entry->next) {
                uint32_t wanted = aKey->key;
                do {
                    if (entry->key == wanted) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != tableObj->terminator);
            }
        }
    }

    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_char

// @f4 0x140128b60  shared/radiant story/BGSStoryManagerBranchNode.h:32
namespace ns_BGSStoryManagerBranchNode_GetChild {
class BGSStoryManagerTreeForm;
// BGSStoryManagerBranchNode_GetChild: returns entry a_index of the pointer array whose data is at +0x48.
// src: reasoned (name unknown)
struct BGSStoryManagerBranchNode {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pParent;  // 28
    uint64_t pPrevSibling;  // 30
    uint64_t unk38;  // 38
    uint64_t Conditions;  // 40
    void**   Children_pBuffer;  // 48

    void* BGSStoryManagerBranchNode_GetChild(uint32_t a_index);
};

void* BGSStoryManagerBranchNode::BGSStoryManagerBranchNode_GetChild(uint32_t uiIndex)
{
    return Children_pBuffer[uiIndex];
}
}   // namespace ns_BGSStoryManagerBranchNode_GetChild

// @f4 0x140128b70  shared/radiant story/BGSStoryManagerTreeForm.h:36
namespace ns_BGSStoryManagerTreeForm_GetChild {
class BGSStoryManagerTreeForm;

// src: RTTI and CommonLibF4, BGSStoryManagerTreeForm::GetChild, slot 0x4B.
extern "C" BGSStoryManagerTreeForm* BGSStoryManagerTreeForm_GetChild(const BGSStoryManagerTreeForm*, unsigned int /* index */)
{
    return nullptr;
}
}   // namespace ns_BGSStoryManagerTreeForm_GetChild

// @f4 0x140128b80  shared/fileio/TESDataHandler.h:627
namespace ns_TESDataHandler_GetClearingData {
struct TESDataHandler
{
    uint8_t TESDataHandler_GetClearingData() const;

    uint8_t unk00[0x100D];
    uint8_t bClearingData; // 0x100D
};

// Returns the field at 0x100D.
uint8_t TESDataHandler::TESDataHandler_GetClearingData() const
{
    return bClearingData;
}
}   // namespace ns_TESDataHandler_GetClearingData

// @f4 0x140128b90  gamebryo/corelibs/nimain/NiTArray.inl:59
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_GetEffectiveSize {
struct HalfwordField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint32_t unk10;   // 0x10
    uint16_t word14;  // 0x14
};

uint16_t NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_GetEffectiveSize(HalfwordField* self)
{
    return self->word14;
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_GetEffectiveSize

// @f4 0x140128ba0  shared/fileio/TESFile.h:217
namespace ns_TESFile_GetFileData {
    struct TESFile { char m_pad[1];
    TESFile* GetFileData();
};
TESFile* TESFile::GetFileData() { return (TESFile*)(this + 0x308); }
}   // namespace ns_TESFile_GetFileData

// @f4 0x140128bb0  shared/fileio/TESFile.h:802
namespace ns_TESFileCollection_GetFileForID {
struct TESFileCollection {
    uint64_t* FileA_pBuffer;
    uint64_t unk08;
    uint32_t FileA_iSize;
    uint32_t unk14;
    uint64_t* SmallFileA_pBuffer;
    uint64_t unk20;
    uint32_t SmallFileA_iSize;
};

extern "C" void* TESFileCollection_GetFileForID(const TESFileCollection* self, uint32_t auiFormID)
{
    uint32_t high = auiFormID >> 0x18;
    if (high == 0xFE) {
        uint32_t idx = (auiFormID >> 0xC) & 0xFFF;
        if (idx < self->SmallFileA_iSize) {
            return reinterpret_cast<void*>(self->SmallFileA_pBuffer[idx]);
        }
    } else if (high < self->FileA_iSize) {
        return reinterpret_cast<void*>(self->FileA_pBuffer[high]);
    }
    return nullptr;
}
}   // namespace ns_TESFileCollection_GetFileForID

// @f4 0x140128bf0  shared/fileio/TESDataHandler.h:373
namespace ns_TESDataHandler_GetFileList {
    struct TESDataHandler { char m_pad[1];
    TESDataHandler* GetFileList();
};
TESDataHandler* TESDataHandler::GetFileList() { return (TESDataHandler*)(this + 0xfb0); }
}   // namespace ns_TESDataHandler_GetFileList

// @f4 0x140128c00  shared/fileio/TESFile.h:216
namespace ns_TESFile_GetFileSize {
struct TESFile {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    unsigned char pad2b8;
    unsigned char pad2b9;
    unsigned char pad2ba;
    unsigned char pad2bb;
    unsigned int m_filesize;
    unsigned int GetFileSize();
};

unsigned int TESFile::GetFileSize()
{
    return m_filesize;
}
}   // namespace ns_TESFile_GetFileSize

// @f4 0x140128c10  shared/formcomponents/TESActorBaseData.h:203
// Stand-in for the object whose flags word sits at offset 8.
struct LocalS {
    int unk00;
    int unk04;
    int flags;
};

// Returns true when any of the given mask bits is set in the flags word.
bool TESActorBaseData_GetFlagBit(LocalS* self, int mask) { return (self->flags & mask) != 0; }

// @f4 0x140128c20  shared/fileio/TESFile.h:198
namespace ns_TESFile_GetFormCount {
struct TESFile {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    unsigned char pad328;
    unsigned char pad329;
    unsigned char pad32a;
    unsigned char pad32b;
    unsigned int fileHeaderInfo_iFormCount;
    unsigned int GetFormCount();
};

unsigned int TESFile::GetFormCount()
{
    return fileHeaderInfo_iFormCount;
}
}   // namespace ns_TESFile_GetFormCount

// @f4 0x140128c30  shared/fileio/TESFile.h:392
namespace ns_TESFile_GetFormData {
    struct TESFile { char m_pad[1];
    TESFile* GetFormData();
};
TESFile* TESFile::GetFormData() { return (TESFile*)(this + 0x29c); }
}   // namespace ns_TESFile_GetFormData

// @f4 0x140128c40  gamebryo/corelibs/nimain/nitlistbase.inl:48
namespace ns_NiTListBase_DFALL_NiTListItem_TESForm_TESForm_GetHeadPos {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiTListBase_DFALL_NiTListItem_TESForm_TESForm_GetHeadPos(Owner* p) { return p->value; }
}   // namespace ns_NiTListBase_DFALL_NiTListItem_TESForm_TESForm_GetHeadPos

// @f4 0x140128c50  shared/fileio/TESFile.h:393
namespace ns_TESFile_GetID {
struct TESFile {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    unsigned int m_currentform_iFormID;
    unsigned int GetID();
};

unsigned int TESFile::GetID()
{
    return m_currentform_iFormID;
}
}   // namespace ns_TESFile_GetID

// @f4 0x140128c60  shared/tesforms/objects/BGSAddonNode.h:58
namespace ns_BGSAddonNode_GetIndex {
struct BGSAddonNode {
    char m_pad[0xa8];
    int iIndex;
    int GetIndex();
};

int BGSAddonNode::GetIndex() { return iIndex; }
}   // namespace ns_BGSAddonNode_GetIndex

// @f4 0x140128c70  bssystem/win32/BSSystemDir_Win32.inl:32
namespace ns_BSSystemDir_GetInfo {
uint8_t BSSystemDir_GetInfo(uint64_t self, uint64_t arInfo)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x114);
    *reinterpret_cast<uint64_t*>(arInfo + 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x11c);
    *reinterpret_cast<uint64_t*>(arInfo) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x124);
    *reinterpret_cast<uint64_t*>(arInfo + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(self + 0x130);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(self + 0x12c);
    *reinterpret_cast<uint64_t*>(arInfo + 0x18) = ((static_cast<uint64_t>(value8) << 0x20) | static_cast<uint64_t>(value7));
    return 1;
}
}   // namespace ns_BSSystemDir_GetInfo

// @f4 0x140128cb0  shared/sky/Sky.h:438
namespace ns_Sky_GetInstance {
class Sky;
struct MemoryManager;

extern Sky* Sky_pInstance;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

Sky* Sky_ctor(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSky()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x480, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

Sky* Sky_GetInstance()
{
    Sky* sky = Sky_pInstance;
    if (!sky)
    {
        AllocationContextScope scope;
        scope.Enter(0x5a);
        void* memory = AllocateSky();
        sky = memory ? Sky_ctor(memory) : 0;
        scope.Leave();
        Sky_pInstance = sky;
    }
    return sky;
}
}   // namespace ns_Sky_GetInstance

// @f4 0x140128dd0  shared/fileio/TESDataHandler.cpp:487
namespace ns_InitJL_GetNVInfoMap {
extern void* InitJL_spInitJL;
extern void* tes_2;

void* TES_GetNavMeshInfoMap(void*);
void InitJL_DoGetNVInfoMap();
void BSJobs_JobList_AddJob(void*, void (*)(), int, const char*);

void InitJL_GetNVInfoMap()
{
    if (TES_GetNavMeshInfoMap(tes_2) != 0) {
        BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoGetNVInfoMap, 0, "GetNVInfoMap");
    }
}
}   // namespace ns_InitJL_GetNVInfoMap

// @f4 0x140128e10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_bool {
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
HashEntry* BSTScatterTableKernel_GetNewEntry_uint_bool(HashTable* table, HashEntry* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_bool

// @f4 0x140128e60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values char*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel::BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char

// @f4 0x140128ec0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm {
// BSTScatterTableEntry<BSFixedString, TESForm*>: one slot of the hash table.
struct BSFixedStringTESFormEntry {
    void* key;
    void* value;
    BSFixedStringTESFormEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values TESForm*: the counts of a hash table.
struct BSFixedStringTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringTESFormEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(BSFixedStringTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringTESFormEntry* BSFixedStringTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(BSFixedStringTESFormEntry* apTable)
{
    BSFixedStringTESFormEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm

// @f4 0x140128f20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Stream {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_Stream(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_Stream(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Stream

// @f4 0x140129050  shared/fileio/TESDataHandler.cpp:11269
extern int BSUntypedPointerHandle_21_5_hNull;
uint8_t * ExtraDataList_GetOriginalReference(uint8_t *, uint8_t *);

inline uint8_t * acc_0x18_0(uint8_t *r) { return *(uint8_t * *)(r + 0x18); }

uint8_t * BarterFindFunctor_GetOriginalReference(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    int v1;
    uint8_t *originalReference;
    int64_t v3;
    uint64_t home_8;

    v3 = *(int64_t *)(a2 + 8);
    do {
        if (v3 == 0) break;
        originalReference = ExtraDataList_GetOriginalReference(acc_0x18_0((uint8_t *)(v3)),(uint8_t *)(&home_8));
        v1 = *(int *)originalReference;
        *(int *)(self + 0xc) = v1;
        v3 = *(int64_t *)(v3 + 0x10);
    } while (v1 == BSUntypedPointerHandle_21_5_hNull);
    *(uint32_t *)a1 = *(uint32_t *)(self + 0xc);
    return a1;
}

// @f4 0x140129120  bssystem/BSSystemFile.h:137
extern "C" {

    int32_t BSSystemFile_DoGetSize();
}

void BSSystemFile_GetSize(int32_t* out_val) {
    int32_t result = BSSystemFile_DoGetSize();


    out_val[0] &= 0x80000000;


    out_val[0] |= result;
}

// @f4 0x140129140  bssystem/BSSystemFile.h:233
namespace ns_BSSystemFile_GetSizeOfFile {
struct Localm18;
struct Arg1;

struct Localm18
{
	unsigned int u0;
	char pad04[0xc];
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSSystemFile_ctor_char(void*, unsigned __int64, unsigned int, unsigned int, unsigned char, unsigned __int64, unsigned char);
unsigned int BSSystemFile_DoGetSize(void*, Arg1*);
void BSSystemFile_dtor(void*);

unsigned int BSSystemFile_GetSizeOfFile(unsigned __int64 apcPath, Arg1* auiSize)
{
	Localm18 File;
	BSSystemFile_ctor_char(&File, apcPath, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, 0, 0, 0);
	unsigned int v3;
	if (!(File.u0 & 0x3fffffff))
	{
	unsigned int doGetSize = BSSystemFile_DoGetSize(&File, auiSize);
	unsigned int v0 = (unsigned int)doGetSize;
	unsigned int v1 = (File.u0 & 0x80000000) | v0;
	File.u0 = v1;
	v3 = v0;
	}
	else
	{
	unsigned int v2 = File.u0 & 0x3fffffff;
	auiSize->u0 = 0;
	v3 = v2;
	}
	BSSystemFile_dtor(&File);
	return v3;
}
}   // namespace ns_BSSystemFile_GetSizeOfFile

// @f4 0x140129210  shared/fileio/TESDataHandler.h:295
namespace ns_NEW_REFR_DATA_HandlePre3D {
struct NEW_REFR_DATA;
class TESObjectREFR;

// src: RTTI and CommonLibF4, NEW_REFR_DATA::HandlePre3D, slot 0.
extern "C" void NEW_REFR_DATA_HandlePre3D(NEW_REFR_DATA*, TESObjectREFR*)
{
}
}   // namespace ns_NEW_REFR_DATA_HandlePre3D

// @f4 0x140129220  shared/tesforms/world/TESObjectREFR.h:1091
namespace ns_TESObjectREFR_HasInventoryChanges {
class BGSInventoryList;
struct TESObjectREFR {
    char m_pad_0x0[0xf8];
    BGSInventoryList* pInventoryList;
    bool HasInventoryChanges();
};

bool TESObjectREFR::HasInventoryChanges() { return pInventoryList != 0; }
}   // namespace ns_TESObjectREFR_HasInventoryChanges

// @f4 0x140129230  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_TESDataHandler(HashTableHeader* table, HashBucket* apTable, uint32_t auiHashValue)
{
    return &apTable[auiHashValue & (table->capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler

// @f4 0x140129250  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESDataHandler_2(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_2

// @f4 0x140129270  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESDataHandler_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x140129290  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESDataHandler_4(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x1401292b0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_5 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_TESDataHandler_5(HashTableHeader* table, HashBucket* apTable, uint32_t auiHashValue)
{
    return &apTable[auiHashValue & (table->capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_5

// @f4 0x1401292d0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_6 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESDataHandler_6(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_6

// @f4 0x1401292f0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSFixedString_TESForm {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_BSFixedString_TESForm(HashTableHeader* table, HashBucket* apTable, uint32_t auiHashValue)
{
    return &apTable[auiHashValue & (table->capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSFixedString_TESForm

// @f4 0x140129310  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_7 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TESDataHandler_7(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_7

// @f4 0x140129330  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_8 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_TESDataHandler_8(HashTableHeader* table, HashBucket* apTable, uint32_t auiHashValue)
{
    return &apTable[auiHashValue & (table->capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESDataHandler_8

// @f4 0x140129350  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_TESForm_BSTScatterTableHeapAllocator(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140129360  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_bool_BSTScatterTableHeapAllocator(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140129370  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectREFR_char {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_TESObjectREFR_char(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectREFR_char

// @f4 0x140129380  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BSFixedString_TESForm {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_TESForm(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSFixedString_TESForm

// @f4 0x140129390  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_Stream {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_Stream(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_Stream

// @f4 0x1401293a0  bsresource/bsresourcestreambase.h:54
namespace ns_BSResource_StreamBase_IncRef {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct StreamBase
{
    uint8_t unknown000[0xc];
    long uiFlags;
    long IncRef();
};

long StreamBase::IncRef()
{
    long value = uiFlags;
    long comparand;
    long newRef;
    long result;
    do
    {
        comparand = value;
        newRef = comparand + 0x1000;
        result = _InterlockedCompareExchange(&uiFlags, newRef, comparand);
        value = result;
    } while (result != comparand);
    return newRef & 0xfffff000;
}
}   // namespace ns_BSResource_StreamBase_IncRef

// @f4 0x140129510  shared/formcomponents/TESForm.h:375
// Does nothing (an empty override or callback).
void TESForm_InitItemImpl()
{
}

// @f4 0x140129520  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Calendar;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer;
Singleton* Calendar_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_Calendar)
        BSTSingletonSDMBase_pinstanceS_Calendar = Calendar_ctor(&BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer);
}

// @f4 0x140129550  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Calendar {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Calendar;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer;
Singleton* Calendar_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Calendar()
{
    if (!BSTSingletonSDMBase_pinstanceS_Calendar)
        BSTSingletonSDMBase_pinstanceS_Calendar = Calendar_ctor(&BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Calendar

// @f4 0x1401295a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESFile_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_InitialReserve

// @f4 0x1401295e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1401296a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_TESForm_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert

// @f4 0x140129710  bscore/BSTArray.inl:1024
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESForm_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_TESForm_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1401297b0  bscore/BSSimpleList.inl:46
struct Pair {
    void* first;
    void* second;
};

// True when both pointers are empty.
bool BSSimpleList_TESFile_IsEmpty(Pair* pair)
{
    return pair->second == nullptr && pair->first == nullptr;
}

// @f4 0x1401297d0  gamebryo/corelibs/nimain/nitlistbase.inl:42
namespace ns_NiTListBase_DFALL_NiTListItem_TESForm_TESForm_IsEmpty {
struct Self {
    int unk00, unk04, unk08, unk0C;
    int value;
};

// src: reasoned — bool test of an int field at offset 0x10
bool NiTListBase_DFALL_NiTListItem_TESForm_TESForm_IsEmpty(Self* self)
{
    return self->value == 0;
}
}   // namespace ns_NiTListBase_DFALL_NiTListItem_TESForm_TESForm_IsEmpty

// @f4 0x1401297e0  shared/extradata/ExtraDataList.h:808
namespace ns_BaseExtraList_IsExtraListEmpty {
struct BaseExtraList {
    long long value;
    bool IsExtraListEmpty();
};

// src: reasoned — bool test of a qword field at offset 0
bool BaseExtraList::IsExtraListEmpty()
{
    return value == 0;
}
}   // namespace ns_BaseExtraList_IsExtraListEmpty

// @f4 0x1401297f0  shared/extradata/ExtraDataList.h:853
namespace ns_ExtraDataList_IsExtraListEmpty {
class BSExtraData;
struct ExtraDataList
{
    bool ExtraDataList_IsExtraListEmpty() const;

    uint8_t unk00[0x8];
    BSExtraData* ExtraData_pHead; // 0x08
};

// Compares the field with zero.
bool ExtraDataList::ExtraDataList_IsExtraListEmpty() const
{
    return ExtraData_pHead == NULL;
}
}   // namespace ns_ExtraDataList_IsExtraListEmpty

// @f4 0x140129800  shared/formcomponents/TESFileContainer.h:51
extern "C" {
    int32_t TESFileArray_IndexInArray(void* param);
}

struct TESFileArray {
    uint8_t unk00[8];
    int32_t uiNumElements;
    uint8_t unk1c[3];
    bool IsInArray();
};

bool TESFileArray::IsInArray() {
    int32_t target = uiNumElements;
    int32_t result = TESFileArray_IndexInArray(this);
    return (result != target);
}

// @f4 0x140129820  shared/formcomponents/TESFileContainer.h:111
namespace ns_TESFileContainer_IsInArray {
extern uint32_t TESFileArray_IndexInArray(void *object);

// src: reasoned test for a changed cached identifier on an optional object.
bool HasChangedObjectIdentifier(void *const *capture) {
  void *object = *capture;
  if (object) {
    uint32_t previous = *reinterpret_cast<const uint32_t *>(
        static_cast<const uint8_t *>(object) + 8);
    return TESFileArray_IndexInArray(object) != previous;
  }
  return false;
}
}   // namespace ns_TESFileContainer_IsInArray

// @f4 0x140129850  shared/fileio/TESFile.h:740
namespace ns_TESFileCollection_IsInCollection {
// src: PC_PDB_2019 0x140129850 (Shared/FileIO/TESDataHandler.cpp)

class TESFile;

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>: the heap block, then the count)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return ((T*)data)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
};

class TESFileCollection
{
public:
    bool IsInCollection(TESFile* apFile) const;

    BSTArray<TESFile*> FileA;        // 00
    BSTArray<TESFile*> SmallFileA;   // 18
};

bool TESFileCollection::IsInCollection(TESFile* apFile) const
{
    return FileA.GetItemIndex(apFile) != 0xFFFFFFFF || SmallFileA.GetItemIndex(apFile) != 0xFFFFFFFF;
}
}   // namespace ns_TESFileCollection_IsInCollection

// @f4 0x1401298e0  shared/formcomponents/TESForm.h:459
namespace ns_TESForm_IsInFile {
struct VersionedEntry;
struct VersionedOwner;
extern uint32_t TESFileArray_IndexInArray(VersionedEntry* entry);

bool TESForm_IsInFile(const VersionedOwner* owner)
{
    VersionedEntry* entry = *reinterpret_cast<VersionedEntry* const*>(reinterpret_cast<const uint8_t*>(owner) + 8);
    if (entry) {
        uint32_t stored = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(entry) + 8);
        return TESFileArray_IndexInArray(entry) != stored;
    }
    return false;
}
}   // namespace ns_TESForm_IsInFile

// @f4 0x140129950  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSCreatedObjectManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
void BGSCreatedObjectManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BGSCreatedObjectManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager != 0)
    {
        BGSCreatedObjectManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSCreatedObjectManager

// @f4 0x140129980  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PlayerRegionState_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>
struct PlayerRegionStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState->~PlayerRegionState();
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_PlayerRegionState_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x1401299b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSCreatedObjectManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
void BGSCreatedObjectManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSCreatedObjectManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager != 0)
    {
        BGSCreatedObjectManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSCreatedObjectManager

// @f4 0x1401299e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PlayerRegionState {

extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>
struct PlayerRegionStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState->~PlayerRegionState();
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PlayerRegionState

// @f4 0x140129a10  shared/formcomponents/TESForm.h:289
class BGSStoryManagerTreeForm;

bool TESForm_Load(const BGSStoryManagerTreeForm*)
{
    return true;
}

// @f4 0x140129ae0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BGSHotloadCompletedEvent

// @f4 0x140129b10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESDataHandlerPostBuildFileListEvent

// @f4 0x140129b40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_NavMesh_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_MoveItems

// @f4 0x140129b70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_MoveItems {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFilePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESFile*));
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_MoveItems

// @f4 0x140129ba0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_NewItem

// @f4 0x140129be0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_TESForm()
{
}

// @f4 0x140129bf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_bool

// @f4 0x140129c00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_char {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_char()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_char

// @f4 0x140129c10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Stream {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Stream()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Stream

// @f4 0x140129c20  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRelationship()
{
}

// @f4 0x140129c30  bscore/bstevent.h:207
namespace ns_BSTEventSource_AnimationDataCleanupEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AnimationDataCleanupEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AnimationDataCleanupEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AnimationDataCleanupEvent_Notify

// @f4 0x140129f30  bscore/bstevent.h:207
namespace ns_BSTEventSource_AnimationDataSetupEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AnimationDataSetupEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AnimationDataSetupEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AnimationDataSetupEvent_Notify

// @f4 0x14012a230  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSHotloadCompletedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BGSHotloadCompletedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_Notify

// @f4 0x14012a530  bscore/bstevent.h:207
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_TESDataHandlerPostBuildFileListEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_TESDataHandlerPostBuildFileListEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_Notify

// @f4 0x14012a8b0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BSAnimationDBData(LockedQueue* queue, QueueNode** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *arpEntry = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BSAnimationDBData

// @f4 0x14012a950  shared/fileio/TESDataHandler.cpp:682
namespace ns_ArchiveClearRegistrationListener_ProcessEvent {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};


namespace BSResource
{
class Stream;

namespace Archive2
{
struct ClearRegistryEvent
{
};
}
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy;



template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    static void NoOpFunctor(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue);

    void clear() { this->KillTable(NoOpFunctor, false); }
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> >,
    8> > RegisteredPluginArchiveMap;

extern RegisteredPluginArchiveMap RegisteredPluginArchiveStreams_at_8;              // the registered plugin archives
extern BSNonReentrantSpinLock RegisteredPluginArchiveLock;   // RegisteredPluginArchiveLock

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



namespace
{
class ArchiveClearRegistrationListener : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
        BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*);
};

// src: PC_PDB_2019 0x14012a950
BSEventNotifyControl ArchiveClearRegistrationListener::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
    BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    RegisteredPluginArchiveLock.Lock();
    RegisteredPluginArchiveStreams_at_8.clear();
    RegisteredPluginArchiveLock.Unlock();
    return BSEventNotifyControl_Continue;
}
}
}   // namespace ns_ArchiveClearRegistrationListener_ProcessEvent

// @f4 0x14012aa10  shared/radiant story/BGSStoryManagerBranchNode.h:31
namespace ns_BGSStoryManagerBranchNode_QChildCount {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSStoryManagerBranchNode {
    uint8_t unknown0[88];
    int Children_iSize;
};

// Reads the value through argument 1.
int BGSStoryManagerBranchNode_QChildCount(const BGSStoryManagerBranchNode* p) { return p->Children_iSize; }
}   // namespace ns_BGSStoryManagerBranchNode_QChildCount

// @f4 0x14012aa20  shared/radiant story/BGSStoryManagerTreeForm.h:35
namespace ns_BGSStoryManagerTreeForm_QChildCount {
// src: RTTI
class BGSStoryManagerTreeForm {
public:
    virtual int QChildCount();
};

// Base implementation of the tree-form query: reports zero.
int BGSStoryManagerTreeForm::QChildCount() { return 0; }
}   // namespace ns_BGSStoryManagerTreeForm_QChildCount

// @f4 0x14012aa30  shared/radiant story/BGSStoryManagerNodeBase.h:67
class BGSStoryManagerNodeBase {
public:
    const void* QConditions() const;
};

const void* BGSStoryManagerNodeBase::QConditions() const
{
    return this + 0x40;
}

// @f4 0x14012aa40  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_uint_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_uint_bool(void*);

void BSTHashMapBase_QContainsKey_uint_bool(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_uint_bool(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_uint_bool

// @f4 0x14012aa50  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSResource {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSResource(void*);

void BSTHashMapBase_QContainsKey_BSResource(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSResource(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSResource

// @f4 0x14012aa60  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_bool_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry12aa60 {
    unsigned int key;
    bool value;
    BSTScatterTableEntry12aa60* next;
};

struct BSTScatterTableKernel12aa60 {
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry12aa60* pTerminator;

    bool QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x14012aa60
bool BSTScatterTableKernel12aa60::QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry12aa60 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry12aa60 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_bool_BSTScatterTableHeapAllocator

// @f4 0x14012aab0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSResource {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSResource(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSResource

// @f4 0x14012ab20  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint_bool {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Table* table, const uint32_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint_bool

// @f4 0x14012aba0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSResource {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_BSResource(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_BSResource(const unsigned __int64& aKey) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == aKey)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSResource

// @f4 0x14012ad40  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_local_static_guard_BGSObjectVisibilityManager;
    extern char BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_BGSObjectVisibilityManager;
    void BGSObjectVisibilityManager_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
};

void* Factory::BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance()
{
    long state = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_local_static_guard_BGSObjectVisibilityManager;
    void* obj = &BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_local_static_guard_BGSObjectVisibilityManager = flags;
        BGSObjectVisibilityManager_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BGSObjectVisibilityManager);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance

// @f4 0x14012adf0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance {
// The navmesh obstacle cover manager singleton; only its address and constructor matter here.
// src: PDB 1.10.155 NavMeshObstacleCoverManager
struct NavMeshObstacleCoverManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 NavMeshObstacleCoverManager::NavMeshObstacleCoverManager
    void __fastcall NavMeshObstacleCoverManager_ctor(NavMeshObstacleCoverManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_atonexit(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl atexit_BSTSingletonImplicit_instance_NavMeshObstacleCoverManager();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_initBarrier;                 // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int BSTSingletonImplicit_local_static_guard_NavMeshObstacleCoverManager;                           // local static guard
extern "C" NavMeshObstacleCoverManager BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_instance;    // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<NavMeshObstacleCoverManager>::QInstance
extern "C" NavMeshObstacleCoverManager* BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance()
{
    long state = BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_initBarrier;
            } while (state == 1);
        }
    }

    int guard = BSTSingletonImplicit_local_static_guard_NavMeshObstacleCoverManager;
    if ((guard & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_NavMeshObstacleCoverManager = guard | 1;
        NavMeshObstacleCoverManager_ctor(&BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_instance);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_NavMeshObstacleCoverManager);
    }

    NavMeshObstacleCoverManager* instance = &BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_instance;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_initBarrier = 2;
    }
    return instance;
}
}   // namespace ns_BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance

// @f4 0x14012b0f0  shared/tesforms/character/TESQuest.h:323
namespace ns_TESQuest_QRunning {
// src: PC_PDB_2019 0x14012b0f0

class QueuedPromoteQuestTask;
class TESQuest
{
public:
    bool QRunning() const;

private:
    char m_kUnused00[0xf4];  // +0x00

    union
    {
        unsigned char ucFlags;           // +0xf4
        volatile unsigned char vcFlags;  // +0xf4
    };

    char m_kUnusedF5[0x2d0 - 0xf5];  // +0xf5
    QueuedPromoteQuestTask* spPromoteTask;             // +0x2d0
};

bool TESQuest::QRunning() const
{
    unsigned char ucStopped;

    return (ucFlags & 1) != 0 && ((ucStopped = vcFlags >> 7) & 1) == 0 && spPromoteTask == 0;
}
}   // namespace ns_TESQuest_QRunning

// @f4 0x14012b120  bssystem/BSSystemDir.h:51
extern uint8_t BSSystemDir_cSep;

uint32_t BSSystemDir_QSeparator()
{
    return BSSystemDir_cSep;
}

// @f4 0x14012b130  shared/fileio/TESFile.h:798
namespace ns_TESFileCollection_QSmallFileCount {
// Stand-in for the pointed-to type until include/ defines it.
struct TESFileCollection {
    uint8_t unknown0[40];
    int SmallFileA_iSize;
    int QSmallFileCount();
};

// Reads the value through argument 1.
int TESFileCollection::QSmallFileCount() { return SmallFileA_iSize; }
}   // namespace ns_TESFileCollection_QSmallFileCount

// @f4 0x14012b140  bsresource/BSResourceArchive2.h:129
// Returns the object itself.
void* BSResource_Archive2_DataReader_QStream(void* self) { return self; }

// @f4 0x14012b150  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_bool {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_bool[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_bool()
{
    return BSTScatterTableKernel_deadbeef_uint_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_bool

// @f4 0x14012b160  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSPointerHandle_char[];

void* BSTScatterTableKernel_QTerminatorAddr_BSPointerHandle_char()
{
    return BSTScatterTableKernel_deadbeef_BSPointerHandle_char;
}

// @f4 0x14012b170  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Stream {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_Stream[];

void* BSTScatterTableKernel_QTerminatorAddr_Stream()
{
    return BSTScatterTableKernel_deadbeef_Stream;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Stream

// @f4 0x14012b180  bsresource/bsresourcestreambase.h:50
namespace ns_BSResource_StreamBase_QTotalSize {
// Stand-in for the pointed-to type until include/ defines it.
struct StreamBase {
    uint8_t unknown0[8];
    int uiTotalSize;
    int QTotalSize();
};

// Reads the value through argument 1.
int StreamBase::QTotalSize() { return uiTotalSize; }
}   // namespace ns_BSResource_StreamBase_QTotalSize

// @f4 0x14012b190  game/script/BGSGameVM.h:178
struct RefObject
{
    virtual void Release(int flags) = 0;

    long refCount;
};

struct SourceObject
{
    uint8_t unk00[0xB0];
    RefObject* ref;
};

void GameVM_QVM(SourceObject* source, RefObject** slot)
{
    RefObject* incoming = source->ref;
    RefObject* previous = *slot;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

// @f4 0x14012b1d0  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_char {
// Returns the address of the second pointer-sized field of the object.
void** HandleDetail_AsKeyStorage_QValue_char(void** self)
{
    return &self[1];
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_char

// @f4 0x14012b1e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESForm_QValue {
// Returns the address of the second pointer-sized field of the object.
void** BSTScatterTableDefaultKVStorage_unsigned_int_TESForm_QValue(void** self)
{
    return &self[1];
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESForm_QValue

// @f4 0x14012b1f0  bscore/BSTScatterTable.h:1616
int32_t* BSTScatterTableDefaultKVStorage_unsigned_int_bool_QValue(int32_t* value)
{
    return value + 1;
}

// @f4 0x14012b200  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_QValue

// @f4 0x14012b210  bscore/BSTScatterTable.h:1616
char* BSTScatterTableDefaultKVStorage_QValue_Stream(char* block)
{
    return block + 8;
}

// @f4 0x14012b220  bscore/BSTScatterTable.h:1616
struct Holder
{
    void* unk00;
    void* unk08;
};

void** BSTScatterTableDefaultKVStorage_unsigned_int64_BGSRelationship_QValue(Holder* self)
{
    return &self->unk08;
}

// @f4 0x14012b230  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_TESForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_TESForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_TESForm

// @f4 0x14012b240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_bool {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_uint_bool(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_bool

// @f4 0x14012b250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSPointerHandle_char {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSPointerHandle_char(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSPointerHandle_char

// @f4 0x14012b260  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_TESForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedString_TESForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_TESForm

// @f4 0x14012b270  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Stream {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Stream(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Stream

// @f4 0x14012b280  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSRelationship {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSRelationship(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSRelationship

// @f4 0x14012b290  game/ai/Actor.h:2474
namespace ns_Actor_QVendorFaction {
class TESFaction;
struct Actor {
    char m_pad_0x0[0x330];
    TESFaction* pVendorFaction;
    TESFaction* QVendorFaction();
};

TESFaction* Actor::QVendorFaction() { return pVendorFaction; }
}   // namespace ns_Actor_QVendorFaction

// @f4 0x14012b2a0  shared/tesforms/character/TESQuest.h:319
namespace ns_TESQuest_QWaitingOnPromote {
class QueuedPromoteQuestTask;
struct TESQuest {
    char m_pad_0x0[0x2d0];
    QueuedPromoteQuestTask* spPromoteTask;
    bool QWaitingOnPromote();
};

bool TESQuest::QWaitingOnPromote() { return spPromoteTask != 0; }
}   // namespace ns_TESQuest_QWaitingOnPromote

// @f4 0x14012b2b0  shared/tesforms/character/TESQuest.h:317
namespace ns_TESQuest_QWaitingOnStage {
// An object with packed flags at +0xf4.  src: reasoned name
struct TESQuest {
    char unknown000[0xf4];
    uint16_t data_usFlags;

    uint32_t TESQuest_QWaitingOnStage() const;
};

// The 1-bit field at bit 7.
uint32_t TESQuest::TESQuest_QWaitingOnStage() const
{
    return (data_usFlags >> 7) & 1;
}
}   // namespace ns_TESQuest_QWaitingOnStage

// @f4 0x14012b2c0  bsresource/bsresourcestreambase.h:87
namespace ns_BSResource_StreamBase_QWritable {
struct StreamBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int uiTotalSize;
    unsigned int uiFlags;
    unsigned int QWritable() const;
};
unsigned int StreamBase::QWritable() const
{
    return uiFlags & 0x1u;
}
}   // namespace ns_BSResource_StreamBase_QWritable

// @f4 0x14012b2d0  bscore/bstsingleton.h:306
namespace ns_BSTSingletonExplicit_TESDataHandlerPostBuildFileListSource_QinstancePtr {
// src: reasoned name

extern unsigned char BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource[];

void* BSTSingletonExplicit_TESDataHandlerPostBuildFileListSource_QinstancePtr()
{
    return BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
}
}   // namespace ns_BSTSingletonExplicit_TESDataHandlerPostBuildFileListSource_QinstancePtr

// @f4 0x14012b2e0  bsresource/bsresourcestream.h:88
// Reasoned: the size: 8 while flag 1 (at 0x0c) is set, else virtual 0x30.
class BSResource_Stream_Read_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual uint64_t GetSize(); // 0x30

    uint64_t BSResource_Stream_Read();

    uint32_t unk08;
    uint8_t  flags; // 0x0c
};

uint64_t BSResource_Stream_Read_Object::BSResource_Stream_Read()
{
    if (flags & 1)
        return 8;
    return GetSize();
}

// @f4 0x14012b300  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_bool_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_bool(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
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
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_bool_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_bool
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b410  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_char {
struct Entry {
    uint32_t key;
    uint8_t pad_key[12];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_TESDataHandler_3(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_TESDataHandler_3(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_char

// @f4 0x14012b4e0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_TESForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSFixedString_TESForm(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_BSFixedString_TESForm_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_TESForm
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b5f0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_Stream {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESDataHandler_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_Stream(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_TESDataHandler_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Stream
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b770  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESFile_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESFile_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESFile_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESFile_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_TESFile_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESFile_Remove

// @f4 0x14012b8a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Remove {
void BSTArray_TESFile_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Remove

// @f4 0x14012b900  bscore/BSTArray.inl:1040
void BSTArray_TESForm_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14012b960  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESFile_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_TESFile_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_TESFile_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_TESFile_RemoveAll

// @f4 0x14012ba60  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct List {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node {
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(List* self)
{
    Node* node = static_cast<Node*>(self->head);
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll

// @f4 0x14012baf0  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_TESForm_BSTScatterTableBase {
void BSTScatterTableBase_RemoveAtImpl_TESForm_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_TESForm_BSTScatterTableBase(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_TESForm_Iterator(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESForm_BSTScatterTableBase

// @f4 0x14012bb10  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler {
void BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler(void*, void*);

void* BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler

// @f4 0x14012bb30  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2 {
// BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_Stream(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_Stream(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2

// @f4 0x14012bb90  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_Stream {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_Stream(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_Stream(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_Stream(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_Stream

// @f4 0x14012bc10  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_TESForm_Iterator {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

struct Node {
    int key;
    void* payload;
    Node* next;
};

struct NodeRange {
    Node* first;
    Node* last;
};

struct Table {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t size;
    uint32_t unk0C;
    Node* sentinel;
    Node* unk18;
    Node* buckets;
};

NodeRange* BSTScatterTableBase_RemoveAtImpl_TESForm_Iterator(Table* self, NodeRange* out, NodeRange* aWhere) {
    Node* node = aWhere->first;
    Node* owner;
    if (!node)
        goto finish;

    owner = node->next;
    if (!owner)
        goto scan;

    if (owner == self->sentinel) {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, (uint32_t)node->key, 0);
        size_t index = (size_t)hash & (size_t)(self->bucketCount - 1);
        Node* bucket = self->buckets + index;
        if (bucket != node) {
            Node* prev = bucket;
            while (prev->next != node)
                prev = prev->next;
            prev->next = self->sentinel;
        }
        owner = node;
        ++node;
        goto common;
    } else {
        node->key = owner->key;
        node->payload = owner->payload;
        node->next = owner->next;
        if (owner < node)
            ++node;
    }

common:
    owner->next = nullptr;
    ++self->size;

scan:
    if (node >= aWhere->last)
        goto finish;
    if (node->next != nullptr)
        goto finish;
    ++node;
    if (node == node) goto scan;

finish:
    Node* last = aWhere->last;
    out->first = node;
    out->last = last;
    return out;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_TESForm_Iterator

// @f4 0x14012bd10  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler {
struct Key { uint64_t bits; };
struct Val { uint64_t bits; };

struct Entry
{
    Key key;
    Val val;
    Entry* next;
};

struct Iter
{
    Entry* cur;
    Entry* end;
};

extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t& out, uint64_t data, uint32_t len);
    void BSFixedString_operator_assign(Key* dst, const Key* src);
    void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(Val* dst, const Val* src);
    void BSTScatterTableKernel_DestructEntry_BSResource(Entry* entry);
}

struct Table
{
    uint8_t pad0[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t padC;
    Entry* sentinel;
    uint8_t pad18[8];
    Entry* table;
};

// src: PC_PDB_2019 0x14012bd10
Iter* BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler(Table* self, Iter* result, const Iter* aWhere)
{
    Entry* entry = aWhere->cur;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* destruct;
            if (next == self->sentinel)
            {
                uint32_t crc;
                BSCRC32_GenerateCRC_uint64(crc, entry->key.bits, 0);
                uint64_t idx = (uint64_t)(self->capacity - 1) & (uint64_t)crc;
                Entry* head = &self->table[idx];
                if (head != entry)
                {
                    Entry* prev = head;
                    if (prev->next != entry)
                    {
                        do
                        {
                            prev = prev->next;
                        } while (prev->next != entry);
                    }
                    prev->next = self->sentinel;
                }
                destruct = entry;
                ++entry;
            }
            else
            {
                BSFixedString_operator_assign(&entry->key, &next->key);
                BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&entry->val, &next->val);
                entry->next = next->next;
                destruct = next;
                if (next < entry)
                    ++entry;
            }
            BSTScatterTableKernel_DestructEntry_BSResource(destruct);
            ++self->freeCount;
        }
        Entry* end = aWhere->end;
        while (entry < end ? !entry->next : false)
            ++entry;
    }
    result->end = aWhere->end;
    result->cur = entry;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler

// @f4 0x14012be10  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2 {
// Owner record; the member read by the helper sits at +0x20.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, void* value, uint32_t mode);
int BSTScatterTableKernel_ConditionalRemoveAt_Stream(Owner* owner, void* member, uint32_t index, void** source, uint64_t* holder);

// Looks up an index from the value behind the source pointer and forwards it with a copy of the value.
int BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2(Owner* owner, void** aKey, uint64_t value) {
    uint32_t index;
    BSCRC32_GenerateCRC_uint64(&index, *aKey, 0);
    uint64_t holder = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_Stream(owner, owner->field_20, index, aKey, &holder);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2

// @f4 0x14012be70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSHotloadCompletedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::BSTArray_RemoveFast_BGSHotloadCompletedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSHotloadCompletedEvent

// @f4 0x14012bed0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESDataHandlerPostBuildFileListEvent

// @f4 0x14012bf30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_RemoveFast {
struct ScrapHeap;
struct ArrayEntry;

struct ScrapPointerArray
{
    ScrapHeap* heap;
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_NavMesh_BSScrapArrayAllocator_RemoveFast(uint32_t first, uint32_t removed);
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ScrapPointerArray::BSTArray_NavMesh_BSScrapArrayAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t trailingCount = count - aiIndex - aiHowMany;
    const uint32_t moveCount = trailingCount < aiHowMany ? trailingCount : aiHowMany;
    BSTArrayBase_MoveItems(&count, entries, aiIndex, count - moveCount, moveCount, sizeof(ArrayEntry*));
    count -= aiHowMany;
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_RemoveFast

// @f4 0x14012bf90  shared/fileio/TESFile.h:746
namespace ns_TESFileCollection_RemoveFile {
extern bool RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(void *collection, void **value);

// src: reasoned attempt to process a value in either of two collections.
bool TryProcessInEitherCollection(void *owner, void *apFile) {
  bool processed = RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(owner, &apFile);
  if (!processed)
    processed = RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(static_cast<uint8_t *>(owner) + 0x18, &apFile);
  return processed;
}
}   // namespace ns_TESFileCollection_RemoveFile

// @f4 0x14012bfc0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESFile_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_TESFile_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESFile_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_TESFile_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESFile_RemoveHead

// @f4 0x14012c0b0  bscore/BSTScatterTable.h:1621
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler(void* param, void* aRhs) {
    BSFixedString_operator_assign(param);
    BSTSmartPointer_operator_assign_BSResource_TESDataHandler((uint8_t*)param + 8, (uint8_t*)aRhs + 8);
}

// @f4 0x14012c0e0  bscore/BSTScatterTable.h:1619
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_BSResource_TESDataHandler_2(void* self, void* aKey, void* aValue) {
    void* rbx = self;
    void* rdi = aValue;

    BSFixedString_operator_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(arg_rcx, arg_rdx);
}

// @f4 0x14012c160  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_bool_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bool_BSTScatterTableHeapAllocator

// @f4 0x14012c2f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_3 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESDataHandler_3(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_3

// @f4 0x14012c440  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_TESForm_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_TESForm_BSTScatterTableHeapAllocator

// @f4 0x14012c590  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_4 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_Stream(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESDataHandler_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Stream(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_4

// @f4 0x14012c6e0  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAt {
struct SlotTable
{
    uint8_t unknown000[8];
    void** slots;
    uint8_t unknown010[2];
    uint16_t usedCount;
    uint16_t occupied;
};

void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAt(SlotTable* table, uint32_t uiIndex, void** element)
{
    if (uiIndex >= table->usedCount)
    {
        table->usedCount = (uint16_t)(uiIndex + 1);
        if (*element != NULL)
            ++table->occupied;
    }
    else
    {
        if (*element != NULL)
        {
            if (table->slots[uiIndex] == NULL)
                ++table->occupied;
        }
        else
        {
            if (table->slots[uiIndex] != NULL)
                --table->occupied;
        }
    }
    table->slots[uiIndex] = *element;
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAt

// @f4 0x14012c750  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAt {
// src: New Vegas Pointer-array SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAt

// @f4 0x14012c7c0  shared/formcomponents/TESForm.h:1005
namespace ns_TESForm_AllFormsByEditorID_SetAt {
class TESForm;
struct Object;
struct AllFormsByEditorID;
struct Object3;

struct Object
{
    void* m0;
};

struct AllFormsByEditorID
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t SetAt(const char* apStr, TESForm* apValue);
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct StackObj60
{
};

unsigned char BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(Object3*, void*, int, Object*, void*, void*);
void BSTScatterTableBase_Rehash_BSFixedString_TESForm(Object3*);
void BSCRC32_GenerateCRC_uint64(void*, void*, int);
Object* BSFixedString_ctor_char(void*, const char*);
void BSFixedString_dtor(void*);

uint8_t AllFormsByEditorID::SetAt(const char* apStr, TESForm* apValue)
{
    unsigned char tmp[16];
    int tmp2;
    StackObj60 tmp3;
    Object* result = BSFixedString_ctor_char(tmp, apStr);
    Object3* sub = (Object3*)&m8;
    BSCRC32_GenerateCRC_uint64(&tmp2, result->m0, 0);
    int value4 = tmp2;
    unsigned char result3 = BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(sub, sub->m20, tmp2, result, &apValue, &tmp3);
    unsigned char value8 = result3;
    if (result3 == 0)
    {
        unsigned char result5;
        do
        {
            BSTScatterTableBase_Rehash_BSFixedString_TESForm(sub);
            result5 = BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(sub, sub->m20, value4, result, &apValue, &tmp3);
        } while (result5 == 0);
        value8 = result5;
    }
    BSFixedString_dtor(tmp);
    return value8;
}
}   // namespace ns_TESForm_AllFormsByEditorID_SetAt

// @f4 0x14012c880  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAtGrow {
struct SceneObject;

struct SceneObjectArray
{
    const void* dispatch;
    SceneObject** elements;
    uint16_t capacity;
    uint16_t usedSlots;
    uint16_t liveCount;
    uint16_t growth;

    void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(uint32_t newCapacity);
    void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAt(uint32_t index, SceneObject* const& object);
    uint32_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAtGrow(uint32_t index, SceneObject* const& object);
};

uint32_t SceneObjectArray::NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAtGrow(uint32_t uiIndex, SceneObject* const& element)
{
    if (uiIndex >= capacity)
        NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(uiIndex + growth);
    NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAt(uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetAtGrow

// @f4 0x14012c8d0  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAtGrow {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetSize(Object* object, uint32_t index);
void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAtGrow(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetSize(object, object->offset + uiIndex);
    }
    NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetAtGrow

// @f4 0x14012c920  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableHeapAllocator: inserts a_value under a 32-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, unsigned int a_key, int a_unk);

struct UIntKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(UIntKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned int* a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_uint_bool(UIntKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableHeapAllocator(UIntKeyMap* a_map, unsigned int* aKey, void* aValue)
{
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(a_map, a_map->entries, hashValue, aKey, aValue, &inserted)) {
        BSTScatterTableBase_Rehash_uint_bool(a_map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableHeapAllocator

// @f4 0x14012c9b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_3 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESDataHandler(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPointerHandle_char(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESDataHandler_3(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESDataHandler(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSPointerHandle_char(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_3

// @f4 0x14012ca40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_TESForm(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_TESForm(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableHeapAllocator

// @f4 0x14012cad0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESDataHandler_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Stream(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESDataHandler_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESDataHandler_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Stream(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_4

// @f4 0x14012cbd0  shared/tesforms/world/TESObjectREFR.h:679
namespace ns_TESObjectREFR_SetExtra {
extern "C" void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(void* self);
extern "C" void ExtraDataList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;


struct RefCounted {
    volatile long refCount;
};

extern "C" void TESObjectREFR_SetExtra(TESObjectREFR* self, void** aspExtraList)
{
    BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(reinterpret_cast<uint8_t*>(self) + 0x100);
    RefCounted* obj = static_cast<RefCounted*>(*aspExtraList);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ExtraDataList_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_TESObjectREFR_SetExtra

// @f4 0x14012cd50  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize {
struct PointerArray
{
    void* virtualFunctions;
    void** entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t occupied;
    uint16_t growth;

    void RemoveAt(uint16_t index)
    {
        if (entries[index])
        {
            entries[index] = 0;
            --occupied;
        }
    }

    void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(uint16_t newCapacity);
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void PointerArray::NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(uint16_t uiMaxSize)
{
    if (uiMaxSize != capacity)
    {
        if (uiMaxSize < firstFree)
        {
            for (uint16_t index = uiMaxSize; index < firstFree; ++index)
            {
                RemoveAt(index);
            }
            firstFree = uiMaxSize;
        }

        void** oldEntries = entries;
        capacity = uiMaxSize;
        if (uiMaxSize)
        {
            entries = static_cast<void**>(NiMalloc_uint64(uiMaxSize * sizeof(*entries)));
            for (uint16_t index = 0; index < firstFree; ++index)
            {
                entries[index] = oldEntries[index];
            }
            for (uint16_t index = firstFree; index < capacity; ++index)
            {
                entries[index] = 0;
            }
        }
        else
        {
            entries = 0;
        }
        NiFree_NiMemoryDefines(oldEntries);
    }
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize

// @f4 0x14012ce40  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_SetSize

// @f4 0x14012cf40  bsshader/shaders/BSImagespaceShaderLensFlare.h:204
extern void* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;

void BSLensFlareRenderData_ClearTextures(void*);
void BSLensFlareRenderData_LoadTextures(void*);

void BSImagespaceShaderLensFlare_SetSolarLensFlareDO(void* object)
{
    if (object != BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
        if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO != 0) {
            BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
        }
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO = object;
        if (object != 0) {
            BSLensFlareRenderData_LoadTextures(object);
        }
    }
}

// @f4 0x14012d140  VC/Memory:1442
namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_Delete {
struct MemoryManager;

struct Reference
{
    void* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSJobs_JobList_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void std_unique_ptr_InitJL_std_default_delete_InitJL_Delete(Reference* reference)
{
    void* object = reference->object;
    if (object == NULL)
        return;
    BSJobs_JobList_dtor(object);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_Delete

// @f4 0x14012d5e0  VC/Memory:1432
namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_reset {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


void BSJobs_JobList_dtor(OwnedObject* object);

// Sole owner of one heap object.
struct OwnedPointer
{
    OwnedObject* object;

    void std_unique_ptr_InitJL_std_default_delete_InitJL_reset(OwnedObject* replacement);
};

// Replaces the owned object, destroying and freeing the previous one.
void OwnedPointer::std_unique_ptr_InitJL_std_default_delete_InitJL_reset(OwnedObject* _Ptr)
{
    OwnedObject* previous = object;
    if (_Ptr != previous)
    {
        if (previous)
        {
            BSJobs_JobList_dtor(previous);
            GameHeapFree(previous);
        }
        object = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_reset

// @f4 0x1429a98b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler

// @f4 0x1429a98e0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESDataHandler {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESDataHandler(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESDataHandler

// @f4 0x1429a98f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler

// @f4 0x1429a9900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler

// @f4 0x1429a9910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler

// @f4 0x1429a9920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler

// @f4 0x1429a9930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler

// @f4 0x1429a9940  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler);
}

// @f4 0x1429a9950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler

// @f4 0x1429a9960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler

// @f4 0x1429a9970  shared/fileio/TESDataHandler.cpp:668
namespace ns_init_TESDataHandler_spBarterContainer {
extern uint8_t atexit_TESDataHandler_spBarterContainer;
void* atexit_atonexit(void*);

void* init_TESDataHandler_spBarterContainer(void) {
    return atexit_atonexit(&atexit_TESDataHandler_spBarterContainer);
}
}   // namespace ns_init_TESDataHandler_spBarterContainer

// @f4 0x1429a9980  shared/fileio/TESDataHandler.cpp:662
namespace ns_init_InitJL_spInitJL {
void atexit_InitJL_spInitJL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_InitJL_spInitJL()
{
    atexit_atonexit(atexit_InitJL_spInitJL);
}
}   // namespace ns_init_InitJL_spInitJL

// @f4 0x1429a9990  shared/fileio/TESDataHandler.cpp:299
namespace ns_init_ChemlabMenuCraftingLoopSound_DO {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t flag, const char* description);
int atexit_atonexit(void* destructor);

extern unsigned char ChemlabMenuCraftingLoopSound_DO[];
extern unsigned char atexit_ChemlabMenuCraftingLoopSound_DO[];

void init_ChemlabMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(ChemlabMenuCraftingLoopSound_DO, "CraftingLoopSound_Chemlab_DO", 0x84, "Loop played while cooking a recipe.");
    atexit_atonexit(atexit_ChemlabMenuCraftingLoopSound_DO);
}
}   // namespace ns_init_ChemlabMenuCraftingLoopSound_DO

// @f4 0x1429a99d0  shared/fileio/TESDataHandler.cpp:298
namespace ns_init_CookingMenuCraftingLoopSound_DO {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char CookingMenuCraftingLoopSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CookingMenuCraftingLoopSound_DO();

void init_CookingMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(CookingMenuCraftingLoopSound_DO, "CraftingLoopSound_Cooking_DO", 0x84, "Loop played while cooking a recipe.");
    atexit_atonexit(atexit_CookingMenuCraftingLoopSound_DO);
}
}   // namespace ns_init_CookingMenuCraftingLoopSound_DO

// @f4 0x1429a9a10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESDataHandler {
extern float DEG_1_TESDataHandler;
extern float DEG_15_TESDataHandler;

// Derives one global setting from another at startup.
void init_DEG_15_TESDataHandler()
{
    DEG_15_TESDataHandler = DEG_1_TESDataHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_TESDataHandler

// @f4 0x1429a9a30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESDataHandler;
extern float DEG_1_TESDataHandler;

void init_DEG_1_TESDataHandler()
{
    DEG_1_TESDataHandler = DEG_TO_RAD_TESDataHandler;
}

// @f4 0x1429a9a50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESDataHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESDataHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESDataHandler, 0);
}

// @f4 0x1429a9a60  shared/fileio/TESDataHandler.cpp:300
namespace ns_init_ExamineMenuCraftingLoopSound_DO {
extern unsigned char ExamineMenuCraftingLoopSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ExamineMenuCraftingLoopSound_DO();

void init_ExamineMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(ExamineMenuCraftingLoopSound_DO, "CraftingLoopSound_Examine_DO", 0x84, "Loop played while crafting a mod via the examine menu.");
    atexit_atonexit(atexit_ExamineMenuCraftingLoopSound_DO);
}
}   // namespace ns_init_ExamineMenuCraftingLoopSound_DO

// @f4 0x1429a9aa0  shared/fileio/TESDataHandler.cpp:8346
extern uint32_t NextIDLock_uiLockCount;

void init_NextIDLock()
{
    NextIDLock_uiLockCount = 0;
}

// @f4 0x1429a9ab0  shared/fileio/TESDataHandler.cpp:674
namespace ns_init_RegisteredPluginArchiveLock {
extern uint8_t atexit_RegisteredPluginArchiveLock;
void* atexit_atonexit(void*);

void* init_RegisteredPluginArchiveLock(void) {
    return atexit_atonexit(&atexit_RegisteredPluginArchiveLock);
}
}   // namespace ns_init_RegisteredPluginArchiveLock

// @f4 0x1429a9ac0  shared/fileio/TESDataHandler.cpp:673
namespace ns_init_RegisteredPluginArchiveStreams {
void atexit_RegisteredPluginArchiveStreams();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RegisteredPluginArchiveStreams()
{
    atexit_atonexit(atexit_RegisteredPluginArchiveStreams);
}
}   // namespace ns_init_RegisteredPluginArchiveStreams

// @f4 0x1429a9ad0  shared/fileio/TESDataHandler.cpp:687
namespace ns_init_RegistryClearListener {
void atexit_RegistryClearListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object RegistryClearListener is statically initialised with the `anonymous namespace'::ArchiveClearRegistrationListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ArchiveClearRegistrationListener object.
int RegisterExitDestructor_ArchiveClearRegistrationListener()
{
    return atexit_atonexit(atexit_RegistryClearListener);
}
}   // namespace ns_init_RegistryClearListener

// @f4 0x1429a9ae0  shared/fileio/TESDataHandler.cpp:1770
namespace ns_init_StartsEnabledQuestsMap {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t StartsEnabledQuestsMap_uiSize;
extern uint32_t StartsEnabledQuestsMap_uiFree;
extern uint32_t StartsEnabledQuestsMap_uiLastFree;
extern uint8_t* StartsEnabledQuestsMap_pTable;
extern uint8_t atexit_StartsEnabledQuestsMap[];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void atexit_atonexit(void* object);

struct QuestStartEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1429a9ae0
void init_StartsEnabledQuestsMap()
{
    uint32_t capacity = 1;
    uint32_t remaining = 31;
    do {
        uint32_t current = remaining;
        --remaining;
        if (current == 0)
            break;
        capacity += capacity;
    } while (capacity < 0x200);

    StartsEnabledQuestsMap_uiSize = capacity;
    StartsEnabledQuestsMap_uiFree = capacity;
    StartsEnabledQuestsMap_uiLastFree = capacity;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    uint8_t* buffer = (uint8_t*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (size_t)capacity << 4, 0, false);
    StartsEnabledQuestsMap_pTable = buffer;

    if (buffer) {
        uint32_t count = StartsEnabledQuestsMap_uiSize;
        if (count) {
            QuestStartEntry* entry = (QuestStartEntry*)buffer;
            do {
                entry->unk08 = 0;
                ++entry;
            } while (--count);
        }
    }

    atexit_atonexit(atexit_StartsEnabledQuestsMap);
}
}   // namespace ns_init_StartsEnabledQuestsMap

// @f4 0x1429a9b80  shared/fileio/TESDataHandler.cpp:303
namespace ns_init_VendorKeywordLinkedRefFormList {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t flag, void* data);
int atexit_atonexit(void* destructor);

extern unsigned char VendorKeywordLinkedRefFormList[];
extern unsigned char str_Formlist_of_keywords_used_to_find_a_ref[];
extern unsigned char atexit_VendorKeywordLinkedRefFormList[];

void init_VendorKeywordLinkedRefFormList()
{
    BGSDefaultObject_ctor(VendorKeywordLinkedRefFormList, "VendorKeywordLinkedRefFormList", 0x5e, str_Formlist_of_keywords_used_to_find_a_ref);
    atexit_atonexit(atexit_VendorKeywordLinkedRefFormList);
}
}   // namespace ns_init_VendorKeywordLinkedRefFormList

// @f4 0x1429aa040  shared/fileio/TESDataHandler.cpp:358


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bSkipAnimationTextExport;   // INISetting "bSkipAnimationTextExport:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bSkipAnimationTextExport();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkipAnimationTextExport:Animation": registers it with the INISettingCollection.
// src: STRING "bSkipAnimationTextExport:Animation" (the key of the setting at bSkipAnimationTextExport)
void InitINISetting_bSkipAnimationTextExport_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bSkipAnimationTextExport);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bSkipAnimationTextExport);
}

// @f4 0x1429aa0a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESDataHandler {
extern float fHk2BSScaleSC_TESDataHandler;
extern float fBS2HkScaleSC_TESDataHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESDataHandler()
{
    fBS2HkScaleSC_TESDataHandler = 1.0f / fHk2BSScaleSC_TESDataHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESDataHandler

// @f4 0x1429aa0c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESDataHandler {
extern float DEG_15_TESDataHandler;
extern float fMaxAngleToConsiderForwardC_TESDataHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESDataHandler()
{
    fMaxAngleToConsiderForwardC_TESDataHandler = DEG_15_TESDataHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESDataHandler

// @f4 0x1429aa0e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESDataHandler {
extern float DEG_15_TESDataHandler;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESDataHandler;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESDataHandler()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESDataHandler = DEG_15_TESDataHandler;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESDataHandler

// @f4 0x1429aa100  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESDataHandler {
extern float DEG_1_TESDataHandler;
extern float fSmallAngleS_TESDataHandler;

void init_Movement_Constants_fSmallAngleS_TESDataHandler()
{
    fSmallAngleS_TESDataHandler = DEG_1_TESDataHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESDataHandler

// @f4 0x1429aa120  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESDataHandler {
extern float DEG_1_TESDataHandler;
extern float fSmallAngleSpeedS_TESDataHandler;

void init_Movement_Constants_fSmallAngleSpeedS_TESDataHandler()
{
    fSmallAngleSpeedS_TESDataHandler = DEG_1_TESDataHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESDataHandler

// @f4 0x1429aa1a0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESDataHandler {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_TESDataHandler;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_TESDataHandler();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_TESDataHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESDataHandler, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESDataHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESDataHandler

// @f4 0x1429aa230  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESDataHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESDataHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESDataHandler();

void init_BSScript_Constants_sEmptyStateNameC_TESDataHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESDataHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESDataHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESDataHandler

// @f4 0x1429aa440  bsscript/bsscriptconstants.h:45
struct BSFixedString;
extern BSFixedString sSelfVarNameC_TESDataHandler;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_TESDataHandler();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_TESDataHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESDataHandler, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESDataHandler);
}

// @f4 0x1429aa470  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESDataHandler {
struct BSFixedString;
extern BSFixedString sStateVarNameC_TESDataHandler;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_TESDataHandler();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_TESDataHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESDataHandler, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESDataHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESDataHandler

// @f4 0x1429aa4a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESDataHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESDataHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler

// @f4 0x1429aa4d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESDataHandler {
extern "C" float fBS2HkScaleSC_TESDataHandler;
extern "C" float vBS2HkScaleSC_TESDataHandler;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESDataHandler;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESDataHandler;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESDataHandler()
{
    float v = fBS2HkScaleSC_TESDataHandler;
    vBS2HkScaleSC_TESDataHandler = v;
    vBS2HkScaleSC_m128_f32_1_TESDataHandler = v;
    vBS2HkScaleSC_m128_f32_2_TESDataHandler = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESDataHandler

// @f4 0x1429aa500  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESDataHandler {
extern "C" float fHk2BSScaleSC_TESDataHandler;
extern "C" float vHk2BSScaleSC_TESDataHandler;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESDataHandler;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESDataHandler;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESDataHandler()
{
    float v = fHk2BSScaleSC_TESDataHandler;
    vHk2BSScaleSC_TESDataHandler = v;
    vHk2BSScaleSC_m128_f32_1_TESDataHandler = v;
    vHk2BSScaleSC_m128_f32_2_TESDataHandler = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESDataHandler

// @f4 0x142b56830
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    NiRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        NiRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESDataHandler

// @f4 0x142b56890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESDataHandler

// @f4 0x142b568a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESDataHandler

// @f4 0x142b568b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESDataHandler

// @f4 0x142b568c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESDataHandler()
{
}

// @f4 0x142b568d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESDataHandler

// @f4 0x142b568e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESDataHandler

// @f4 0x142b568f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESDataHandler

// @f4 0x142b56900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESDataHandler

// @f4 0x142b56910
namespace ns_atexit_TESDataHandler_spBarterContainer {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TESDataHandler_spBarterContainer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_TESDataHandler_spBarterContainer()
{
    TESDataHandler_spBarterContainer.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_TESDataHandler_spBarterContainer

// @f4 0x142b56940
namespace ns_atexit_InitJL_spInitJL {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* InitJL_spInitJL;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*);

void atexit_InitJL_spInitJL()
{
    void* value = InitJL_spInitJL;
    if (value != 0) {
        BSJobs_JobList_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
}
}   // namespace ns_atexit_InitJL_spInitJL

// @f4 0x142b569a0
namespace ns_atexit_ChemlabMenuCraftingLoopSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChemlabMenuCraftingLoopSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ChemlabMenuCraftingLoopSound_DO() { BGSDefaultObject_dtor(&ChemlabMenuCraftingLoopSound_DO); }
}   // namespace ns_atexit_ChemlabMenuCraftingLoopSound_DO

// @f4 0x142b569b0
namespace ns_atexit_CookingMenuCraftingLoopSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CookingMenuCraftingLoopSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CookingMenuCraftingLoopSound_DO() { BGSDefaultObject_dtor(&CookingMenuCraftingLoopSound_DO); }
}   // namespace ns_atexit_CookingMenuCraftingLoopSound_DO

// @f4 0x142b569c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuCraftingLoopSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ExamineMenuCraftingLoopSound_DO() { BGSDefaultObject_dtor(&ExamineMenuCraftingLoopSound_DO); }

// @f4 0x142b569d0
namespace ns_atexit_RegisteredPluginArchiveLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_RegisteredPluginArchiveLock()
{
}
}   // namespace ns_atexit_RegisteredPluginArchiveLock

// @f4 0x142b569e0
namespace ns_atexit_RegisteredPluginArchiveStreams {
extern unsigned char RegisteredPluginArchiveStreams_at_8[];
void BSTScatterTableBase_KillTable_Stream(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSResource(void*);
void BSTScatterTableKernel_NoOpFunctor_Stream();

void atexit_RegisteredPluginArchiveStreams()
{
    BSTScatterTableBase_KillTable_Stream(RegisteredPluginArchiveStreams_at_8, BSTScatterTableKernel_NoOpFunctor_Stream, 1);
    BSTScatterTableKernel_dtor_BSResource(RegisteredPluginArchiveStreams_at_8);
}
}   // namespace ns_atexit_RegisteredPluginArchiveStreams

// @f4 0x142b56a10
namespace ns_atexit_RegistryClearListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
extern void* RegistryClearListener;

void atexit_RegistryClearListener()
{
    RegistryClearListener = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
}
}   // namespace ns_atexit_RegistryClearListener

// @f4 0x142b56a20
namespace ns_atexit_StartsEnabledQuestsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StartsEnabledQuestsMap_at_8;
void BSTScatterTableBase_dtor_uint_bool(void *object);

void atexit_StartsEnabledQuestsMap() { BSTScatterTableBase_dtor_uint_bool(&StartsEnabledQuestsMap_at_8); }
}   // namespace ns_atexit_StartsEnabledQuestsMap

// @f4 0x142b56a30
namespace ns_atexit_VendorKeywordLinkedRefFormList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VendorKeywordLinkedRefFormList;
void BGSDefaultObject_dtor(void *object);

void atexit_VendorKeywordLinkedRefFormList() { BGSDefaultObject_dtor(&VendorKeywordLinkedRefFormList); }
}   // namespace ns_atexit_VendorKeywordLinkedRefFormList

// @f4 0x142b56d40
namespace ns_atexit_bSkipAnimationTextExport {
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

// The INI setting "bSkipAnimationTextExport:Animation".
extern SettingT<INISettingCollection> bSkipAnimationTextExport;

// Exit-time destructor of the INI setting "bSkipAnimationTextExport:Animation".  src: STRING "bSkipAnimationTextExport:Animation" (the setting's key)
void DestroyINISetting_bSkipAnimationTextExport_Animation()
{
    bSkipAnimationTextExport.~SettingT();
}
}   // namespace ns_atexit_bSkipAnimationTextExport

// @f4 0x142b56dc0
namespace ns_atexit_BSTSingletonImplicit_instance_BGSObjectVisibilityManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_instance;
void BGSObjectVisibilityManager_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BGSObjectVisibilityManager() { BGSObjectVisibilityManager_dtor(&BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSObjectVisibilityManager

// @f4 0x142b56dd0
namespace ns_atexit_BSTSingletonImplicit_instance_NavMeshObstacleCoverManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_instance;
void NavMeshObstacleCoverManager_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_NavMeshObstacleCoverManager() { NavMeshObstacleCoverManager_dtor(&BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_NavMeshObstacleCoverManager

// @f4 0x142b56de0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESDataHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESDataHandler() { BSFixedString_dtor(&sBaseObjectNameC_TESDataHandler); }

// @f4 0x142b56e30
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESDataHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESDataHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESDataHandler() { BSFixedString_dtor(&sEmptyStateNameC_TESDataHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESDataHandler

// @f4 0x142b56f80
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESDataHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESDataHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESDataHandler() { BSFixedString_dtor(&sSelfVarNameC_TESDataHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESDataHandler

// @f4 0x142b56f90
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESDataHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESDataHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESDataHandler() { BSFixedString_dtor(&sStateVarNameC_TESDataHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESDataHandler

// @f4 0x142b56fa0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESDataHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESDataHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESDataHandler
