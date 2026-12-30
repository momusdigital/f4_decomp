// Functions of bsscript/BSScriptUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <memory>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <functional>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSIntToType.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/DatabaseHandles.h"
#include "shared/FixedStr.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/InitializedOwner.h"
#include "shared/InstancePool.h"
#include "shared/Member28_Object.h"
#include "shared/Member8_Object.h"
#include "shared/MessageObject.h"
#include "shared/PoolState.h"
#include "shared/RefCounted.h"
#include "shared/RefObj.h"
#include "shared/RefObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/StringHandle.h"
#include "shared/TwoPointers.h"
#include "shared/TableEntry.h"
#include "shared/Writer.h"
#include "shared/MapEntry.h"
#include "shared/BSStorage.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/StreamBuffer.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x14270deb0  bsscript/BSScriptUtilities.cpp:262
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* BSScript_Internal_ReadableStringTable_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x14270ded0  bsscript/BSScriptUtilities.cpp:269
namespace ns_BSScript_Internal_ReadableStringTable_Init {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};
}

// Stand-in: only the virtual read slot is used here.
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena
{
public:
    T* Allocate() { return new (Reserve()) T; }

private:
    void* Reserve();
};

namespace BSScript
{
namespace Internal
{

enum StringIndexSize
{
    SIS_SMALL = 0,
    SIS_LARGE = 1,
    SIS_NONE = 2
};

class ReadableStringTable
{
public:
    class StringEntry
    {
    public:
        const char* pOriginalData;
        BSFixedString ConvertedString;
    };

    class StringTableScrapPage
    {
    public:
        StringTableScrapPage() { pEnd = (const char*)&pCurr; pCurr = Buffer; }
        bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int auiLength, StringEntry& arEntry);

        char Buffer[0x1000];
        char* pCurr;
        const char* pEnd;
    };

    void Clear();
    bool Init(const BSStorage& aInput, StringIndexSize aIndexSize);

private:
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& GetScrapPageArena();
    BSScrapArray<StringEntry>& GetEntryArray();

    void* spScrapPages;
    void* spEntries;
    StringIndexSize IndexSize;
};

}
}

extern const char cEmptyStringC[];
extern const char str_empty[];
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void BSFixedString_operator_assign(BSFixedString* apDest, const BSFixedString* apSource);
int atexit_atonexit(void (*apFunc)());
void atexit_BSFixedString_QEmptyString_empty();

using namespace BSScript::Internal;

// src: PC_PDB_2019 0x14270ded0
bool ReadableStringTable::Init(const BSStorage& aInput, StringIndexSize aIndexSize)
{
    Clear();

    IndexSize = aIndexSize;
    unsigned int count = 0;
    bool success = true;
    bool ok = true;
    unsigned short stringLength;

    switch (aIndexSize)
    {
    case SIS_SMALL:
        {
            int result = aInput.Read(sizeof(unsigned short), &stringLength);
            unsigned short count16 = 0;
            if (result == 0)
                count16 = stringLength;
            count = count16;
            ok = result == 0;
        }
        break;
    case SIS_LARGE:
        {
            unsigned int storedCount;
            int result = aInput.Read(sizeof(unsigned int), &storedCount);
            if (result == 0)
                count = storedCount;
            ok = result == 0;
        }
        break;
    default:
        break;
    }
    success = ok;

    if (count == 0)
        return success;

    BSScrapArray<StringEntry>& entries = GetEntryArray();
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& arena = GetScrapPageArena();
    entries.SetSize(count);

    unsigned int index = 0;
    StringTableScrapPage* page = arena.Allocate();

    do
    {
        if (aInput.Read(2, &stringLength) == 0)
        {
            struct StringLength
            {
                unsigned short length;
                size_t StorageSize() const { return size_t(length) + 1; } // Include the terminator.
            };
            const StringLength text = { stringLength };
            if (text.length != 0)
            {
                if (&page->pCurr[text.StorageSize()] > page->pEnd)
                    page = arena.Allocate();
                success = page->ReadStringIntoBuffer(aInput, text.length, entries[index]);
            }
            else
            {
                StringEntry& entry = entries[index];
                entry.pOriginalData = cEmptyStringC;
                if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
                {
                    BSFixedString_QEmptyString_local_static_guard |= 1;
                    BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
                    atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
                }
                BSFixedString_operator_assign(&entry.ConvertedString, &BSFixedString_QEmptyString_empty);
            }
        }
        if (!success)
            break;
        ++index;
    } while (index < count);

    return success;
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_Init

// @f4 0x14270e0b0  bsscript/BSScriptUtilities.cpp:313
namespace ns_BSScript_Internal_ReadableStringTable_Clear {
void DestroyAllocatedStringPairs(void* pairsField, void* pairs);
void BSTObjectArena_dtor_ReadableStringTable(void* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// An owner of a heap-allocated object and a table of allocated string pairs.
struct ReadableStringTable
{
    void* object;
    void* pairs;
    void Clear();
};

// Releases the string pairs, then destroys and frees the owned object.
void ReadableStringTable::Clear()
{
    if (pairs)
    {
        DestroyAllocatedStringPairs(&pairs, pairs);
        pairs = 0;
    }
    void* object = this->object;
    if (object)
    {
        BSTObjectArena_dtor_ReadableStringTable(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
        this->object = 0;
    }
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_Clear

// @f4 0x14270e130  bsscript/BSScriptUtilities.cpp:323
namespace ns_BSScript_Internal_ReadableStringTable_ReadString {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString&);
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void StorageSlot1();
    virtual void StorageSlot2();
    virtual void StorageSlot3();
    virtual int Read(uint32_t size, void* buffer) const;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aInput, BSFixedString& arString) const;

private:
    struct StringEntry {
        const BSFixedString& GetString() const;
        uint64_t storage[2];
    };

    struct EntryArray {
        void* allocator;
        StringEntry* data;
        uint64_t capacity;
        uint32_t size;
    };

    enum StringIndexSize { Index16, Index32 };
    void* spScrapPages;
    EntryArray* spEntries;
    StringIndexSize IndexSize;
};

// src: PC_PDB_2019 0x14270e130
bool ReadableStringTable::ReadString(const BSStorage& aInput, BSFixedString& arString) const
{
    uint32_t index = 0;
    bool success = true;
    switch (IndexSize) {
    case Index16: {
        uint16_t value;
        const int status = aInput.Read(sizeof(value), &value);
        uint16_t shortIndex = static_cast<uint16_t>(index);
        if (status == 0)
            shortIndex = value;
        index = shortIndex;
        success = status == 0;
        break;
    }
    case Index32: {
        uint32_t value;
        const int status = aInput.Read(index + sizeof(value), &value);
        if (status == 0)
            index = value;
        success = status == 0;
        break;
    }
    }

    if (success && spEntries && index < spEntries->size) {
        arString = spEntries->data[index].GetString();
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        arString = BSFixedString_QEmptyString_empty;
    }
    return success;
}
}
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_ReadString

// @f4 0x14270e220  bsscript/BSScriptUtilities.cpp:341
namespace ns_BSScript_Internal_ReadableStringTable_SkipString {
// Stream with a vtable; reads report zero on success.
// src: RTTI
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t offset, int origin) const;
    virtual int Read(uint64_t numBytes, void* buffer) const;
};

namespace BSScript {
namespace Internal {

enum StringIndexSize
{
    SIS_SMALL = 0,
    SIS_LARGE = 1
};

class ReadableStringTable
{
public:
    bool SkipString(const BSStorage& aInput) const;

    void* spScrapPages;
    void* spEntries;
    StringIndexSize IndexSize;
};

// src: PC_PDB_2019 0x14270e220
bool ReadableStringTable::SkipString(const BSStorage& aInput) const
{
    uint16_t smallIndex;
    uint32_t largeIndex;
    bool result = true;
    switch (IndexSize) {
    case SIS_SMALL:
        result = aInput.Read(sizeof(smallIndex), &smallIndex) == 0;
        break;
    case SIS_LARGE:
        result = aInput.Read(sizeof(largeIndex), &largeIndex) == 0;
        break;
    }
    return result;
}

}
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_SkipString

// @f4 0x14270e280  bsscript/BSScriptUtilities.cpp:353
namespace ns_BSScript_Internal_ReadableStringTable_ReadSizedInt {
// src: PC_PDB_2019 0x14270e280
// Reads either a 16-bit or 32-bit unsigned integer from aInput according to IndexSize.

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int32_t ReadBytes(uint32_t size, void* buffer) const;

    template <class T>
    int32_t Read(T& outVal) const
    {
        T temp;
        int32_t err = ReadBytes(sizeof(T), &temp);
        if (err == 0)
            outVal = temp;
        return err;
    }
};

namespace BSScript
{
    namespace Internal
    {
        enum StringIndexSize
        {
            kIndexSize16 = 0,
            kIndexSize32 = 1
        };

        class ReadableStringTable
        {
        public:
            uint64_t spScrapPages;
            uint64_t spEntries;
            StringIndexSize IndexSize;

        private:
            bool ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const;
        };

        bool ReadableStringTable::ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const
        {
            bool ok = true;
            switch (IndexSize)
            {
            case kIndexSize16:
            {
                uint16_t shortVal = 0;
                ok = (aInput.Read(shortVal) == 0);
                arValue = shortVal;
                break;
            }
            case kIndexSize32:
                ok = (aInput.Read(arValue) == 0);
                break;
            }
            return ok;
        }
    }
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_ReadSizedInt

// @f4 0x14270e310  bsscript/BSScriptUtilities.cpp:196
namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_ctor {
extern "C" {
    void BSFixedString_ctor(void* param1);
}

struct StringEntry {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

StringEntry* BSScript_Internal_ReadableStringTable_StringEntry_ctor(StringEntry* self) {
    self->unk_field_0 = 0;
    BSFixedString_ctor(&self->unk_field_1);
    return self;
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_ctor

// @f4 0x14270e340  bsscript/BSScriptUtilities.cpp:203
namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_GetString {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);
void BSFixedString_operator_assign_2(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * BSScript_Internal_ReadableStringTable_StringEntry_GetString(uint64_t *self)

{
  int length;
  uint64_t value2;
  uint8_t auStackX_8 [8];

  if (((char *)*self != (char *)0x0) && (*(char *)*self != '\0')) {
    length = (int)(BSFixedString_QLength((uint64_t)(self + 1)));
    if (length == 0) {
      value2 = BSFixedString_ctor_char((uint64_t)(auStackX_8),(uint64_t)(*self));
      BSFixedString_operator_assign_2((uint64_t)(self + 1),(uint64_t)(value2));
      BSFixedString_dtor((uint64_t)(auStackX_8));
    }
    return self + 1;
  }
  return self + 1;
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_GetString

// @f4 0x14270e3b0  bsscript/BSScriptUtilities.cpp:214
namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_SetStringData {
struct StringEntry;

struct StringEntry
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    void SetStringData(void* apArg2);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void StringEntry::SetStringData(void* pData)
{
    m0 = pData;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&m8, BSFixedString_QEmptyString_empty);
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringEntry_SetStringData

// @f4 0x14270e570  bsscript/BSScriptUtilities.cpp:375
namespace ns_BSScript_Internal_ReadableStringTable_GetScrapPageArena {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Initialises the lazily created block.  src: traced callee
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* block);

// Stores the new block in the slot, releasing the old one.  src: traced callee
extern "C" void std_unique_ptr_reset_StringTableScrapPage(void** slot, void* value);

// The lazily created block.  src: reasoned name
struct LazyBlock {
    void* heap;        // 0x00
    void* field08;     // 0x08
    void* field10;     // 0x10
    void* field18;     // 0x18
    void* field20;     // 0x20
    void* field28;     // 0x28
    void* field30;     // 0x30
    uint32_t field38;  // 0x38
    uint32_t pad3c;    // 0x3c
};

// Returns the slot's block, creating it on first use.  src: reasoned name
void* LazySlot_Get(void** self)
{
    if (*self == NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        LazyBlock* block = (LazyBlock*)MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
        if (block != NULL) {
            BSTObjectArenaScrapAllocBase_ctor(block);

            block->field18 = NULL;
            block->field20 = NULL;
            block->field28 = NULL;
            block->field08 = NULL;
            block->field10 = &block->field08;
            block->field30 = NULL;
            block->field38 = 0;
        } else {
            block = NULL;
        }

        std_unique_ptr_reset_StringTableScrapPage(self, block);
    }

    return *self;
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_GetScrapPageArena

// @f4 0x14270e6f0  bsscript/BSScriptUtilities.cpp:400
namespace ns_BSScript_Internal_WritableStringTable_ctor {
struct WritableStringTable
{
    uint64_t spStringTable;
    uint64_t unknown008;
    uint32_t unknown010;
};

WritableStringTable* BSScript_Internal_WritableStringTable_ctor(WritableStringTable* object, uint32_t aIndexSize)
{
    memset(object, 0, 0x10);
    object->unknown010 = aIndexSize;
    return object;
}
}   // namespace ns_BSScript_Internal_WritableStringTable_ctor

// @f4 0x14270e840  bsscript/BSScriptUtilities.cpp:426
namespace ns_BSScript_Internal_WritableStringTable_Clear {
// BSScript_Internal_WritableStringTable_Clear: releases the two owned objects: the first is torn down and returned to the
// small-block pool; the second is torn down and its block (whose header just before it names
// the owning allocator) is freed.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);
void ScrapHeap_Deallocate(void* a_allocator, void* a_block);

struct PooledPart
{
    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();
};

struct AllocatedPartBody
{
    void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator();
};

struct AllocatedPart
{
    void* unk00;
    AllocatedPartBody body;
};

struct AllocatedPartHeader
{
    void* allocator;
    AllocatedPart part;
};

struct WritableStringTable
{
    void BSScript_Internal_WritableStringTable_Clear();

    PooledPart* pooled;
    AllocatedPart* allocated;
};

void WritableStringTable::BSScript_Internal_WritableStringTable_Clear()
{
    PooledPart* first = pooled;
    if (first) {
        first->BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, first, 0);
        pooled = 0;
    }
    AllocatedPart* second = allocated;
    if (second) {
        second->body.BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator();
        AllocatedPartHeader* header = reinterpret_cast<AllocatedPartHeader*>(reinterpret_cast<char*>(second) - 8);
        ScrapHeap_Deallocate(header->allocator, header);
        allocated = 0;
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_Clear

// @f4 0x14270e8d0  bsscript/BSScriptUtilities.cpp:435
namespace ns_BSScript_Internal_WritableStringTable_Write {
class BSStorage;

namespace BSScript {
namespace Internal {

struct ScrapHeap;

// Scrap-heap allocator the arena pages come from.
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;  // 00
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

// Page-based arena of interned strings, 32 per page.
class BSTObjectArena
{
public:
    struct Page
    {
        BSFixedString buffer[32];  // 000
        Page* pNext;               // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        BSFixedString* pCurrPos;  // 00
        Page* pCurrPage;          // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(BSFixedString* a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}

        bool operator!=(const Iterator& a_rhs) const { return pCurrPos != a_rhs.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<BSFixedString*>(pCurrPage->End())) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage != nullptr)
                    pCurrPos = reinterpret_cast<BSFixedString*>(pCurrPage->Begin());
            }
            return *this;
        }
    };

    // A position that left the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<BSFixedString*>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    ScrapHeap* scrapHeap;  // 00
    Page* pHead;           // 08
    Page** ppTail;         // 10
    Page* pCurr;           // 18
    Page* pAvail;          // 20
    char* pCurrAddPos;     // 28
    char* pCurrHeadPos;    // 30
    unsigned int Size;     // 38
};

// String table of the script VM that can be written to a save.
class WritableStringTable
{
public:
    bool Write(BSStorage& arOutput) const;

    BSTObjectArena* spStringTable;  // 00
    void* spStrReferenceMap;        // 08
    int IndexSize;                  // 10
};

}  // namespace Internal
}  // namespace BSScript

bool BSScript_Internal_WritableStringTable_WriteSizedInt(const BSScript::Internal::WritableStringTable* self, unsigned int index, BSStorage& arOutput);
int BSStorage_WriteString(BSStorage& arOutput, const char* str, bool isBinary);
const char* BSFixedString_QString(const BSFixedString* str);

// src: PC_PDB_2019 0x14270e8d0
bool BSScript::Internal::WritableStringTable::Write(BSStorage& arOutput) const
{
    bool result = BSScript_Internal_WritableStringTable_WriteSizedInt(this, spStringTable->Size, arOutput);

    BSTObjectArena& arena = *spStringTable;
    for (BSTObjectArena::Iterator it = arena.Begin(), itEnd = arena.End(); it != itEnd && result; ++it) {
        result = BSStorage_WriteString(arOutput, BSFixedString_QString(it.pCurrPos), true) == 0;
    }
    return result;
}
}   // namespace ns_BSScript_Internal_WritableStringTable_Write

// @f4 0x14270e9e0  bsscript/BSScriptUtilities.cpp:460
namespace ns_BSScript_Internal_WritableStringTable_WriteString {
struct BSFixedString { const char* pData; };

struct StringEntry {
    const char* key;
    unsigned int value;
    StringEntry* next;
};

struct StringRefMap {
    char pad0[0xc];
    unsigned int mask;
    char pad1[0x8];
    StringEntry* sentinel;
    char pad2[0x8];
    StringEntry* buckets;

    bool GetAt(const BSFixedString& k, unsigned int hash, unsigned int& out) const
    {
        StringEntry* found = 0;
        if (buckets) {
            StringEntry* e = &buckets[hash & (mask - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k.pData) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            out = found->value;
        }
        return result;
    }
};

namespace BSScript { namespace Internal {
class WritableStringTable {
public:
    void* spStringTable;
    StringRefMap* spStrReferenceMap;
    unsigned int IndexSize;
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

private:
    bool WriteSizedInt(unsigned int value, BSStorage& arOutput) const;
};
}}

void BSCRC32_GenerateCRC_uint64(unsigned int& out, unsigned long long data, unsigned int seed);

// src: PC_PDB_2019 0x14270e9e0
bool BSScript::Internal::WritableStringTable::WriteString(BSStorage& arOutput, const BSFixedString& aString) const
{
    StringRefMap* map = spStrReferenceMap;
    unsigned int index = 0;
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(hash, *(unsigned long long*)&aString, 0);
    bool ok = map->GetAt(aString, hash, index);
    if (ok) {
        ok = WriteSizedInt(index, arOutput);
    }
    return ok;
}
}   // namespace ns_BSScript_Internal_WritableStringTable_WriteString

// @f4 0x14270ea90  bsscript/BSScriptUtilities.cpp:475
namespace ns_BSScript_Internal_WritableStringTable_GetStringTable {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(char* pool, unsigned int* state);
extern "C" void* MemoryManager_Allocate(char* pool, size_t size, unsigned int alignment, bool aligned);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena);
extern "C" void std_unique_ptr_reset_BSTObjectArena_32(void* owner, void* ptr);



template <class T, class A, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase
{
public:
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace std {
template <class T> struct default_delete
{
    void operator()(T* p) const;
};
template <class T, class D> class unique_ptr
{
public:
    T* ptr;
    void reset(T* p);
};
}

namespace BSScript { namespace Internal {

class WritableStringTable
{
public:
    typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Arena;

    std::unique_ptr<Arena, std::default_delete<Arena> > spStringTable;
    void* spStrReferenceMap;
    const void* IndexSize;

    Arena& GetStringTable();
};

// src: PC_PDB_2019 0x14270ea90
BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& WritableStringTable::GetStringTable()
{
    if (!spStringTable.ptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        Arena* arena = static_cast<Arena*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40u, 0u, false));
        if (arena)
        {
            BSTObjectArenaScrapAllocBase_ctor(arena);
            arena->pCurr = 0;
            arena->pAvail = 0;
            arena->pCurrAddPos = 0;
            arena->pHead = 0;
            arena->ppTail = &arena->pHead;
            arena->pCurrHeadPos = 0;
            arena->Size = 0;
        }
        else
        {
            arena = 0;
        }
        std_unique_ptr_reset_BSTObjectArena_32(this, arena);
    }
    return *spStringTable.ptr;
}

} }
}   // namespace ns_BSScript_Internal_WritableStringTable_GetStringTable

// @f4 0x14270eb40  bsscript/BSScriptUtilities.cpp:487
namespace ns_BSScript_Internal_WritableStringTable_GetReferenceMap {
// src: PC_PDB_2019 0x14270eb40
// BSScript/BSScriptUtilities.cpp

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)


// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    ScrapHeap* GetThreadScrapHeap() throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N> struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

// src: PC_PDB_2019 (reduced: the layout of the scrap-heap table)
template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase() throw();

    uint32_t uiPad08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pSentinel;        // 18
    ScrapHeap* pHeap;       // 20
    void* pEntries;         // 28

    template <class Key, class Value> friend class BSTScrapHashMap;
};

// src: PC_PDB_2019
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    BSTScrapHashMap() throw();

    // scrap-heap blocks remember their heap in the 8 bytes before the object
    static __forceinline void* operator new(size_t auiSize) throw()
    {
        ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
        ScrapHeap** ppBlock = (ScrapHeap**)pHeap->Allocate(auiSize + sizeof(ScrapHeap*), 8);
        if (ppBlock)
        {
            *ppBlock = pHeap;
            ++ppBlock;
        }
        return ppBlock;
    }

    static void operator delete(void* apMemory)
    {
        ScrapHeap** ppBlock = (ScrapHeap**)apMemory - 1;
        (*ppBlock)->Deallocate(ppBlock);
    }

    uint64_t uiPad00;
    Table table;            // 08
};

namespace BSScript
{
    namespace Internal
    {
        template <class T, class Alloc, unsigned int N> class BSTObjectArena;

        // src: PC_PDB_2019
        class WritableStringTable
        {
        public:
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;   // 00 std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> >
            std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int> > spStrReferenceMap;   // 08
        };

        BSTScrapHashMap<BSFixedString, unsigned int>& WritableStringTable::GetReferenceMap()
        {
            if (!spStrReferenceMap)
                spStrReferenceMap.reset(new BSTScrapHashMap<BSFixedString, unsigned int>());
            return *spStrReferenceMap;
        }
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_GetReferenceMap

// @f4 0x14270ec50  bsscript/BSScriptUtilities.cpp:522
namespace ns_BSScript_Internal_WritableStringTable_WriteSizedInt {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    namespace Internal
    {
        // How many bytes a string index takes (value names assumed).
        enum StringIndexSize
        {
            INDEX_SIZE_16 = 0,
            INDEX_SIZE_32 = 1,
        };

        // src: PC_PDB_2019 (WritableStringTable, 24 bytes: the index size at 0x10)
        class WritableStringTable
        {
        public:
        private:
            bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;

        public:
            void* spStringTable;               // 0x00
            void* spStrReferenceMap;           // 0x08
            const StringIndexSize IndexSize;   // 0x10
        };

        // Writes a string index in the table's index size.
        // src: PC_PDB_2019 0x14270ec50
        bool WritableStringTable::WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const
        {
            bool bResult = true;
            switch (IndexSize)
            {
            case INDEX_SIZE_16:
            {
                const unsigned short usValue = static_cast<unsigned short>(aValue);
                bResult = arOutput.WriteValue(usValue) == BSStorageDefs::kSuccess;
                break;
            }
            case INDEX_SIZE_32:
            {
                const unsigned int uiValue = aValue;
                bResult = arOutput.WriteValue(uiValue) == BSStorageDefs::kSuccess;
                break;
            }
            }
            return bResult;
        }
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_WriteSizedInt

// @f4 0x14270ed40  bsscript/BSScriptUtilities.cpp:558
void* BSScript_Internal_ReadableTypeTable_ctor(void** self) { *self = NULL; return self; }

// @f4 0x14270ed60  bsscript/BSScriptUtilities.cpp:562
namespace ns_BSScript_Internal_ReadableTypeTable_dtor {
struct Object {
    char pad00[8];
    char list[8];  // 08
};
void BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable(void* item);
void BSTScatterTableBase_KillTable_ReadableTypeTable(void* list, void (*visit)(void* item), bool flag);
void ScrapHeap_Deallocate(void* heap, void* block);

// Deletes the held object: visits its list with BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable, frees its block (header 8 bytes before it), clears the holder.
void BSScript_Internal_ReadableTypeTable_dtor(Object** holder)
{
    Object* object = *holder;
    if (object) {
        BSTScatterTableBase_KillTable_ReadableTypeTable(object->list, BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_dtor

// @f4 0x14270edb0  bsscript/BSScriptUtilities.cpp:572
namespace ns_BSScript_Internal_ReadableTypeTable_Init {
__int64 BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo(__int64);
unsigned char BSScript_Internal_ReadableTypeTable_ReadObjTable(__int64, __int64, __int64, __int64, int);
unsigned char BSScript_Internal_ReadableTypeTable_ReadStructTable(__int64, __int64, __int64, __int64, int);
void BSTScatterTableBase_ReserveImpl_ReadableTypeTable(__int64, int);

unsigned char BSScript_Internal_ReadableTypeTable_Init(__int64 self, __int64 aInput, __int64 arSaveLoadInterface, __int64 arVM)
{
    __int64 v1008;

    unsigned int v1010;


    unsigned int v1013;
    __int64 v1014;


    unsigned int v1017;
    unsigned int v1022;
    __int64 v1031;
    int v_lh1;
    __int64 v1032;
    unsigned int v1033;

    unsigned int v1039;
    unsigned char v1048;

    __int64 saveTypeInfo;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;

    __int64 v1084;
    __int64 v1093;

    __int64 v1095;

    unsigned char v1126;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(aInput))));

    v1010 = (unsigned int)((unsigned int)0);


    v1013 = (unsigned int)(v1010 + (unsigned int)4);
    v1014 = (__int64)((__int64)&v_lh1);


    v1017 = (unsigned int)(v1010);
    v1022 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1008) + 32)))((__int64)(aInput), (int)((int)(v1013)), (__int64)(v1014));
    if (v1022 == (unsigned int)0) {
        v1031 = (__int64)(*(__int64*)((char*)(aInput)));
        v1010 = (unsigned int)(v_lh1);
        v1032 = (__int64)((__int64)&v_lh1);
        v1033 = (unsigned int)((int)4);

        v1039 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1031) + 32)))((__int64)(aInput), (int)((int)(v1033)), (__int64)(v1032));
        if (v1039 == (unsigned int)0) {
            v1017 = (unsigned int)(v_lh1);
            v1048 = (unsigned char)((unsigned char)1);
            goto LocalL;
        }
    }
    v1048 = (unsigned char)((unsigned char)0);
    LocalL:;

    saveTypeInfo = (__int64)BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo((__int64)(self));
    v1063 = (unsigned int)(v1017 + v1010);
    v1064 = (__int64)(saveTypeInfo + (__int64)8);
    BSTScatterTableBase_ReserveImpl_ReadableTypeTable((__int64)(v1064), (int)((int)(v1063)));
    v1078 = (__int64)(*(__int64*)((char*)(arSaveLoadInterface)));

    v1084 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1078) + 168)))((__int64)(arSaveLoadInterface));
    v1093 = (__int64)(v1084);
    if (v1048 != (unsigned char)0) {

        v1095 = (__int64)(v1084);


        v1084 = (unsigned char)BSScript_Internal_ReadableTypeTable_ReadObjTable((__int64)(self), (__int64)(aInput), (__int64)(v1095), (__int64)(arVM), (int)((int)(v1010)));
        if ((unsigned char)(v1084) != (unsigned char)0) {

            v1084 = (unsigned char)BSScript_Internal_ReadableTypeTable_ReadStructTable((__int64)(self), (__int64)(aInput), (__int64)(v1093), (__int64)(arVM), (int)((int)(v1017)));
            if ((unsigned char)(v1084) != (unsigned char)0) {
                v1126 = (unsigned char)((unsigned char)1);
                goto LCopy;
            }
        }
    }
    v1126 = (unsigned char)((unsigned char)0);
    LCopy:;
    return (unsigned char)(v1126);
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_Init

// @f4 0x14270ee90  bsscript/BSScriptUtilities.cpp:594
namespace ns_BSScript_Internal_ReadableTypeTable_Clear {
struct Object {
    char pad00[8];
    char list[8];  // 08
};
void BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable(void* item);
void BSTScatterTableBase_KillTable_ReadableTypeTable(void* list, void (*visit)(void* item), bool flag);
void ScrapHeap_Deallocate(void* heap, void* block);

// Deletes the held object: visits its list with BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable, frees its block (header 8 bytes before it), clears the holder.
void BSScript_Internal_ReadableTypeTable_Clear(Object** holder)
{
    Object* object = *holder;
    if (object) {
        BSTScatterTableBase_KillTable_ReadableTypeTable(object->list, BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_Clear

// @f4 0x14270f340  bsscript/BSScriptUtilities.cpp:644
namespace ns_BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo {
// The allocator registry and the state word consulted before it is used.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

// Engine allocator helpers used by the lazy construction path.
void MemoryManager_UpdateInitState(void* registry, void* state);
void* MemoryManager_GetThreadScrapHeap(void* registry);
void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);
void* BSTScrapHashMap_ctor_Internal(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct ReadableTypeTable {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo();
};

void* ReadableTypeTable::BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo() {
    if (!instance) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        const uint32_t bytes = 0x38;
        void* block = ScrapHeap_Allocate(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? BSTScrapHashMap_ctor_Internal(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo

// @f4 0x14270f3e0  bsscript/BSScriptUtilities.cpp:658
namespace ns_BSScript_Internal_ReadableTypeTable_ReadObjTable {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    void BSFixedString_ctor();
    void BSFixedString_dtor();

private:
    const void* entry; // src: reasoned from the interned string handle
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess }; // src: reasoned from the read result
class StreamBuffer;
}

// src: PC_PDB_2019 0x14270f3e0
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0; // src: reasoned from the storage interface
    virtual uint64_t GetPosition() const = 0;
    virtual void Seek(uint64_t position) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, void* buffer) const = 0;

private:
    long refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;

// src: PC_PDB_2019 0x141b0e470
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton(bool initialized)
    {
        if (!initialized)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x142708740
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Entry, int Alignment> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator>
struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

template <class Traits> class BSTScatterTableBase {
    template <class Key, class Value> friend class BSTScrapHashMap;
protected:
    explicit BSTScatterTableBase(bool initialized) :
        capacity(0), freeCount(0), nextFree(0), endSentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator)
    {
        ScrapHeap* heap = MemoryManager::GetSingleton(initialized).GetThreadScrapHeap();
        entries = 0;
        scrapHeap = heap;
    }

    void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator();

private:
    unsigned int growThreshold; // src: reasoned from the table state
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const void* endSentinel;
    ScrapHeap* scrapHeap;
    void* entries;
};

template <class Key, class Value>
class BSTScrapHashMap {
public:
    BSTScrapHashMap() : table(MemoryManager_Instance_uiinitFence == 2) {}
    void Release() { table.BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(); }

private:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Key>,
                                 BSTScatterTableScrapAllocator<Entry, 8> > Traits;
    void* unk00;
    BSTScatterTableBase<Traits> table;
};

struct BSTSmartPointerIntrusiveRefCount; // src: PC_PDB_2019 0x14270f340

// src: PC_PDB_2019 0x14270f340
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    void Reset() { pointer = 0; }

    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned from the intrusive pointer layout
};

namespace BSScript {

// src: PC_PDB_2019 0x1426f42d0
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& variables,
                         bool includeParents) const;

    bool IsLinked() const { return linkState == kLinked; } // src: reasoned from the link-state check

    long refCount;

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString documentation;
    BSFixedString initialState;
    void* unk30;
    void* unk38;
    enum { kLinked = 3 };
    unsigned int linkState : 2;
};

class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message);
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable;

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    void BSScript_ICachedErrorMessage_ctor();
    void Release() { BSScript_ICachedErrorMessage_dtor(this); }

protected:
    const void* const* dispatch; // src: reasoned from the message interface layout
};

// src: PC_PDB_2019 0x14270f3e0
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name,
                                     BSTSmartPointer<ObjectTypeInfo>& type) = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
                                         unsigned int severity) const = 0;

private:
    long refCount;
};

namespace Internal {

// src: PC_PDB_2019 0x14270e130
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& input, BSFixedString& string) const;
};

// src: PC_PDB_2019 0x14270f3e0
class ReadableTypeTable {
    class SaveTypeInfo;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo> > SaveTypeMap;

    SaveTypeMap* pSaveTypeInfo;
    SaveTypeMap& GetSaveTypeInfo();
    bool ReadObjTable(const BSStorage& aInput, const ReadableStringTable& aStringTable,
                      IVirtualMachine& arVM, unsigned int auiCount);
};

// src: reasoned from the missing-type message captures
struct MissingObjectType {
    const BSFixedString* name;
};

class MissingObjectTypeMessage : public ICachedErrorMessage {
public:
    void Initialize(const MissingObjectType& format)
    {
        BSScript_ICachedErrorMessage_ctor();
        dispatch = &BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable;
        formatter = &format;
        message.BSFixedString_ctor();
    }

    void Release()
    {
        message.BSFixedString_dtor();
        ICachedErrorMessage::Release();
    }

private:
    const MissingObjectType* formatter;
    BSFixedString message;
};

// src: reasoned from the variable parser's callback captures
struct ValidateObjectVariable {
    const BSTSmartPointer<ObjectTypeInfo>* loadedType;
};

template <class SaveTypeMap> struct AddObjectVariable {
    const BSFixedString& parentName;
    SaveTypeMap& saveTypes;
    const BSFixedString& objectName;
};

typedef BSTScrapHashMap<BSFixedString, unsigned int> VariableLookup;

bool ReadAndParseVars(const BSStorage& input, const ReadableStringTable& strings, IVirtualMachine& vm,
                   unsigned int count, const BSFixedString& name, bool isStruct, bool typeIsLinked,
                   const VariableLookup& vars, const ValidateObjectVariable& validate,
                   const void* add);

// src: PC_PDB_2019 0x14270f3e0
bool ReadableTypeTable::ReadObjTable(const BSStorage& aInput,
                                     const ReadableStringTable& aStringTable,
                                     IVirtualMachine& arVM, unsigned int auiCount)
{
    SaveTypeMap& saveTypes = GetSaveTypeInfo();
    bool success = true;
    for (unsigned int index = 0; success && index < auiCount; ++index)
    {
        BSFixedString sobjTypeName;
        BSTSmartPointer<ObjectTypeInfo> ploadedObjType;
        // src: reasoned from the fields read after the object name
        struct ObjectTypeHeader {
            BSFixedString parentName;
            unsigned int variableCount;
        } header;
        BSFixedString& sparentTypeName = header.parentName;
        unsigned int& storedCount = header.variableCount;
        unsigned int varCount = 0;
        sobjTypeName.BSFixedString_ctor();
        sparentTypeName.BSFixedString_ctor();
        const bool headerRead = aStringTable.ReadString(aInput, sobjTypeName) &&
                                aStringTable.ReadString(aInput, sparentTypeName) &&
                                aInput.Read(sizeof(storedCount), &storedCount) == BSStorageDefs::kSuccess;
        if (headerRead)
            varCount = storedCount;

        ploadedObjType.Reset();
        success = arVM.GetScriptObjectType(sobjTypeName, ploadedObjType) &&
                  ploadedObjType.get() && ploadedObjType->IsLinked();

        // src: reasoned from the shared state of variable validation and lookup
        struct VariableReadState {
            ValidateObjectVariable validate;
            VariableLookup lookup;
        } validateFunctor;
        VariableLookup& varLookup = validateFunctor.lookup;
        if (!success)
        {
            // src: reasoned from the message and its formatter capture
            struct MissingObjectTypeReport {
                MissingObjectTypeMessage message;
                MissingObjectType formatter;
            } report;
            report.formatter.name = &sobjTypeName;
            report.message.Initialize(report.formatter);
            arVM.PostCachedErrorToLogger(report.message, 1);
            report.message.Release();
        }
        else
        {
            ploadedObjType->GetVariableHash(varLookup, false);
        }

        validateFunctor.validate.loadedType = &ploadedObjType;
        AddObjectVariable<SaveTypeMap> addFunctor = {sparentTypeName, saveTypes, sobjTypeName};
        success = headerRead &&
                  ReadAndParseVars(aInput, aStringTable, arVM, varCount, sobjTypeName, false, success,
                                varLookup, validateFunctor.validate, &addFunctor);
        varLookup.Release();
        ploadedObjType.Release();
        sparentTypeName.BSFixedString_dtor();
        sobjTypeName.BSFixedString_dtor();
    }
    return success;
}

}
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_ReadObjTable

// @f4 0x14270f660  bsscript/BSScriptUtilities.cpp:710
namespace ns_BSScript_Internal_ReadableTypeTable_ReadStructTable {
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern char BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable[];
class BSStorage {
public:
  struct Methods {
    void *prefix[4];
    unsigned (*Read)(const BSStorage *, unsigned, void *);
  } *methods;
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  char structMetadata[0x68 - 12];
  unsigned eLinkedValid;
};
struct StructPointer {
  StructTypeInfo *ptr;
  StructPointer() : ptr(0) {}
  void Release() {
    StructTypeInfo *type = ptr;
    if (type && type->DecRef() == 0)
      delete type;
  }
};
struct ErrorMessage {
  const void **methods;
  const BSFixedString **capture;
  BSFixedString cache;
};
extern void BSScript_ICachedErrorMessage_ctor(ErrorMessage *);
extern void BSScript_ICachedErrorMessage_dtor(ErrorMessage *);
class IVirtualMachine {
public:
  struct Methods {
    void *prefix[19];
    bool (*GetStruct)(IVirtualMachine *, const BSFixedString &,
                      StructPointer &);
    void *misc[41];
    void (*Trace)(IVirtualMachine *, const ErrorMessage &, unsigned);
  } *methods;
};
namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &, BSFixedString &) const;
};
struct VariableTable {
  struct Table {
    unsigned policy, capacity, freeCount, lastFree;
    void *sentinel;
    ScrapHeap *heap;
    void *entries;
    Table()
        : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator),
          heap(MemoryManager::Instance().GetThreadScrapHeap()), entries(0) {}
    void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator();
  };
  void *mapPolicy;
  Table table;
  void Release() { table.BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(); }
};
extern void BSScript_StructTypeInfo_GetVariableHash(const StructTypeInfo *, VariableTable &);
struct SaveMap;
struct ValidateVariables {
  StructPointer &type;
};
struct AddVariables {
  SaveMap &map;
  const BSFixedString &name;
};
extern bool ReadAndParseVars(const BSStorage &, const ReadableStringTable &,
                          IVirtualMachine &, unsigned, const BSFixedString &,
                          bool, bool, const VariableTable &,
                          const ValidateVariables &, const AddVariables &);
class ReadableTypeTable {
  SaveMap *pSaveTypeInfo;
  SaveMap &BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo();
  bool ReadStructTable(const BSStorage &, const ReadableStringTable &,
                       IVirtualMachine &, unsigned);
};
// src: PC_PDB_2019 0x14270f660
bool ReadableTypeTable::ReadStructTable(const BSStorage &aInput,
                                        const ReadableStringTable &aStringTable,
                                        IVirtualMachine &arVM,
                                        unsigned auiCount) {
  SaveMap &types = BSScript_Internal_ReadableTypeTable_GetSaveTypeInfo();
  bool ok = true;
  for (unsigned i = 0; ok && i < auiCount; ++i) {
    unsigned count = 0;
    BSFixedString sstructTypeName;
    BSFixedString_ctor(&sstructTypeName);
    unsigned storedCount;
    bool read =
        aStringTable.ReadString(aInput, sstructTypeName) &&
        aInput.methods->Read(&aInput, sizeof(storedCount), &storedCount) == 0;
    if (read)
      count = storedCount;
    StructPointer ploadedStructType;
    bool linked =
        arVM.methods->GetStruct(&arVM, sstructTypeName, ploadedStructType) &&
        ploadedStructType.ptr && ploadedStructType.ptr->eLinkedValid == 3;
    VariableTable varLookup;
    if (!linked) {
      const BSFixedString *name = &sstructTypeName;
      ErrorMessage message;
      BSScript_ICachedErrorMessage_ctor(&message);
      message.methods = BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable;
      message.capture = &name;
      BSFixedString_ctor(&message.cache);
      arVM.methods->Trace(&arVM, message, 1);
      BSFixedString_dtor(&message.cache);
      BSScript_ICachedErrorMessage_dtor(&message);
    } else
      BSScript_StructTypeInfo_GetVariableHash(ploadedStructType.ptr, varLookup);
    ValidateVariables validateFunctor = {ploadedStructType};
    AddVariables addFunctor = {types, sstructTypeName};
    ok = read &&
         ReadAndParseVars(aInput, aStringTable, arVM, count, sstructTypeName, true,
                       linked, varLookup, validateFunctor, addFunctor);
    varLookup.Release();
    ploadedStructType.Release();
    BSFixedString_dtor(&sstructTypeName);
  }
  return ok;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_ReadableTypeTable_ReadStructTable

// @f4 0x14270fa10  bsscript/BSScriptUtilities.cpp:772
TwoPointers* BSScript_Internal_WritableTypeTable_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x14270fa30  bsscript/BSScriptUtilities.cpp:776
namespace ns_BSScript_Internal_WritableTypeTable_dtor {
uint64_t BSTScatterTableBase_dtor_StructTypeInfo(uint64_t);
uint64_t ScrapHeap_Deallocate(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_dtor_ObjectTypeInfo(uint64_t);

void BSScript_Internal_WritableTypeTable_dtor(uint64_t self)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value101 == 0)) {
        BSTScatterTableBase_dtor_ObjectTypeInfo(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        ScrapHeap_Deallocate(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(self) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value501 == 0)) {
        BSTScatterTableBase_dtor_StructTypeInfo(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        ScrapHeap_Deallocate(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    }
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_dtor

// @f4 0x14270faa0  bsscript/BSScriptUtilities.cpp:784
namespace ns_BSScript_Internal_WritableTypeTable_AddToTypeTable_ObjectTypeInfo {
// src: PC_PDB_2019 0x14270faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, template argument and layout names of the
// stand-in types; the typedef names in the scatter-table traits and the local name for the object map are
// ours; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}


// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (class BSFixedString, its member, the
// constructors, the destructor and QString; the kit's BSFixedString.h is flag-only and declares no member,
// so this private stand-in carries the PDB's)
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arString) throw();
    BSFixedString(const char* apString);
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

    // src: PDB 1.10.155 (function templates CRC, with the local uiCRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>) throw()
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue) throw()
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() throw() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() throw() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const throw() { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    const TKey& QKey() const { return Key; }
    const TValue& QValue() const { return Value; }

    TKey Key;
    TValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits, the static member; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;

    static const bool bFreeMemoryOnClearC;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the nested functor and
// the member template SetAtIfNotPresent; the typedef names are ours)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPreviousValueFunctor>
    int SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                          TPreviousValueFunctor& arPreviousValueHandler) throw();

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table member, Rehash and
// SetAtIfNotPresentImpl; the typedef names are ours)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    EntryType* pTable;

protected:
    template <class TPreviousValueFunctor>
    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValue) throw()
    {
        const unsigned int uiHash = this->Hash(aKey);
        int iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (iResult == 0)
        {
            Rehash();
            iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return iResult == 1;
    }

    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue) throw()
    {
        NoOpPreviousValueFunctor functor;
        return SetAtIfNotPresentImpl<NoOpPreviousValueFunctor>(aKey, aValue, functor);
    }

private:
    void Rehash() throw();
};

template <class TTraits>
template <class TPreviousValueFunctor>
int BSTScatterTableKernel<TTraits>::SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                                                       TPreviousValueFunctor& arPreviousValueHandler) throw()
{
    // the game's kept copy (0x142713940, 368 bytes with exception regions) is out of line: a stand-in with the same
    // reads and writes (aKey and aValue are read, the pair is stored into a free slot of the table)
    if (uiSize == 0 || uiFree == 0)
        return 0;
    unsigned int uiMask = uiSize - 1;
    unsigned int uiIndex = auiHashValue & uiMask;
    EntryType* pEntry = apTable + uiIndex;
    for (unsigned int uiProbe = 0; uiProbe < uiSize; ++uiProbe)
    {
        if (pEntry == pTerminator)
            break;
        if (pEntry->QKey().pData == aKey.pData)
            return 2;
        if (pEntry->pNext == 0)
            break;
        pEntry = pEntry->pNext;
    }
    unsigned int uiFreeIndex = uiLastFree;
    EntryType* pFree = 0;
    while (uiFreeIndex < uiSize)
    {
        EntryType* pCandidate = apTable + uiFreeIndex;
        if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
        {
            pFree = pCandidate;
            break;
        }
        ++uiFreeIndex;
    }
    if (!pFree && uiLastFree > uiSize)
    {
        for (unsigned int uiI = uiSize; uiI > 0; --uiI)
        {
            EntryType* pCandidate = apTable + (uiI - 1);
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QKey().pData == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI - 1;
                break;
            }
        }
    }
    if (!pFree)
    {
        for (unsigned int uiI = 0; uiI < uiSize; ++uiI)
        {
            EntryType* pCandidate = apTable + uiI;
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI;
                break;
            }
        }
    }
    if (!pFree)
        return 0;
    __try
    {
        *const_cast<KeyType*>(&pFree->QKey()) = aKey;
        *const_cast<ValueType*>(&pFree->QValue()) = aValue;
    }
    __except (1)
    {
        return 0;
    }
    uiLastFree = uiFreeIndex + 1;
    --uiFree;
    return 1;
}

// src: PDB 1.10.155 (class template BSTDefaultScrapScatterTable: the base)
template <class TKey, class TValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKey>,
                                                       BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TKey, class TValue, template <class, class> class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable<TKey, TValue> TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and SetAtIfNotPresent)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAtIfNotPresent(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) throw()
    {
        return this->SetAtIfNotPresentImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: the base)
template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable> >
{
};

// src: PDB 1.10.155 (the intrusive-refcount policy template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) throw()
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr) throw()
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignments, the conversion and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) throw() : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) throw() : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() throw() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw()
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arPtr.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr) throw()
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const throw() { return pPtr; }
    operator void*() const throw() { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    class Array;
    class IComplexType;
    class IFunction;
    class IHandleReaderWriter;
    class Object;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Stack;
    class Struct;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, its union; the enumerators are not used here)
    class TypeInfo
    {
    public:
        enum RawType
        {
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (class Variable, its members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType() throw();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PC_PDB_2019 0x142710580
    bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString) throw();

    namespace Internal
    {
        class CodeTasklet;
        class ReadableStringTable;
        class ReadableTypeTable;
        class WritableTypeTable;
        // src: PDB 1.10.155 (enumeration BSScript::Internal::StringIndexSize)
        enum StringIndexSize
        {
            Small = 0,
            Large = 1
        };

        // src: PDB 1.10.155 (class WritableStringTable, its member at its offset and AddToStringTable; the
        // size, 0x18)
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString) throw();

            uint8_t unknown000[0x10];
            const StringIndexSize IndexSize;
            uint8_t unknown014[4];
        };
    }

    // src: PDB 1.10.155 (the destructor, virtual slots 1 to 25 (overload groups in descending slot order),
    // the size, 0x8)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const BSScript::IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const BSScript::IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void MarkSaveInvalid(BSStorage&) = 0;
        virtual unsigned short GetSaveGameVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object*) const = 0;
        virtual void SetSaveHandleForObject(const BSScript::Object*, unsigned __int64) = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct*) const = 0;
        virtual void SetSaveHandleForStruct(const BSScript::Struct*, unsigned __int64) = 0;
        virtual bool GetStructBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array*) const = 0;
        virtual void SetSaveHandleForArray(const BSScript::Array*, unsigned __int64) = 0;
        virtual bool GetArrayBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSScript::Internal::WritableStringTable& GetWritableStringTable() throw() = 0;
        virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() const throw() = 0;
        virtual const BSScript::Internal::ReadableStringTable& GetReadableStringTable() const = 0;
        virtual BSScript::Internal::WritableTypeTable& GetWritableTypeTable() = 0;
        virtual const BSScript::Internal::WritableTypeTable& GetWritableTypeTable() const = 0;
        virtual const BSScript::Internal::ReadableTypeTable& GetReadableTypeTable() const = 0;
        virtual bool CreateEmptyTasklet(BSScript::Stack*, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };

    namespace Internal
    {
        class ReadableTypeTable;
    }

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs and enumeration, the
    // methods QVariables, QVariableUserFlags and the member template ForEachVariable; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder
        {
            PARENTS_FIRST = 0,
            THIS_TYPE_ONLY = 1,
            PARENTS_LAST = 2
        };

        struct UserFlagInfo
        {
            unsigned __int64 uiData;
        };

        struct VariableInfo
        {
            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        struct InitialValueInfo
        {
            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
        class PropertyTypeInfo
        {
        public:
            enum Permissions
            {
            };

            BSFixedString sParentObjName;
            BSFixedString sPropertyName;
            TypeInfo kType;
            Permissions ePermissions;
            uint8_t unknown01c[4];
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
            unsigned int uiAutoVarIndex;
            unsigned int uiUserFlags;
            BSFixedString sDocString;
        };

        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };

        struct NamedStateInfo
        {
            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
            uint8_t unknown00c[4];
        };

        virtual ~ObjectTypeInfo() throw();
        virtual TypeInfo::RawType GetRawType() const;

        const VariableInfo* QVariables() const
        {
            return reinterpret_cast<const VariableInfo*>(reinterpret_cast<const UserFlagInfo*>(pData) +
                                                          uiUserFlagCount);
        }

        const void* QVariableUserFlags() const
        {
            return reinterpret_cast<const char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                   uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                   uiPropertyCount * sizeof(PropertyInfo) +
                   uiStaticFunctionCount * sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiEmptyStateMemberFunctionCount *
                       sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiNamedStateCount * sizeof(NamedStateInfo);
        }

        template <class TFunctor>
        BSContainer::ForEachResult ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw();
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
            kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw()
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (eLinkedValid == 3)
        {
            if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
                eResult = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);

            const VariableInfo* pVariables = QVariables();
            const VariableInfo* pEnd = pVariables + uiVariableCount;
            const unsigned __int64* puiData = reinterpret_cast<const unsigned __int64*>(QVariableUserFlags());
            const unsigned __int64* puiCursor = puiData;
            unsigned __int64 uiBitInWord = 0;
            for (const VariableInfo* pVariable = pVariables; pVariable != pEnd; ++pVariable)
            {
                if (eResult != BSContainer::Continue)
                    break;

                unsigned int uiFlags = 0;
                if (uiVariableUserFlagCount > 0)
                {
            if (uiVariableUserFlagCount < 32)
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + uiVariableUserFlagCount > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + uiVariableUserFlagCount;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue) & ((1u << uiVariableUserFlagCount) - 1);
            }
            else
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + 32 > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + 32;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue);
            }
                }
                eResult = arFunctor(pVariable->name, pVariable->type, uiFlags, pVariable->isConst);
            }

            if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eResult == BSContainer::Continue)
                return pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        }
        return eResult;
    }

    namespace Internal
    {
        // src: PDB 1.10.155 (class WritableTypeTable, its members and GetObjMap; the size, 0x10)
        class WritableTypeTable
        {
        public:
            void AddToTypeTable(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
                                BSScript::IVMSaveLoadInterface& aSaveLoadInterface);

        private:
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetObjMap() throw();

            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
        };
    }
}

// The lambda of AddToTypeTable, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// The function is WritableTypeTable::AddToTypeTable.
class lambda_7c11f344ebd99a45ac3aa48b25bd7c6b
{
public:
    BSScript::Internal::WritableStringTable& rstringTable;

    lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(BSScript::Internal::WritableStringTable& arStringTable)
        : rstringTable(arStringTable)
    {
    }

    BSContainer::ForEachResult operator()(const BSFixedString& asName, const BSScript::TypeInfo& akType,
                                          unsigned int auiUserFlags, bool abIsConst) const throw();
};

// src: PC_PDB_2019 0x142711400
BSContainer::ForEachResult lambda_7c11f344ebd99a45ac3aa48b25bd7c6b::operator()(const BSFixedString& asName,
                                                                                 const BSScript::TypeInfo& akType,
                                                                                 unsigned int, bool) const throw()
{
    BSScript::Internal::WritableStringTable& rStr = rstringTable;
    rStr.AddToStringTable(asName);
    BSFixedString sTypeName;
    BSScript::TypeAsString(akType, sTypeName);
    rStr.AddToStringTable(sTypeName);
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x14270faa0
void BSScript::Internal::WritableTypeTable::AddToTypeTable(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
    BSScript::IVMSaveLoadInterface& aSaveLoadInterface)
{
    BSScript::Internal::WritableStringTable& rstringTable = aSaveLoadInterface.GetWritableStringTable(); // Q14: reference to the writable string table, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pcurType = apType;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& rObjTypeMap = GetObjMap(); // Q14: reference to the object type map, kept for the bytes (the PDB lists no such local)
    while (pcurType)
    {
        if (!rObjTypeMap.SetAtIfNotPresent(pcurType->sName, pcurType))
            break;
        rstringTable.AddToStringTable(pcurType->sName);
        pcurType->ForEachVariable(lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(rstringTable),
                                  BSScript::ObjectTypeInfo::THIS_TYPE_ONLY);
        pcurType = pcurType->pParentTypeInfo;
    }
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_AddToTypeTable_ObjectTypeInfo

// @f4 0x14270fcf0  bsscript/BSScriptUtilities.cpp:815
namespace ns_BSScript_Internal_WritableTypeTable_AddToTypeTable_StructTypeInfo {
class IVMSaveLoadInterface {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSScript_Internal_WritableTypeTable_GetStructMap(uint64_t);
uint64_t BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Internal_WritableStringTable_AddToStringTable(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(uint64_t, uint64_t);

uint64_t BSScript_Internal_WritableTypeTable_AddToTypeTable_StructTypeInfo(uint64_t self, uint64_t apType, uint64_t aSaveLoadInterface)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aSaveLoadInterface);
    const uint64_t callResult1 = reinterpret_cast<IVMSaveLoadInterface*>(aSaveLoadInterface)->Invoke();
    const uint64_t callResult2 = BSScript_Internal_WritableTypeTable_GetStructMap(self);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apType);
    if (value4 == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4(callResult2 + 0x8, (value4 + 16), apType);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(apType);
    BSScript_Internal_WritableStringTable_AddToStringTable(callResult1, (value6 + 16));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(apType);
    localState1.value1 = value8;
    localState2 = callResult1;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    const uint64_t callResult5 = BSTScatterTableBase_ForEachImpl_lambda_eda8ee28((value8 + 0x40), reinterpret_cast<uintptr_t>(&localState1));
    return callResult5;
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_AddToTypeTable_StructTypeInfo

// @f4 0x14270fd90  bsscript/BSScriptUtilities.cpp:838
namespace ns_BSScript_Internal_WritableTypeTable_Clear {
uint64_t BSTScatterTableBase_dtor_StructTypeInfo(uint64_t);
uint64_t ScrapHeap_Deallocate(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_dtor_ObjectTypeInfo(uint64_t);

void BSScript_Internal_WritableTypeTable_Clear(uint64_t self)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value101 == 0)) {
        BSTScatterTableBase_dtor_ObjectTypeInfo(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        ScrapHeap_Deallocate(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(self) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value501 == 0)) {
        BSTScatterTableBase_dtor_StructTypeInfo(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        ScrapHeap_Deallocate(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    }
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_Clear

// @f4 0x14270fe00  bsscript/BSScriptUtilities.cpp:856

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Write(uint64_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    uint8_t buffered;
};

struct Range {
    uint8_t pad[0xc];
    uint32_t end;
    uint32_t begin;
};

struct Owner {
    Range* first;
    Range* second;
};

int BSStorage_PrepareStreamBuffer(Stream* s, uint64_t size);
bool BSScript_Internal_WritableTypeTable_WriteObjMap(Owner* self, Stream* s, void* extra);
bool BSScript_Internal_WritableTypeTable_WriteStructMap(Owner* self, Stream* s, void* extra);

bool BSScript_Internal_WritableTypeTable_Write(Owner* self, Stream* stream, void* extra)
{
    uint32_t firstCount;
    uint32_t secondCount = 0;
    Range* r = self->first;
    if (!r) {
        if (!self->second) return false;
        firstCount = 0;
    } else {
        firstCount = r->end - r->begin;
    }
    r = self->second;
    if (r)
        secondCount = r->end - r->begin;

    uint32_t value = firstCount;
    int rc;
    if (stream->buffered && stream->buffer) {
        rc = BSStorage_PrepareStreamBuffer(stream, 4);
        if (!rc) {
            StreamBuffer* b = stream->buffer;
            *(uint32_t*)b->cursor = value;
            b->cursor += 4;
        }
    } else {
        rc = stream->Write(4, &value);
    }
    if (rc == 0) {
        value = secondCount;
        if (stream->buffered && stream->buffer) {
            rc = BSStorage_PrepareStreamBuffer(stream, 4);
            if (!rc) {
                StreamBuffer* b = stream->buffer;
                *(uint32_t*)b->cursor = value;
                b->cursor += 4;
            }
        } else {
            rc = stream->Write(4, &value);
        }
        if (rc == 0) {
            if (BSScript_Internal_WritableTypeTable_WriteObjMap(self, stream, extra)) {
                if (BSScript_Internal_WritableTypeTable_WriteStructMap(self, stream, extra))
                    return true;
            }
        }
    }
    return false;
}

// @f4 0x14270ff30  bsscript/BSScriptUtilities.cpp:876
namespace ns_BSScript_Internal_WritableTypeTable_GetObjMap {
// The allocator registry and the state word consulted before it is used.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

// Engine allocator helpers used by the lazy construction path.
void MemoryManager_UpdateInitState(void* registry, void* state);
void* MemoryManager_GetThreadScrapHeap(void* registry);
void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);
void* BSTScrapHashMap_ctor_ObjectTypeInfo(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct WritableTypeTable {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* BSScript_Internal_WritableTypeTable_GetObjMap();
};

void* WritableTypeTable::BSScript_Internal_WritableTypeTable_GetObjMap() {
    if (!instance) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        const uint32_t bytes = 0x38;
        void* block = ScrapHeap_Allocate(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? BSTScrapHashMap_ctor_ObjectTypeInfo(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_GetObjMap

// @f4 0x142710070  bsscript/BSScriptUtilities.cpp:898
namespace ns_BSScript_Internal_WritableTypeTable_WriteObjMap {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteObjMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteObjMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* __restrict pObjTypeMap;
			void* pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult BSScriptUtilities_lambda_7a04f86c_operator_call(
	BSScript::Internal::WriteObjMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710070
bool BSScript::Internal::WritableTypeTable::WriteObjMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bsuccess = true;

	BSScript::Internal::WriteObjMapCapture capture;
	capture.pbSuccess = &bsuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pObjTypeMap = (&this->pObjTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pObjTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pObjTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pObjTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = BSScriptUtilities_lambda_7a04f86c_operator_call(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bsuccess;
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_WriteObjMap

// @f4 0x142710150  bsscript/BSScriptUtilities.cpp:941
namespace ns_BSScript_Internal_WritableTypeTable_WriteStructMap {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteStructMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteStructMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* pObjTypeMap;
			ObjectTypeMap* __restrict pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult BSScriptUtilities_lambda_0a851708_operator_call(
	BSScript::Internal::WriteStructMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710150
bool BSScript::Internal::WritableTypeTable::WriteStructMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bsuccess = true;

	BSScript::Internal::WriteStructMapCapture capture;
	capture.pbSuccess = &bsuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pTypeMap = (&this->pStructTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = BSScriptUtilities_lambda_0a851708_operator_call(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bsuccess;
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_WriteStructMap

// @f4 0x142710230  bsscript/BSScriptUtilities.cpp:974
namespace ns_BSScript_Internal_NativeFunctionStub_GetName {
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_Internal_NativeFunctionStub_GetName(NativeFunctionStub* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetName

// @f4 0x142710240  bsscript/BSScriptUtilities.cpp:978
namespace ns_BSScript_Internal_NativeFunctionStub_GetObjectTypeName {
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint8_t unk18;
};

void* BSScript_Internal_NativeFunctionStub_GetObjectTypeName(NativeFunctionStub* self) {
    return &self->unk18;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetObjectTypeName

// @f4 0x142710250  bsscript/BSScriptUtilities.cpp:982
namespace ns_BSScript_Internal_NativeFunctionStub_GetStateName {
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSScript_Internal_NativeFunctionStub_GetStateName(NativeFunctionStub* self) {
    return &self->unk20;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetStateName

// @f4 0x142710260  bsscript/BSScriptUtilities.cpp:986
namespace ns_BSScript_Internal_NativeFunctionStub_GetReturnType {
// An eight-byte value returned through memory.
struct TypeInfo
{
    TypeInfo(const TypeInfo& other) : value(other.value) {}

    uint64_t value;
};

struct NativeFunctionStub
{
    TypeInfo BSScript_Internal_NativeFunctionStub_GetReturnType() const;

    uint8_t unk00[0x28];
    TypeInfo value; // 0x28
};

// Returns a copy of the value.
TypeInfo NativeFunctionStub::BSScript_Internal_NativeFunctionStub_GetReturnType() const
{
    return value;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetReturnType

// @f4 0x142710280  bsscript/BSScriptUtilities.cpp:990
namespace ns_BSScript_Internal_NativeFunctionStub_GetParamCount {
// src: RTTI (the class is BSScript::Internal::NativeFunctionStub). Stand-in for
// that class, which holds a word-sized value at offset 0x38.
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

// Returns the word-sized value at offset 0x38.
uint16_t BSScript_Internal_NativeFunctionStub_GetParamCount(NativeFunctionStub* self)
{
    return self->unk38;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetParamCount

// @f4 0x142710290  bsscript/BSScriptUtilities.cpp:998
namespace ns_BSScript_Internal_NativeFunctionStub_GetParam {
struct NativeFunctionStub;

struct NativeFunctionStub
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSScript_Internal_VDescTable_GetParam(void*);

void BSScript_Internal_NativeFunctionStub_GetParam(NativeFunctionStub* apArg1)
{
    BSScript_Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetParam

// @f4 0x1427102a0  bsscript/BSScriptUtilities.cpp:1004
namespace ns_BSScript_Internal_NativeFunctionStub_GetStackFrameSize {
namespace BSScript {
namespace Internal {

// Descriptor for a native (code-implemented) Papyrus function. Only the
// layout this accessor needs is declared here; the parameter array lives at
// 0x30 with its element count stored as a 16-bit value at 0x38.
class NativeFunctionStub
{
public:
	virtual ~NativeFunctionStub();

	uint32_t GetStackFrameSize() const;

	uint64_t unk08;   // 0x08
	uint64_t unk10;   // 0x10  function name
	uint64_t unk18;   // 0x18  documentation string
	uint64_t unk20;   // 0x20
	uint64_t unk28;   // 0x28  return type info
	uint64_t unk30;   // 0x30  parameter array data
	uint16_t unk38;   // 0x38  parameter count
};

static_assert(offsetof(NativeFunctionStub, unk38) == 0x38, "parameter count must sit at 0x38");

// Returns the number of parameters registered for this native function.
uint32_t NativeFunctionStub::GetStackFrameSize() const
{
	return unk38;
}

}
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetStackFrameSize

// @f4 0x1427102b0  bsscript/BSScriptUtilities.cpp:1008
namespace ns_BSScript_Internal_NativeFunctionStub_GetIsNative {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionStub*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetIsNative

// @f4 0x1427102c0  bsscript/BSScriptUtilities.cpp:1012
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a byte at offset 0x40.
struct NativeFunctionStubBytes {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
};

// Returns the byte at offset 0x40.
uint8_t BSScript_Internal_NativeFunctionStub_GetIsStatic(NativeFunctionStubBytes* self)
{
    return self->unk40;
}

// @f4 0x1427102d0  bsscript/BSScriptUtilities.cpp:1016
namespace ns_BSScript_Internal_NativeFunctionStub_GetIsEmpty {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionStub*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetIsEmpty

// @f4 0x1427102e0  bsscript/BSScriptUtilities.cpp:1020
namespace ns_BSScript_Internal_NativeFunctionStub_GetFunctionType {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace Internal {
class NativeFunctionStub;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionStub*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetFunctionType

// @f4 0x1427102f0  bsscript/BSScriptUtilities.cpp:1024
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t BSScript_Internal_NativeFunctionStub_GetUserFlags(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}

// @f4 0x142710300  bsscript/BSScriptUtilities.cpp:1028
namespace ns_BSScript_Internal_NativeFunctionStub_GetDocString {
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* BSScript_Internal_NativeFunctionStub_GetDocString(NativeFunctionStub* self) {
    return &self->unk48;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetDocString

// @f4 0x142710310  bsscript/BSScriptUtilities.cpp:1032
namespace ns_BSScript_Internal_NativeFunctionStub_InsertLocals {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;
}
}

void BSScript_Internal_NativeFunctionStub_InsertLocals(BSScript::Internal::NativeFunctionStub*)
{
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_InsertLocals

// @f4 0x142710320  bsscript/BSScriptUtilities.cpp:1042
namespace ns_BSScript_Internal_NativeFunctionStub_Call {
// src: PC_PDB_2019 0x142710320
// BSScript::Internal::NativeFunctionStub::Call

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    void* m_data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T const& aFunctor) throw()
        : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const {}

    T m_functor;
    BSFixedString m_msg;
};

} // namespace Internal

class Variable {
public:
    Variable() throw() {}

    union {
        struct {
            unsigned int type;
            unsigned int reserved;
        };
        unsigned __int64 q0;
    };
    unsigned __int64 q1;

private:
    void Assign(Variable const& arOther) throw();
    friend struct VariableAccess;
};

class ErrorLogger {
public:
    enum Severity : unsigned int {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

private:
    void PostCachedError(ICachedErrorMessage const& aMsg, Severity aSeverity) throw();
    friend struct ErrorLoggerAccess;
};

struct VariableAccess {
    static void assign(Variable& arDest, Variable const& arSource) throw() {
        arDest.Assign(arSource);
    }
};

struct ErrorLoggerAccess {
    static void post(ErrorLogger& aLogger,
                     ICachedErrorMessage const& aMsg,
                     ErrorLogger::Severity aSeverity) throw() {
        aLogger.PostCachedError(aMsg, aSeverity);
    }
};

} // namespace BSScript

int FormatTextBuffer(char* aBuffer, unsigned __int64 aSize, const char* aFormat, ...) throw();

extern __declspec(thread) int32_t etMemContextS;
extern "C" int atexit(void (*aFn)());
extern "C" char atexit_BSScript_Variable_QNoneValue_noneVar;

extern "C" {
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
}

struct Stack {
    char pad[0x70];
    BSScript::Variable result;
};

struct NativeFunctionStub {
    char pad[0x10];
    BSFixedString sName;
};

struct ContextGuard {
    uint32_t prev;
    ContextGuard() throw() : prev(etMemContextS) { etMemContextS = 0x12; }
    ~ContextGuard() throw() { etMemContextS = prev; }
};

int BSScript_Internal_NativeFunctionStub_Call(NativeFunctionStub* aThis, Stack*& apStack,
                  BSScript::ErrorLogger* arkErrorLogger, void* arkVM, bool abInScriptTasklet)
{
    ContextGuard guard;

    const char* name = aThis->sName.QString();

    char serrorText[0x400];
    FormatTextBuffer(serrorText, 0x400, "error: Unbound native function \"%s\" called", name);

    {
        BSScript::Internal::CachedErrorMessageImpl<char*> msg(serrorText);
        BSScript::ErrorLoggerAccess::post(*arkErrorLogger, msg, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        *(unsigned __int64*)&BSScript_Variable_QNoneValue_noneVar = 0;
        *(unsigned int*)&BSScript_Variable_QNoneValue_noneVar = 0;
        *(unsigned __int64*)((char*)&BSScript_Variable_QNoneValue_noneVar + 8) = 0;
        atexit((void (*)())&atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    BSScript::VariableAccess::assign(apStack->result, BSScript_Variable_QNoneValue_noneVar);
    return 0;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_Call

// @f4 0x142710450  bsscript/BSScriptUtilities.cpp:1063
namespace ns_BSScript_Internal_NativeFunctionStub_GetSourceFilename {
extern char sNativeFileNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSScript_Internal_NativeFunctionStub_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::BSScript_Internal_NativeFunctionStub_GetSourceFilename() const
{
    return &sNativeFileNameC;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetSourceFilename

// @f4 0x142710460  bsscript/BSScriptUtilities.cpp:1069
// Clears the result and returns false.
bool BSScript_Internal_NativeFunctionStub_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}

// @f4 0x142710560  bsscript/BSScriptUtilities.cpp:1087
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a flag byte at offset 0x41.
struct NativeFunctionStubFlags {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
    uint8_t flag41;
};

// Returns the flag byte at offset 0x41.
uint8_t BSScript_Internal_NativeFunctionStub_CanBeCalledFromTasklets(NativeFunctionStubFlags* self)
{
    return self->flag41;
}

// @f4 0x142710570  bsscript/BSScriptUtilities.cpp:1091
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void BSScript_Internal_NativeFunctionStub_SetCallableFromTasklets(void* self, char value)
{
    *(static_cast<char*>(self) + 0x41) = value;
}

// @f4 0x142710580  bsscript/BSScriptUtilities.cpp:1115
namespace ns_BSScript_TypeAsString {
class BSFixedString {
    const char *text;

  public:
    BSFixedString &operator=(const BSFixedString &);
    BSFixedString &operator=(const char *);
    const char *QString() const;
};

namespace BSScript {
class ObjectTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class StructTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class TypeInfo {
  public:
    enum RawType {
        None,
        Object,
        String,
        Integer,
        Float,
        Bool,
        Var,
        Struct,
        ObjectArray = 11,
        StringArray,
        IntegerArray,
        FloatArray,
        BoolArray,
        VarArray,
        StructArray
    };
    RawType GetRawType() const;
    ObjectTypeInfo *GetObjectTypeInfo() const;
    ObjectTypeInfo *GetArrayObjectTypeInfo() const;
    StructTypeInfo *GetStructTypeInfo() const;
    StructTypeInfo *GetArrayStructTypeInfo() const;
};
bool TypeAsString(const TypeInfo &, BSFixedString &);
} // namespace BSScript
extern int BSsprintf_char_uint64(char *, unsigned __int64, const char *, ...);
extern BSFixedString sBadTypeC;
extern BSFixedString sNoneTypeC_BSScriptUtilities;
extern BSFixedString sStringTypeC_BSScriptUtilities;
extern BSFixedString sStringArrayTypeC;
extern BSFixedString sIntTypeC_BSScriptUtilities;
extern BSFixedString sIntArrayTypeC;
extern BSFixedString sFloatTypeC_BSScriptUtilities;
extern BSFixedString sFloatArrayTypeC;
extern BSFixedString sBoolTypeC_BSScriptUtilities;
extern BSFixedString sBoolArrayTypeC;
extern BSFixedString sVarTypeC_BSScriptUtilities;
extern BSFixedString sVarArrayTypeC;

// src: PC_PDB_2019 0x142710580
bool BSScript::TypeAsString(const TypeInfo &akTypeInfo, BSFixedString &arsTypeAsString) {
    bool success = true;
    switch (akTypeInfo.GetRawType()) {
    case TypeInfo::None:
        arsTypeAsString = sNoneTypeC_BSScriptUtilities;
        break;
    case TypeInfo::String:
        arsTypeAsString = sStringTypeC_BSScriptUtilities;
        break;
    case TypeInfo::StringArray:
        arsTypeAsString = sStringArrayTypeC;
        break;
    case TypeInfo::Integer:
        arsTypeAsString = sIntTypeC_BSScriptUtilities;
        break;
    case TypeInfo::IntegerArray:
        arsTypeAsString = sIntArrayTypeC;
        break;
    case TypeInfo::Float:
        arsTypeAsString = sFloatTypeC_BSScriptUtilities;
        break;
    case TypeInfo::FloatArray:
        arsTypeAsString = sFloatArrayTypeC;
        break;
    case TypeInfo::Bool:
        arsTypeAsString = sBoolTypeC_BSScriptUtilities;
        break;
    case TypeInfo::BoolArray:
        arsTypeAsString = sBoolArrayTypeC;
        break;
    case TypeInfo::Var:
        arsTypeAsString = sVarTypeC_BSScriptUtilities;
        break;
    case TypeInfo::VarArray:
        arsTypeAsString = sVarArrayTypeC;
        break;
    case TypeInfo::Object: {
        ObjectTypeInfo *info = akTypeInfo.GetObjectTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = sBadTypeC;
        }
        break;
    }
    case TypeInfo::ObjectArray: {
        ObjectTypeInfo *info = akTypeInfo.GetArrayObjectTypeInfo();
        if (info) {
            char sarrayType[1024];
            BSsprintf_char_uint64(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = sBadTypeC;
        }
        break;
    }
    case TypeInfo::Struct: {
        StructTypeInfo *info = akTypeInfo.GetStructTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = sBadTypeC;
        }
        break;
    }
    case TypeInfo::StructArray: {
        StructTypeInfo *info = akTypeInfo.GetArrayStructTypeInfo();
        if (info) {
            char sarrayType[1024];
            BSsprintf_char_uint64(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = sBadTypeC;
        }
        break;
    }
    default:
        arsTypeAsString = sBadTypeC;
        success = false;
    }
    return success;
}
}   // namespace ns_BSScript_TypeAsString

// @f4 0x142710a60  bsscript/BSScriptUtilities.cpp:1285
namespace ns_BSScript_StringIsArrayType {
namespace BSScript
{
	class BSFixedString;
}

class MemoryManager
{
public:
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(MemoryManager::AutoScrapBuffer* buffer, size_t size, unsigned int alignment);
void MemoryManager_AutoScrapBuffer_dtor(MemoryManager::AutoScrapBuffer* buffer);
void BSFixedString_operator_shl(BSScript::BSFixedString* string, const char* text);

namespace BSScript
{
	// Splits "Element[]" into its element type and reports whether asType is an array type.
	char StringIsArrayType(const char* asType, BSFixedString& asElementType)  // src: PDB 1.10.155
	{
		size_t len = strlen(asType);
		if (len <= 2 || asType[len - 2] != '[' || asType[len - 1] != ']')
			return 0;

		MemoryManager::AutoScrapBuffer pbuffer;
		MemoryManager_AutoScrapBuffer_ctor_uint64(&pbuffer, len, 8u);
		char* pPtr = static_cast<char*>(pbuffer.pPtr);
		size_t count = len - 2;
		strncpy_s(pPtr, count + 1, asType, count);
		pPtr[len - 2] = 0;
		BSFixedString_operator_shl(&asElementType, pPtr);
		MemoryManager_AutoScrapBuffer_dtor(&pbuffer);
		return 1;
	}
}
}   // namespace ns_BSScript_StringIsArrayType

// @f4 0x142710b20  bsscript/BSScriptUtilities.cpp:1304
namespace ns_BSScript_StringIsStructType {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

bool BSScript_StringIsStructType(const char* asType, BSFixedString* arsClassName)
{
    const char* separator = strchr(asType, '#');
    if (separator && separator != asType)
    {
        char sbuffer[1024];
        size_t length = separator - asType;
        strncpy_s(sbuffer, length + 1, asType, length);
        *arsClassName = sbuffer;
        return true;
    }
    return false;
}
}   // namespace ns_BSScript_StringIsStructType

// @f4 0x142710ba0  bsscript/BSScriptUtilities.cpp:1321
namespace ns_BSScript_MakeFullyQualifiedStructName {
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
void BSsprintf_char_uint64(__int64, __int64, const char*, __int64, __int64);
void MemoryManager_AutoScrapBuffer_ctor_uint64(__int64, __int64, int);
void MemoryManager_AutoScrapBuffer_dtor(__int64);
void BSFixedString_ctor_char(__int64, __int64);
__int64 BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_operator_shl(__int64, __int64);
extern "C" int atexit(void(*)());

__int64 BSScript_MakeFullyQualifiedStructName(__int64 a0, __int64 asParentObjType, __int64 asStructName)
{
    const char* s1 = (const char*)asParentObjType;
    const char* s2 = (const char*)asStructName;
    unsigned int v1006 = (unsigned int)BSFixedString_QEmptyString_local_static_guard;
    unsigned char t1 = (unsigned char)((unsigned char)v1006 & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        unsigned int v1010 = (unsigned int)(v1006 | (unsigned int)1);
        BSFixedString_QEmptyString_local_static_guard = (int)v1010;
        BSFixedString_ctor_char((__int64)BSFixedString_QEmptyString_empty, (__int64)str_empty);
        atexit((void(*)())(uintptr_t)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(a0, (__int64)BSFixedString_QEmptyString_empty);
    if (s1 != 0 && *s1 != 0 && s2 != 0 && *s2 != 0) {
        __int64 n1 = (__int64)strlen(s1);
        __int64 n2 = (__int64)strlen(s2);
        __int64 sumMinus2 = n1 + n2 - 2;
        __int64 size = sumMinus2 + 4;
        __int64 v_lh0;
        MemoryManager_AutoScrapBuffer_ctor_uint64((__int64)&v_lh0, size, 8);
        __int64 v1074 = v_lh0;
        BSsprintf_char_uint64(v1074, size, "%s#%s", asParentObjType, asStructName);
        BSFixedString_operator_shl(a0, v1074);
        MemoryManager_AutoScrapBuffer_dtor((__int64)&v_lh0);
    }
    return a0;
}
}   // namespace ns_BSScript_MakeFullyQualifiedStructName

// @f4 0x142710cc0  bsscript/BSScriptUtilities.cpp:1337
namespace ns_BSScript_IsTypeOrParentType {
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    long uiRefCount;
    void* sName;
    ObjectTypeInfo* pParentTypeInfo;
};

struct RefOwner {
    void* key;
};

struct RefHolder {
    void* reserved;
    ObjectTypeInfo* head;
};

// FindRefCountedOwner: walks a refcounted node chain looking for the owner key.
// src: reasoned name from the refcounted chain and key comparison.
bool FindRefCountedOwner(RefOwner* asType, RefHolder* arObjToCheck)
{
    bool matched = false;
    ObjectTypeInfo* node = arObjToCheck->head;
    if (node != nullptr) {
        _InterlockedIncrement(&node->uiRefCount);
        while (node != nullptr) {
            if (matched) {
                if (node != nullptr && _InterlockedDecrement(&node->uiRefCount) == 0)
                    delete node;
                break;
            }

            void* key = asType->key;
            matched = (node->sName == key);
            ObjectTypeInfo* next = node->pParentTypeInfo;
            if (next != node) {
                ObjectTypeInfo* old = node;
                node = next;
                if (node != nullptr)
                    _InterlockedIncrement(&node->uiRefCount);
                if (old != nullptr && _InterlockedDecrement(&old->uiRefCount) == 0)
                    delete old;
            }
        }
    }
    return matched;
}
}   // namespace ns_BSScript_IsTypeOrParentType

// @f4 0x142710d70  bsscript/BSScriptUtilities.cpp:29
namespace ns_BSScript_Internal_AddVarToStringTable {
struct MapEntry;

struct FixedStringHandle
{
    uint64_t unk00;
};

void BSScript_Internal_WritableStringTable_AddToStringTable(void* target, FixedStringHandle* source);
void BSFixedString_ctor(void*);
void BSScript_TypeAsString(void* target, FixedStringHandle* value);
void BSFixedString_dtor(MapEntry*);

void BSScript_Internal_AddVarToStringTable(void* arStringTable, FixedStringHandle* asName, void* akType)
{
    FixedStringHandle stype;
    BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, asName);
    BSFixedString_ctor((void*)&stype);
    BSScript_TypeAsString(akType, &stype);
    BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &stype);
    BSFixedString_dtor((MapEntry*)&stype);
}
}   // namespace ns_BSScript_Internal_AddVarToStringTable

// @f4 0x142710dd0  bsscript/BSScriptUtilities.cpp:45
namespace ns_BSScript_Internal_WriteVarType {
extern "C" bool BSScript_Internal_WritableStringTable_WriteString(void* a, void* b, void* c);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSScript_TypeAsString(void* self, void* str);
extern "C" void BSFixedString_dtor(void* self);


extern "C" bool BSScript_Internal_WriteVarType(void* arOutput, void* asName, void* aType, void* aStringTable)
{
    bool first = BSScript_Internal_WritableStringTable_WriteString(aStringTable, arOutput, asName);
    BSFixedString stype;
    BSFixedString_ctor(&stype);
    BSScript_TypeAsString(aType, &stype);
    bool result;
    if (first && BSScript_Internal_WritableStringTable_WriteString(aStringTable, arOutput, &stype)) {
        result = true;
    } else {
        result = false;
    }
    BSFixedString_dtor(&stype);
    return result;
}
}   // namespace ns_BSScript_Internal_WriteVarType

// @f4 0x142710e70  bsscript/BSScriptUtilities.cpp:677
namespace ns_BSScriptUtilities_lambda_b9d7b298_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Unable_to_get_type_s_referenced_by_the_s[];

struct BSScriptVariable_lambda_4db643e3_operator_call_Struct
{
    void* unk00;
};

extern "C" void* BSScriptUtilities_lambda_b9d7b298_operator_call(BSScriptVariable_lambda_4db643e3_operator_call_Struct* self, void* arsError)
{
    char serror[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf_char_uint64(serror, 0x400, str_Unable_to_get_type_s_referenced_by_the_s, name);
    return BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptUtilities_lambda_b9d7b298_operator_call

// @f4 0x142710ed0  bsscript/BSScriptUtilities.cpp:688
namespace ns_BSScriptUtilities_lambda_4b21981f_operator_call {
struct Holder {
    void** table;
};
void** BSScript_ObjectTypeInfo_GetVariable(void* table, void** out, void* key, bool flag);

// True when the lookup of key yields the expected value.
bool BSScriptUtilities_lambda_4b21981f_operator_call(Holder* holder, void* asName, void** aType)
{
    void* table = *holder->table;
    void* found;
    return *aType == *BSScript_ObjectTypeInfo_GetVariable(table, &found, asName, true);
}
}   // namespace ns_BSScriptUtilities_lambda_4b21981f_operator_call

// @f4 0x142711120  bsscript/BSScriptUtilities.cpp:728
namespace ns_BSScriptUtilities_lambda_03f6be17_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Unable_to_get_type_s_referenced_by_the_s_2[];

struct BSScriptVariable_lambda_4db643e3_operator_call_Struct
{
    void* unk00;
};

extern "C" void* BSScriptUtilities_lambda_03f6be17_operator_call(BSScriptVariable_lambda_4db643e3_operator_call_Struct* self, void* arsError)
{
    char serror[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf_char_uint64(serror, 0x400, str_Unable_to_get_type_s_referenced_by_the_s_2, name);
    return BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptUtilities_lambda_03f6be17_operator_call

// @f4 0x142711180  bsscript/BSScriptUtilities.cpp:739
namespace ns_BSScriptUtilities_lambda_32c3ff86_operator_call {
// addr: 0x142711180
// src: reasoned name -- virtual dispatch helper followed by a first-word comparison

void* BSScript_StructTypeInfo_GetVariable(void* fn, void* out, void* arg2, bool flag);

struct Obj { void* vtable; };
struct LocalVT { void* fn0; };

bool BSScriptUtilities_lambda_32c3ff86_operator_call(Obj* obj, void* asName, const void** aType)
{
    void* fn = ((LocalVT*)obj->vtable)->fn0;
    void* local;
    void* result = BSScript_StructTypeInfo_GetVariable(fn, &local, asName, true);
    return *aType == *(const void**)result;
}
}   // namespace ns_BSScriptUtilities_lambda_32c3ff86_operator_call

// @f4 0x142711400  bsscript/BSScriptUtilities.cpp:801
namespace ns_BSScriptUtilities_lambda_7c11f344_operator_call {
// src: PC_PDB_2019 0x142711400
// Adds the name to the string table, builds a type-name string in a
// temporary, adds that too, then releases the temporary.

struct ScriptStringTemp {
    void* data;

};

void* BSScript_Internal_WritableStringTable_AddToStringTable(void* table, const void* name);
void BSFixedString_ctor(ScriptStringTemp* self);
void BSFixedString_dtor(ScriptStringTemp* self);
void BSScript_TypeAsString(const void* type, ScriptStringTemp* out);

int BSScriptUtilities_lambda_7c11f344_operator_call(void* self, const void* asName, const void* akType, const void* formal)
{
    void* table = *(void**)self;
    const void* type = akType;
    BSScript_Internal_WritableStringTable_AddToStringTable(table, asName);
    ScriptStringTemp tmp;
    BSFixedString_ctor(&tmp);
    BSScript_TypeAsString(type, &tmp);
    BSScript_Internal_WritableStringTable_AddToStringTable(table, &tmp);
    BSFixedString_dtor(&tmp);
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptUtilities_lambda_7c11f344_operator_call

// @f4 0x142711470  bsscript/BSScriptUtilities.cpp:828
namespace ns_BSScriptUtilities_lambda_8e604b27_operator_call {

namespace BSScript {
class StringTable;
class TypeInfo;
}

extern void BSScript_Internal_WritableStringTable_AddToStringTable(BSScript::StringTable* table, const BSFixedString& name);
extern BSFixedString* BSFixedString_ctor(BSFixedString* string);
extern bool BSScript_TypeAsString(const BSScript::TypeInfo& type, BSFixedString& name);
extern void BSFixedString_dtor(BSFixedString* string);

// src: Reasoned from interning a name and its script type name in the same table.
int CollectScriptTypeStrings(BSScript::StringTable* const& table, const BSFixedString& asName,
                             const BSScript::TypeInfo& akType) {
    BSScript::StringTable* const strings = table;
    BSScript_Internal_WritableStringTable_AddToStringTable(strings, asName);

    BSFixedString typeName;
    BSFixedString_ctor(&typeName);
    BSScript_TypeAsString(akType, typeName);
    BSScript_Internal_WritableStringTable_AddToStringTable(strings, typeName);
    BSFixedString_dtor(&typeName);

    return BSContainer::Continue;
}
}   // namespace ns_BSScriptUtilities_lambda_8e604b27_operator_call

// @f4 0x142711730  bsscript/BSScriptUtilities.cpp:922
namespace ns_BSScriptUtilities_lambda_70ad86ec_operator_call {
uint64_t BSScript_ObjectTypeInfo_GetVariable(uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t BSScriptUtilities_lambda_70ad86ec_operator_call(uint64_t arg1, uint64_t arg2, uint64_t asName)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    BSScript_ObjectTypeInfo_GetVariable(value2, arg2, asName, 1);
    return arg2;
}
}   // namespace ns_BSScriptUtilities_lambda_70ad86ec_operator_call

// @f4 0x142711920  bsscript/BSScriptUtilities.cpp:958
namespace ns_BSScriptUtilities_lambda_3074a605_operator_call {
void BSScript_StructTypeInfo_GetVariable(void* target, void* result, void* argument, bool flag);

// Calls BSScript_StructTypeInfo_GetVariable on the object behind the holder with the flag set, returning the result.
void* BSScriptUtilities_lambda_3074a605_operator_call(void*** holder, void* result, void* asName)
{
    BSScript_StructTypeInfo_GetVariable(**holder, result, asName, true);
    return result;
}
}   // namespace ns_BSScriptUtilities_lambda_3074a605_operator_call

// @f4 0x142711970  bsscript/BSScriptUtilities.cpp:135
namespace ns_BSScriptUtilities_lambda_9dc072ec_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* BSFixedString_QString(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void BSScriptUtilities_lambda_9dc072ec_operator_call(BSFixedString* str);
};

void Holder::BSScriptUtilities_lambda_9dc072ec_operator_call(BSFixedString* __restrict arsError)
{
    auto t1 = this->d;
    void* x = BSFixedString_QString(t1);
    void* y = BSFixedString_QString(this->c);
    char serror[0x400];
    void* z = BSFixedString_QString(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(serror, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *arsError = serror;
}
}   // namespace ns_BSScriptUtilities_lambda_9dc072ec_operator_call

// @f4 0x142711a40  bsscript/BSScriptUtilities.cpp:151
namespace ns_BSScriptUtilities_lambda_c03fb01d_operator_call {
int BSsprintf(char *, unsigned __int64, char const *, ...);
void BSScriptUtilities_lambda_c03fb01d_operator_call(uint64_t *a1,uint8_t *a2);

uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BSScriptUtilities_lambda_c03fb01d_operator_call(uint64_t *self,uint8_t *arsError)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char serror [1024];

    v1 = ((char *)(((BSFixedString *)(self[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)(self[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*self))->QString()));
    v4 = "script";
    BSsprintf(serror, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)self[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    BSFixedString_operator_shl(arsError,serror);
    return;
}
}   // namespace ns_BSScriptUtilities_lambda_c03fb01d_operator_call

// @f4 0x142711b10  bsscript/BSScriptUtilities.cpp:167
namespace ns_BSScriptUtilities_lambda_15e19293_operator_call {
// src: PC_PDB_2019 0x142711b10
// <lambda_a37fb42c2da9174967d3aa76047bd6c6>::operator()

int BSsprintf_char_uint64(char* buffer, size_t count, const char* format, ...);
void* BSFixedString_operator_shl(void* fixedString, const char* str);
const char* BSFixedString_QString(const void* fixedString);

struct lambda_a37fb42c2da9174967d3aa76047bd6c6
{
    const void* varName;
    const bool* isStruct;
    const void* ownerName;

    void operator()(void* arsError) const;
};

void lambda_a37fb42c2da9174967d3aa76047bd6c6::operator()(void* arsError) const
{
    char serror[1024];

    const char* ownerString = BSFixedString_QString(ownerName);
    const char* varString = BSFixedString_QString(varName);
    BSsprintf_char_uint64(serror, sizeof(serror),
                  "Variable %s on %s %s loaded from save not found within the actual object. This variable will be skipped.",
                  varString,
                  *isStruct ? "struct" : "script",
                  ownerString);
    BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptUtilities_lambda_15e19293_operator_call

// @f4 0x142711bc0  bsscript/BSScriptUtilities.cpp:135
namespace ns_BSScriptUtilities_lambda_6c92b5e9_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* BSFixedString_QString(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void BSScriptUtilities_lambda_6c92b5e9_operator_call(BSFixedString* str);
};

void Holder::BSScriptUtilities_lambda_6c92b5e9_operator_call(BSFixedString* __restrict arsError)
{
    auto t1 = this->d;
    void* x = BSFixedString_QString(t1);
    void* y = BSFixedString_QString(this->c);
    char serror[0x400];
    void* z = BSFixedString_QString(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(serror, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *arsError = serror;
}
}   // namespace ns_BSScriptUtilities_lambda_6c92b5e9_operator_call

// @f4 0x142711c90  bsscript/BSScriptUtilities.cpp:151
namespace ns_BSScriptUtilities_lambda_35d81f77_operator_call {
int BSsprintf(char *, unsigned __int64, char const *, ...);
void BSScriptUtilities_lambda_35d81f77_operator_call(uint64_t *a1,uint8_t *a2);

uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BSScriptUtilities_lambda_35d81f77_operator_call(uint64_t *self,uint8_t *arsError)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char serror [1024];

    v1 = ((char *)(((BSFixedString *)(self[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)(self[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*self))->QString()));
    v4 = "script";
    BSsprintf(serror, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)self[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    BSFixedString_operator_shl(arsError,serror);
    return;
}
}   // namespace ns_BSScriptUtilities_lambda_35d81f77_operator_call

// @f4 0x142711d60  bsscript/BSScriptUtilities.cpp:167
namespace ns_BSScriptUtilities_lambda_1af8c5e2_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_Variable_s_on_s_s_loaded_from_save_not_f[]; // "%s %s %s"-style format

const char* BSFixedString_QString(void* str);                   // the text of a fixed string
void        BSFixedString_operator_shl(void* str, const char* text); // sets a fixed string

// src: reasoned (a script type description)
struct TypeInfo
{
    void BSScriptUtilities_lambda_1af8c5e2_operator_call(void* out) const;

    void*       name;     // 0x00
    const bool* isStruct; // 0x08
    void*       owner;    // 0x10
};

// Formats "<name> <script|struct> <owner>" into the output string.
void TypeInfo::BSScriptUtilities_lambda_1af8c5e2_operator_call(void* arsError) const
{
    const char* ownerName = BSFixedString_QString(owner);
    const char* typeName = BSFixedString_QString(name);
    char serror[0x400];
    FormatTextBuffer(serror, sizeof(serror), str_Variable_s_on_s_s_loaded_from_save_not_f, typeName, *isStruct ? "struct" : "script", ownerName);
    BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptUtilities_lambda_1af8c5e2_operator_call

// @f4 0x142711e10  bsscript/BSScriptUtilities.cpp:69
namespace ns_BSScriptUtilities_lambda_c8ed4544_operator_call {
// src: RTTI (BSFixedString), only the pointer is needed here
struct BSFixedString
{
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A scrap-heap BSTArray of strings: allocator pointer, then data, capacity and size.
struct BSScrapStringArray
{
    void* allocator;        // 00
    BSFixedString* data;    // 08
    uint32_t capacity;      // 10
    uint32_t capacityPad;   // 14
    uint32_t size;          // 18
};

const BSFixedString& BSFixedString_QEmptyString();                                     // the shared empty string
inline bool IsEmptyAt(const BSFixedString* data, uint32_t index)
{
    return data[index] == BSFixedString_QEmptyString();
}

void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString& source);      // BSFixedString::operator=

namespace BSContainer
{
    // src: modding community (CommonLibF4 BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Fills one still-empty slot of a string array that starts at a base index; the result
// says whether the slot was in range and empty.  src: reasoned name
struct FillEmptyStringSlotFunctor
{
    bool* ok;                       // 00
    const uint32_t* baseIndex;      // 08
    BSScrapStringArray* strings;    // 10

    BSContainer::ForEachResult operator()(const BSFixedString& value, uint32_t index) const;
};

BSContainer::ForEachResult FillEmptyStringSlotFunctor::operator()(const BSFixedString& value, uint32_t index) const
{
    *ok = index >= *baseIndex;
    if (*ok)
    {
        index -= *baseIndex;
        *ok = index < strings->size && IsEmptyAt(strings->data, index);
        if (*ok)
            BSFixedString_operator_assign(&strings->data[index], value);
    }
    return *ok ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BSScriptUtilities_lambda_c8ed4544_operator_call

// @f4 0x142711fc0  bsscript/BSScriptUtilities.cpp:69
namespace ns_BSScriptUtilities_lambda_d2d5ece5_operator_call {
int BSScriptUtilities_lambda_d2d5ece5_operator_call(uint64_t *a1,uint8_t *a2,uint32_t a3);

uint8_t * BSFixedString_operator_assign(uint8_t *, uint8_t *);

int BSScriptUtilities_lambda_d2d5ece5_operator_call(uint64_t *self,uint8_t *asName,uint32_t auiIndex)
{
    int64_t v1;
    uint8_t *v2;
    uint32_t v3;

    *(bool *)*self = auiIndex >= *(uint32_t *)self[1];
    if (*(char *)*self == '\0') goto LocalLAB;
    auiIndex = auiIndex - *(int *)self[1];
    if (auiIndex < *(uint32_t *)(self[2] + 0x18)) {
        v1 = *(int64_t *)(self[2] + 8);
        v2 = ((uint8_t *)&(BSFixedString::QEmptyString()));
        if (*(int64_t *)(v1 + (uint64_t)auiIndex * 8) != *(int64_t *)v2) goto LAB;
        v3 = 1;
    }
    else {
LAB:
        v3 = 0;
    }
    *(uint8_t *)*self = v3;
    if (*(char *)*self != '\0') {
        BSFixedString_operator_assign((uint8_t *)(*(int64_t *)(self[2] + 8) + (uint64_t)auiIndex * 8),asName);
    }
LocalLAB:
    return *(char *)*self != '\0';
}
}   // namespace ns_BSScriptUtilities_lambda_d2d5ece5_operator_call

// @f4 0x1427120a0  bsscript/BSScriptUtilities.cpp:85
namespace ns_BSScriptUtilities_lambda_8ff2bca4_operator_call {

BSFixedString_dtor_* BSFixedString_ctor(BSFixedString_dtor_* s) throw();

class Name : public BSFixedString_dtor_
{
public:
    Name() throw() { BSFixedString_ctor(this); }
};

struct Info { void* b; };

struct Lookup
{
    bool BSScript_Internal_WritableStringTable_WriteString(void* key, const BSFixedString_dtor_& name) throw();
};

struct Source
{
    void BSScript_StructTypeInfo_GetVariable(Info* out, const BSFixedString_dtor_& name, bool flag) throw();
};

struct Holder { Source* source; };

void BSScript_TypeAsString(Info* info, BSFixedString_dtor_* out) throw();

class Functor
{
public:
    bool BSScriptUtilities_lambda_8ff2bca4_operator_call(const BSFixedString_dtor_& name);

    bool* result;               // 0x00
    void* key;                  // 0x08
    Holder** holder;  // 0x10
    Lookup* lookup;   // 0x18
};

bool Functor::BSScriptUtilities_lambda_8ff2bca4_operator_call(const BSFixedString_dtor_& asName)
{
    Info info;
    (*holder)->source->BSScript_StructTypeInfo_GetVariable(&info, asName, true);
    Lookup* l = lookup;
    void* k = key;
    bool ok;
    {
        bool found = l->BSScript_Internal_WritableStringTable_WriteString(k, asName);
        Name tmp;
        BSScript_TypeAsString(&info, &tmp);
        if (found && l->BSScript_Internal_WritableStringTable_WriteString(k, tmp))
            ok = true;
        else
            ok = false;
    }
    *result = ok;
    return *result != 0;
}
}   // namespace ns_BSScriptUtilities_lambda_8ff2bca4_operator_call

// @f4 0x142712170  bsscript/BSScriptStructTypeInfo.h:132
namespace ns_BSScriptUtilities_lambda_eda8ee28_operator_call {
class BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw();

    void* data;
};

void BSScript_Internal_WritableStringTable_AddToStringTable(Writer* writer, const BSFixedString* text) throw();

// The type of a script variable.
struct VariableType {
    uint64_t storage[3];
};

void BSScript_TypeAsString(VariableType* type, BSFixedString* name) throw();

// One variable of a script type.
struct VariableInfo {
    uint64_t unk00;
    uint64_t unk08;
    VariableType type;
};

struct ScriptType {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VariableInfo* variables;
    uint64_t unk28;
    uint32_t variableCount;
};

// Writes each variable's name followed by the name of its type.
struct WriteVariableFunctor {
    uint32_t BSScriptUtilities_lambda_eda8ee28_operator_call(const BSFixedString& name, uint32_t index) throw();

    ScriptType* type;
    Writer** writer;
};

uint32_t WriteVariableFunctor::BSScriptUtilities_lambda_eda8ee28_operator_call(const BSFixedString& asName, uint32_t auiIndex) throw()
{
    if (auiIndex < type->variableCount) {
        VariableInfo* variables = type->variables;
        Writer* output = *writer;
        BSScript_Internal_WritableStringTable_AddToStringTable(output, &asName);
        BSFixedString typeName;
        BSScript_TypeAsString(&variables[auiIndex].type, &typeName);
        BSScript_Internal_WritableStringTable_AddToStringTable(output, &typeName);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptUtilities_lambda_eda8ee28_operator_call

// @f4 0x1427121f0  bscore/BSTArray.inl:238
namespace ns_BSTArray_AppendTo_uint_32 {
// src: PC_PDB_2019 0x1427121f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::AppendTo<unsigned int,BSTObjectArenaScrapAlloc,32>
// (BSScript/BSScriptUtilities.cpp)



template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T aData[PageSize];
        Page* pNext;
        Page() : pNext(0) {}
    };

    Page* NewPage()
    {
        Page* reuse = pAvail;
        void* mem = reuse;
        if (reuse) {
            pAvail = reuse->pNext;
        } else {
            mem = this->Allocate(sizeof(Page));
        }
        Page* page = mem ? new (mem) Page : 0;
        if (page) {
            *ppTail = page;
            ppTail = &page->pNext;
        }
        return page;
    }

    T* AddItem();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Alloc, unsigned int PageSize>
T* BSTObjectArena<T, Alloc, PageSize>::AddItem()
{
    if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * PageSize) {
        Page* page = NewPage();
        pCurr = page;
        pCurrAddPos = reinterpret_cast<char*>(page);
        if (!pCurrHeadPos) {
            pCurrHeadPos = reinterpret_cast<char*>(page);
        }
    }
    T* slot = reinterpret_cast<T*>(pCurrAddPos);
    ++Size;
    pCurrAddPos += sizeof(T);
    return slot;
}

template <class T>
struct BSTArrayConstIterator {
    const T* pCurr;
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurr != rhs.pCurr; }
    void operator++() { ++pCurr; }
    const T& operator*() const { return *pCurr; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T2, class Alloc2, unsigned int N>
    bool AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const;
    const T* begin() const { if (!size) return 0; return static_cast<const T*>(this->data); }
    const T* end() const { if (!size) return 0; return static_cast<const T*>(this->data) + size; }

};

template <class T, class Allocator>
template <class T2, class Alloc2, unsigned int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const
{
    BSTArrayConstIterator<T> it = { begin() };
    const T* last = end();
    for (; it.pCurr != last; ++it) {
        T2* slot = arDestObjectArena.AddItem();
        if (slot) {
            *slot = *it;
        }
    }
    return true;
}

template bool BSTArray<unsigned int, BSScrapArrayAllocator>::AppendTo<unsigned int, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace ns_BSTArray_AppendTo_uint_32

// @f4 0x142712310  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_8ff2bca4 {
int BSScriptUtilities_lambda_8ff2bca4_operator_call(void* visitor, void** item);

struct ItemList
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_8ff2bca4(ItemList* list, void* functor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BSScriptUtilities_lambda_8ff2bca4_operator_call(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_8ff2bca4

// @f4 0x142712380  bscore/BSTArray.h:700
struct VisitedItem12380;

// The visitor call for one element; it returns 1 to go on.
int BSScriptUtilities_lambda_f85adb58_operator_call(void* a_visitor, VisitedItem12380** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray12380
{
	void*               unk00;       // 00
	VisitedItem12380**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem12380** begin() { return empty() ? 0 : m_data; }
	VisitedItem12380** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_f85adb58(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray12380::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_f85adb58(void* a_visitor)
{
	int result = 1;
	for (VisitedItem12380*& item : *this) {
		result = BSScriptUtilities_lambda_f85adb58_operator_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}

// @f4 0x142712410  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0a851708 {
int BSScriptUtilities_lambda_0a851708_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_0a851708(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BSScriptUtilities_lambda_0a851708_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0a851708

// @f4 0x1427124b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c8ed4544 {
extern "C" uint32_t BSScriptUtilities_lambda_c8ed4544_operator_call(void* visitor, const uint64_t* key, uint32_t val);
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427124b0
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSScriptUtilities_lambda_c8ed4544_operator_call(aFunctor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c8ed4544

// @f4 0x142712550  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7a04f86c {
int BSScriptUtilities_lambda_7a04f86c_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_7a04f86c(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BSScriptUtilities_lambda_7a04f86c_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7a04f86c

// @f4 0x1427125f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d2d5ece5 {
extern "C" uint32_t BSScriptUtilities_lambda_d2d5ece5_operator_call(void* visitor, const uint64_t* key, uint32_t val);
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427125f0
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSScriptUtilities_lambda_d2d5ece5_operator_call(aFunctor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d2d5ece5

// @f4 0x142712690  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_eda8ee28 {
// BSTScatterTableBase_ForEachImpl_lambda_eda8ee28
// src: PC_PDB_2019 0x142712690


namespace BSScript {
    class TypeInfo {
    public:
        uint64_t raw;
    };

    bool TypeAsString(const TypeInfo& typeInfo, BSFixedString& outStr);

    namespace Internal {
        class WritableStringTable {
        public:
            void AddToStringTable(const BSFixedString& str);
        };
    }
}

extern "C" {
    void BSFixedString_ctor(BSFixedString* self);
    void BSFixedString_dtor(BSFixedString* self);
}

struct PropertyEntry {
    uint64_t pad00[2];
    BSScript::TypeInfo type;
    uint64_t pad18[2];
};

struct StructTypeInfo {
    uint64_t pad00[4];
    PropertyEntry* VariablesA_pBuffer;
    uint64_t pad28;
    uint32_t VariablesA_iSize;
};

struct StringTableHolder {
    BSScript::Internal::WritableStringTable* table;
};

struct PropertyStringVisitor {
    StructTypeInfo* objTypeInfo;
    StringTableHolder* strTblHolder;
};

struct PropertyNameEntry {
    BSFixedString key;
    uint32_t value;
    uint32_t pad0C;
    PropertyNameEntry* next;
};

struct PropertyNameTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    PropertyNameEntry* entries;

    void BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(PropertyStringVisitor* vis) const;
};

void PropertyNameTable::BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(PropertyStringVisitor* aFunctor) const
{
    PropertyNameEntry* cur = NULL;
    PropertyNameEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    PropertyNameEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        StructTypeInfo* ti = aFunctor->objTypeInfo;
        uint32_t idx = cur->value;
        if (idx < ti->VariablesA_iSize) {
            PropertyEntry* props = ti->VariablesA_pBuffer;
            BSScript::Internal::WritableStringTable* wt = aFunctor->strTblHolder->table;
            wt->AddToStringTable(cur->key);
            BSFixedString typeName;
            BSFixedString_ctor(&typeName);
            BSScript::TypeAsString(props[idx].type, typeName);
            wt->AddToStringTable(typeName);
            BSFixedString_dtor(&typeName);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_eda8ee28

// @f4 0x1427128e0  bsscript/BSScriptStructTypeInfo.h:130
namespace ns_BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities {
struct Pair {
    void* object;
    void* argument;
};
struct StructTypeInfo {
    char pad00[0x40];
    char member[1];  // 40
};
void* BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_eda8ee28 on the member at +0x40 with the object and argument as a pair.
void* BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities(StructTypeInfo* object, void* arFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = arFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(object->member, &pair);
}
}   // namespace ns_BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities

// @f4 0x142712910  bsscript/BSScriptStructTypeInfo.h:128
namespace ns_BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities_2 {
struct Pair {
    void* object;
    void* argument;
};
struct StructTypeInfo {
    char pad00[0x40];
    char member[1];  // 40
};
void* BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_eda8ee28 on the member at +0x40 with the object and argument as a pair.
void* BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities_2(StructTypeInfo* object, void* arFunctor)
{
    Pair pair;
    pair.object = object;
    pair.argument = arFunctor;
    return BSTScatterTableBase_ForEachImpl_lambda_eda8ee28(object->member, &pair);
}
}   // namespace ns_BSScript_StructTypeInfo_ForEachVariable_lambda_8e604b27_BSScriptUtilities_2

// @f4 0x142712940  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptUtilities {
void BSTSmartPointer_operator_assign_ReadableTypeTable(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSScriptUtilities(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_ReadableTypeTable(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptUtilities

// @f4 0x1427129b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// A shared object released by reference count.  src: reasoned name
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    ObjectTypeInfo* value;  // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, ObjectTypeInfo** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    ObjectTypeInfo* object = entry->value;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142712b70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* data, void* ptr);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Elem* elem = static_cast<Elem*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk10 != nullptr) {
                    aFunctor(elem, &elem->unk08);
                    void* rc = elem->unk08;
                    elem->unk10 = nullptr;
                    if (rc != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted*>(rc)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rc);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                        }
                    }
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142712c40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_03f6be17 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_03f6be17

// @f4 0x142712cc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_15e19293 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_15e19293

// @f4 0x142712d40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_1af8c5e2 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_1af8c5e2

// @f4 0x142712dc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_35d81f77 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_35d81f77

// @f4 0x142712e40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_6c92b5e9 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_6c92b5e9

// @f4 0x142712ec0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9dc072ec {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9dc072ec

// @f4 0x142712f40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b9d7b298 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b9d7b298

// @f4 0x142712fc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_c03fb01d {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_c03fb01d

// @f4 0x1427137c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptUtilities {
struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_ReadableTypeTable(SmartPtr* dst, const SmartPtr* src);
}

extern "C" void BSTScatterTableKernel_ConstructEntry_ReadableTypeTable(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);


struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) {
        BSFixedString_ctor_2((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    BSFixedString key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1427137c0
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSTSmartPointer_operator_assign_ReadableTypeTable(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_ReadableTypeTable((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_ReadableTypeTable((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptUtilities

// @f4 0x142713940  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo {
struct FixedStr;
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
struct FixedStr {
    void* pData;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_2(this, &o); }
};
struct RefObj {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT {
    RefObj* ptr;
    __forceinline ValT(const ValT& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const ValT* value);

struct ScatterEntry {
    FixedStr key;
    ValT value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const ValT& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValT* value);
};

// src: PC_PDB_2019 0x142713940
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const ValT* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo

// @f4 0x142713ab0  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo {
struct FixedStr;
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
struct FixedStr {
    void* pData;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_2(this, &o); }
};
struct RefObj {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT {
    RefObj* ptr;
    __forceinline ValT(const ValT& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const ValT* value);

struct ScatterEntry {
    FixedStr key;
    ValT value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const ValT& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValT* value);
};

// src: PC_PDB_2019 0x142713ab0
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const ValT* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo

// @f4 0x142713c20  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities(void** a_key, void* a_value, void* a_extra);
};

bool HashMap::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo(entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator();
        result = BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo(entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities

// @f4 0x142713cc0  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_2 {
struct HashEntry;
struct HashValue;
struct BSFixedString
{
    const char* pData;
};

struct NameTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_2(const BSFixedString& key, const HashValue& value, HashEntry** result);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
int32_t BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo(NameTable* table, HashEntry* entries, uint32_t hash, const BSFixedString& key, const HashValue& value, HashEntry** result);
void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(NameTable* table);

bool NameTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_2(const BSFixedString& aKey, const HashValue& aValue, HashEntry** arPreviousValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_uint64(&hashOutput, aKey.pData, 0);
    const uint32_t hash = hashOutput;
    int32_t status = BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo(this, entries, hash, aKey, aValue, arPreviousValue);
    while (!status)
    {
        BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(this);
        status = BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo(this, entries, hash, aKey, aValue, arPreviousValue);
    }
    return status == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_2

// @f4 0x142713d60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptUtilities {
void BSTScatterTableBase_Rehash_ReadableTypeTable(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptUtilities(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptUtilities(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptUtilities(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ReadableTypeTable(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptUtilities

// @f4 0x1427144c0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_Internal_ReadableStringTable_StringEntry_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSScript_Internal_ReadableStringTable_StringEntry_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_Internal_ReadableStringTable_StringEntry_ctor

// @f4 0x1427144f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ReadableStringTable {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_ReadableStringTable(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ReadableStringTable

// @f4 0x142714520  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_ObjectTypeInfo {
extern const char BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_ObjectTypeInfo(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_ObjectTypeInfo

// @f4 0x142714580  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_Internal {
extern const char BSTScatterTableKernel_deadbeef_ReadableTypeTable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_Internal(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ReadableTypeTable;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_Internal

// @f4 0x1427145e0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_StructTypeInfo {
extern const char BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_StructTypeInfo(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_StructTypeInfo

// @f4 0x142714640  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ObjectTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_ObjectTypeInfo(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ObjectTypeInfo

// @f4 0x1427146a0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ReadableTypeTable {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ReadableTypeTable;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_ReadableTypeTable(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ReadableTypeTable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ReadableTypeTable

// @f4 0x142714700  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_StructTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_StructTypeInfo(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_StructTypeInfo

// @f4 0x142714760  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_ReadableStringTable {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ReadableStringTable(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ReadableStringTable

// @f4 0x1427147a0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_ObjectTypeInfo {
// The object this initializer builds holds a pointer to a shared table, a few
// cleared counters and a cached reference to a lazily constructed singleton.
extern "C" {
extern char BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void* MemoryManager_UpdateInitState(void* object, void* guard);
void* MemoryManager_GetThreadScrapHeap(void* object);
}

struct InitObject {
    int field00;
    int field04;
    int field08;
    int field0c;
    void* table;
    void* singleton;
    void* volatile field20;
};

// Constructs an InitObject, ensuring the shared singleton is initialized.
extern "C" InitObject* BSTScatterTableBase_ctor_ObjectTypeInfo(InitObject* self) {
    int zero = 0;

    self->table = BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
    self->field04 = zero;
    self->field08 = zero;
    self->field0c = zero;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    self->singleton = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    self->field20 = (void*)zero;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ctor_ObjectTypeInfo

// @f4 0x142714800  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_ReadableTypeTable {
extern const char BSTScatterTableKernel_deadbeef_ReadableTypeTable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_ReadableTypeTable(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ReadableTypeTable;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_ReadableTypeTable

// @f4 0x142714860  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_StructTypeInfo {
struct TableAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const TableEntry BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
TableAllocator* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* BSTScatterTableBase_ctor_StructTypeInfo(ScatterTable* table)
{
    table->chainEnd = &BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    table->allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    table->entries = 0;
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_StructTypeInfo

// @f4 0x1427148c0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectTypeInfo {
struct ObjectTypeInfo {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object {
    char head[8];
    ObjectTypeInfo* ref;  // 08
};
void BSFixedString_ctor_2(Object* object);

// Constructs the object: its head through BSFixedString_ctor_2, then a new reference to ref.
Object* BSTScatterTableDefaultKVStorage_ctor_ObjectTypeInfo(Object* object, void* aKey, ObjectTypeInfo** aValue)
{
    BSFixedString_ctor_2(object);
    object->ref = *aValue;
    if (*aValue) {
        _InterlockedIncrement(&(*aValue)->refCount);
    }
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectTypeInfo

// @f4 0x142714900  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ReadableTypeTable {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_ReadableTypeTable(TargetObject* object, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ReadableTypeTable

// @f4 0x142714940  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_StructTypeInfo {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls {
    void* vtable;
    void* ref;
};


extern "C" Cls* BSTScatterTableDefaultKVStorage_ctor_StructTypeInfo(Cls* self, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(self);
    self->ref = *aValue;
    void* p = *aValue;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted*>(p)->refCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_StructTypeInfo

// @f4 0x142714980  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ObjectTypeInfo {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    BSFixedString str;
    RefCounted* ptr;
    void* unk10;
};

extern "C" Target* BSTScatterTableEntry_ctor_ObjectTypeInfo(Target* self, void* apNext, const void* aKey, RefCounted** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    RefCounted* obj = *aValue;
    self->ptr = obj;
    RefCounted* obj2 = *aValue;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ObjectTypeInfo

// @f4 0x1427149d0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ReadableTypeTable {
extern "C" void BSFixedString_ctor_2(void* dest, void* src);
extern "C" long _InterlockedIncrement(long volatile* addend);

struct SaveTypeInfo {
    long volatile refCount;
};

struct RefHolder {
    SaveTypeInfo* ref;
};

struct TargetObject {
    void* slot0;
    SaveTypeInfo* ref;
    void* slot10;
};

TargetObject* BSTScatterTableEntry_ctor_ReadableTypeTable(TargetObject* self, void* apNext, RefHolder* aKey, RefHolder* aValue)
{
    BSFixedString_ctor_2(self, aKey);
    self->ref = aValue->ref;
    if (aValue->ref)
        _InterlockedIncrement(&aValue->ref->refCount);
    self->slot10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ReadableTypeTable

// @f4 0x142714a20  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_StructTypeInfo {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    BSFixedString str;
    RefCounted* ptr;
    void* unk10;
};

extern "C" Target* BSTScatterTableEntry_ctor_StructTypeInfo(Target* self, void* apNext, const void* aKey, RefCounted** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    RefCounted* obj = *aValue;
    self->ptr = obj;
    RefCounted* obj2 = *aValue;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_StructTypeInfo

// @f4 0x142714ad0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ObjectTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ObjectTypeInfo(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ObjectTypeInfo

// @f4 0x142714b10  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_Internal {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_Internal(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_Internal

// @f4 0x142714b50  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_StructTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_StructTypeInfo(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_StructTypeInfo

// @f4 0x142714b90  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_ObjectTypeInfo {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    void** dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScrapHashMap_ctor_ObjectTypeInfo();
};

ScratchScatterTable* ScratchScatterTable::BSTScrapHashMap_ctor_ObjectTypeInfo()
{
    chainEnd = &BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTScrapHashMap_ctor_ObjectTypeInfo

// @f4 0x142714bf0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_Internal {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ReadableTypeTable;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_Internal(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ReadableTypeTable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_Internal

// @f4 0x142714c50  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_StructTypeInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_StructTypeInfo(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_StructTypeInfo

// @f4 0x142714d10  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_ctor

// @f4 0x142714d50  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_ctor

// @f4 0x142714d90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_ctor

// @f4 0x142714dd0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_ctor

// @f4 0x142714e10  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_ctor

// @f4 0x142714e50  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_ctor

// @f4 0x142714e90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_ctor

// @f4 0x142714ed0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_ctor

// @f4 0x142715020  bsscript/BSScriptUtilities.cpp:544
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_ctor {
struct SaveTypeInfo;

struct SaveTypeInfo
{
	unsigned int uiRefCount;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 VariableIndicies_pScrapHeap;
	unsigned __int64 VariableIndicies_pBuffer;
	unsigned int VariableIndicies_uiAllocSize;
	char pad24[0x4];
	Member28_Object k28;
};

void BSFixedString_ctor(void*);
void BSTArrayBase_ctor(void*);

SaveTypeInfo* BSScript_Internal_ReadableTypeTable_SaveTypeInfo_ctor(SaveTypeInfo* apThis)
{
	apThis->uiRefCount = 0;
	BSFixedString_ctor(&apThis->k8);
	apThis->VariableIndicies_pScrapHeap = 0;
	apThis->VariableIndicies_pBuffer = 0;
	apThis->VariableIndicies_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k28);
	return apThis;
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_ctor

// @f4 0x1427150d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ObjectTypeInfo {
// A shared object released by reference count.  src: reasoned name
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    uint64_t Name_HeapTypeBits;                  // 0x00
    ObjectTypeInfo* value;   // 0x08
    MapEntry* next;        // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(MapEntry* entry, ObjectTypeInfo** value);

void BSTScatterTableBase_dtor_ObjectTypeInfo(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(entry, &entry->value);
                    ObjectTypeInfo* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ObjectTypeInfo

// @f4 0x1427151a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_StructTypeInfo {
// A shared object released by reference count.  src: reasoned name
struct StructTypeInfo
{
    virtual ~StructTypeInfo();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct LocalMapEntry
{
    uint64_t unk00;                  // 0x00
    StructTypeInfo* value;   // 0x08
    LocalMapEntry* next;        // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    LocalMapEntry* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(LocalMapEntry* entry, StructTypeInfo** value);

void BSTScatterTableBase_dtor_StructTypeInfo(HashMap* map)
{
    LocalMapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(entry, &entry->value);
                    StructTypeInfo* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    BSFixedString_dtor((MapEntry*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_StructTypeInfo

// @f4 0x142715260
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ObjectTypeInfo {
// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_ObjectTypeInfo();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_ObjectTypeInfo()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ObjectTypeInfo

// @f4 0x142715300
namespace ns_BSTScatterTableDefaultKVStorage_dtor_StructTypeInfo {
// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_StructTypeInfo();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_StructTypeInfo()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_StructTypeInfo

// @f4 0x142715330  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_ObjectTypeInfo {
// NiRefObject-style: virtual destructor first, count at +8.
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    uint32_t uiRefCount;          // 0x08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->uiRefCount) == 0)
            delete pointer;
    }

    T* object;
};

class Entry_BSTScatterTableEntry_dtor_ObjectTypeInfo
{
public:
    ~Entry_BSTScatterTableEntry_dtor_ObjectTypeInfo() throw();

    BSFixedString_dtor_ name;               // 0x00
    NiPointer<ObjectTypeInfo> object;   // 0x08
    void* owner;                                    // 0x10
};

Entry_BSTScatterTableEntry_dtor_ObjectTypeInfo::~Entry_BSTScatterTableEntry_dtor_ObjectTypeInfo() throw()
{
    owner = 0;
}
}   // namespace ns_BSTScatterTableEntry_dtor_ObjectTypeInfo

// @f4 0x142715380  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_StructTypeInfo {
struct StructTypeInfo
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableEntry_dtor_StructTypeInfo(void** apThis)
{
	apThis[2] = 0;
	StructTypeInfo* pObject = static_cast<StructTypeInfo*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_StructTypeInfo

// @f4 0x1427154c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_dtor

// @f4 0x1427154e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_dtor

// @f4 0x142715500
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_dtor

// @f4 0x142715520
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_dtor {
// The object begins with the BSScript::ICachedErrorMessage vtable. The
// subobject at +0x10 holds a reference that is released before the vtable
// pointer is (re)installed by the base constructor.
struct CachedMessage {
    void* vtable;     // 0x00
    uint64_t unk08;   // 0x08
    BSSpinLock refs;  // 0x10
};

void BSFixedString_dtor(void* p);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* p);

void BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_dtor(CachedMessage* p) {
    BSFixedString_dtor(&p->refs);
    BSScript_ICachedErrorMessage_dtor(p);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_dtor

// @f4 0x142715540
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_dtor

// @f4 0x142715560
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_dtor

// @f4 0x142715580
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_dtor

// @f4 0x1427155a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_dtor

// @f4 0x1427155c0  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_BSTObjectArena_32 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor_BSTObjectArena_32(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}
}   // namespace ns_std_unique_ptr_dtor_BSTObjectArena_32

// @f4 0x142715610  VC/Memory:1398
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* param);
}

void std_unique_ptr_dtor_BSTScrapHashMap(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = (reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = (reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}

// @f4 0x1427156b0  bscore/BSScrapArray.h:93
namespace ns_BSScrapArray_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScrapArray_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScrapArray_operator_new

// @f4 0x142715720  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSTScrapHashMap_BSFixedString_unsigned_int_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_operator_new

// @f4 0x142715790  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_operator_new_ObjectTypeInfo {
struct MemoryManager;
struct Heap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
Heap* MemoryManager_GetThreadScrapHeap(MemoryManager*);
void* ScrapHeap_Allocate(Heap*, size_t bytes, uint32_t alignment);

struct AllocationHeader {
    Heap* heap;
};

void* BSTScrapHashMap_operator_new_ObjectTypeInfo(size_t auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Heap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    AllocationHeader* allocation = static_cast<AllocationHeader*>(
        ScrapHeap_Allocate(heap, auiBytes + sizeof(AllocationHeader), 8));
    if (allocation) {
        allocation->heap = heap;
        ++allocation;
    }
    return allocation;
}
}   // namespace ns_BSTScrapHashMap_operator_new_ObjectTypeInfo

// @f4 0x142715800  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_operator_new_Internal {

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Allocates size bytes from the thread's scrap heap behind an 8-byte header holding the heap.
void* BSTScrapHashMap_operator_new_Internal(size_t auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    ScrapHeap** block = (ScrapHeap**)ScrapHeap_Allocate(heap, auiBytes + 8, 8);
    if (block)
    {
        *block = heap;
        ++block;
    }
    return block;
}
}   // namespace ns_BSTScrapHashMap_operator_new_Internal

// @f4 0x142715870  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_operator_new_StructTypeInfo {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSTScrapHashMap_operator_new_StructTypeInfo(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSTScrapHashMap_operator_new_StructTypeInfo

// @f4 0x1427158e0  bsscript/BSScriptUtilities.cpp:542
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScript_Internal_ReadableTypeTable_SaveTypeInfo_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_operator_new

// @f4 0x142715a80  VC/Memory:1310
namespace ns_std_unique_ptr_operator_assign_BSScrapArray {
uint64_t std_default_delete_operator_call_BSScrapArray(uint64_t, uint64_t);

uint64_t std_unique_ptr_operator_assign_BSScrapArray(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (value1 == 0) {
        return self;
    }
    std_default_delete_operator_call_BSScrapArray(self, value1);
    *reinterpret_cast<uint64_t*>(self) = 0;
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_BSScrapArray

// @f4 0x142715ab0  VC/Memory:1310
namespace ns_std_unique_ptr_operator_assign_BSTObjectArena_32 {
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct {
    void* ptr;
};

extern "C" std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* std_unique_ptr_operator_assign_BSTObjectArena_32(std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(ptr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_BSTObjectArena_32

// @f4 0x142715b10  VC/Memory:1310
namespace ns_std_unique_ptr_operator_assign_StringTableScrapPage {
extern "C" void BSTObjectArena_dtor_ReadableStringTable(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct {
    void* ptr;
};

extern "C" std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* std_unique_ptr_operator_assign_StringTableScrapPage(std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_dtor_ReadableStringTable(ptr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_StringTableScrapPage

// @f4 0x142715b70  VC/Memory:1310
namespace ns_std_unique_ptr_operator_assign_BSTScrapHashMap {
struct Heap;
struct TableStorage;

struct OwnedTable
{
    uint64_t tableMetadata;

    TableStorage* Storage()
    {
        return reinterpret_cast<TableStorage*>(this + 1);
    }

    Heap*& AllocationHeap()
    {
        return *(reinterpret_cast<Heap**>(this) - 1);
    }
};

void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(TableStorage* storage);
void ScrapHeap_Deallocate(Heap* heap, void* allocation);

struct TableOwner
{
    OwnedTable* table;

    TableOwner* std_unique_ptr_operator_assign_BSTScrapHashMap();
};

TableOwner* TableOwner::std_unique_ptr_operator_assign_BSTScrapHashMap()
{
    OwnedTable* owned = table;
    if (owned)
    {
        BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(owned->Storage());
        Heap*& heap = owned->AllocationHeap();
        ScrapHeap_Deallocate(heap, &heap);
        table = 0;
    }
    return this;
}
}   // namespace ns_std_unique_ptr_operator_assign_BSTScrapHashMap

// @f4 0x142715dc0  VC/Memory:1149
namespace ns_std_default_delete_operator_call_BSTObjectArena_32 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_operator_call_BSTObjectArena_32(void* unused, void* _Ptr)
{
    if (_Ptr == nullptr)
        return;

    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(_Ptr);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_operator_call_BSTObjectArena_32

// @f4 0x142715e10  VC/Memory:1149
namespace ns_std_default_delete_operator_call_BSTScrapHashMap {
struct Block {
    void* owner;     // -8
};
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block, which starts 8 bytes before it.
void std_default_delete_operator_call_BSTScrapHashMap(void* context, char* _Ptr)
{
    if (_Ptr) {
        BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(_Ptr + 8);
        void** block = reinterpret_cast<void**>(_Ptr - 8);
        ScrapHeap_Deallocate(*block, block);
    }
}
}   // namespace ns_std_default_delete_operator_call_BSTScrapHashMap

// @f4 0x142715e40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct ObjectTypeInfo {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct {
    void* unk00;
    ObjectTypeInfo* refCounted;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo(BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* self, int flags)
{
    self->unk10 = 0;
    ObjectTypeInfo* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(self);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo

// @f4 0x142715ec0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ReadableTypeTable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_ReadableTypeTable(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_ReadableTypeTable(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_ReadableTypeTable(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ReadableTypeTable

// @f4 0x142715f20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StructTypeInfo {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct StructTypeInfo {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct {
    void* unk00;
    StructTypeInfo* refCounted;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* BSTScatterTableEntry_scalar_deleting_dtor_StructTypeInfo(BSTScatterTableEntry_scalar_deleting_dtor_ObjectTypeInfo_Struct* self, int flags)
{
    self->unk10 = 0;
    StructTypeInfo* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(self);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StructTypeInfo

// @f4 0x142715fa0
namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_scalar_deleting_dtor {
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_BSFixedString_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_scalar_deleting_dtor

// @f4 0x142715fe0
namespace ns_BSTScrapHashMap_scalar_deleting_dtor_ObjectTypeInfo {
void BSTScatterTableBase_dtor_ObjectTypeInfo(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_dtor_ObjectTypeInfo(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_ObjectTypeInfo((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_scalar_deleting_dtor_ObjectTypeInfo

// @f4 0x142716020
namespace ns_BSTScrapHashMap_scalar_deleting_dtor_Internal {
extern "C" void BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable();
extern "C" void BSTScatterTableBase_KillTable_ReadableTypeTable(void* self, void* fn, uint8_t flag);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);

extern "C" void* BSTScrapHashMap_scalar_deleting_dtor_Internal(void* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_ReadableTypeTable(reinterpret_cast<uint8_t*>(self) + 8, &BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable, 1);
    if ((flags & 1) != 0 && self != nullptr) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8), reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace ns_BSTScrapHashMap_scalar_deleting_dtor_Internal

// @f4 0x142716070
namespace ns_BSTScrapHashMap_scalar_deleting_dtor_StructTypeInfo {
void BSTScatterTableBase_dtor_StructTypeInfo(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_dtor_StructTypeInfo(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_StructTypeInfo((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_scalar_deleting_dtor_StructTypeInfo

// @f4 0x1427160b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_03f6be17 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03f6be17 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03f6be17* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03f6be17* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03f6be17* CachedErrorMessageImpl_03f6be17::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_03f6be17

// @f4 0x142716120
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_15e19293 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_15e19293 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_15e19293* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_15e19293* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_15e19293* CachedErrorMessageImpl_15e19293::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_15e19293

// @f4 0x142716190
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1af8c5e2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1af8c5e2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1af8c5e2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1af8c5e2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1af8c5e2* CachedErrorMessageImpl_1af8c5e2::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1af8c5e2

// @f4 0x142716200
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_35d81f77 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_35d81f77 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_35d81f77* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_35d81f77* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_35d81f77* CachedErrorMessageImpl_35d81f77::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_35d81f77

// @f4 0x142716270
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6c92b5e9 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6c92b5e9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6c92b5e9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6c92b5e9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6c92b5e9* CachedErrorMessageImpl_6c92b5e9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6c92b5e9

// @f4 0x1427162e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9dc072ec {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9dc072ec {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9dc072ec* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9dc072ec* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9dc072ec* CachedErrorMessageImpl_9dc072ec::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9dc072ec

// @f4 0x142716350
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b9d7b298 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b9d7b298 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b9d7b298* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b9d7b298* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b9d7b298* CachedErrorMessageImpl_b9d7b298::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b9d7b298

// @f4 0x1427163c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c03fb01d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c03fb01d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c03fb01d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c03fb01d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c03fb01d* CachedErrorMessageImpl_c03fb01d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c03fb01d

// @f4 0x1427164b0  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_BSScript {
struct StringTableScrapPage
{
    char data[0x1000];
    StringTableScrapPage* pCurr;       // 0x1000
    StringTableScrapPage* pEnd;       // 0x1008
    StringTableScrapPage() throw() { pEnd = (StringTableScrapPage*)&pCurr; pCurr = this; }
};

StringTableScrapPage* BSTObjectArena_Reserve_ReadableStringTable(void* self);

StringTableScrapPage* BSTObjectArena_Allocate_BSScript(void* self)
{
    StringTableScrapPage* page = BSTObjectArena_Reserve_ReadableStringTable(self);
    return page ? new (page) StringTableScrapPage() : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_BSScript

// @f4 0x142716600  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_Internal {
void BSFixedString_ctor(void* member);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotOwner
{
    void* unk00;
    Slot* slots;
};

void BSTArray_ConstructDefaultItems_Internal(SlotOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* slot = &owner->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != nullptr)
        {
            slot->unk00 = nullptr;
            BSFixedString_ctor(&slot->unk08);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_Internal

// @f4 0x142716650  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_ObjectTypeInfo_BSScriptUtilities

// @f4 0x1427166a0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ReadableTypeTable {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_ReadableTypeTable(TargetObject* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ReadableTypeTable

// @f4 0x1427166f0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities {

// The 24-byte record this function fills in.
struct Holder {
    void* first;        // +0x00  reference-counted pointer, set through BSFixedString_ctor_2
    RefObject* second;  // +0x08  reference-counted pointer, set here
    void* value;        // +0x10
};

extern "C" long _InterlockedIncrement(long volatile* value);

// Takes a reference to the caller's slot at `src` and stores it in `dest`.
extern "C" void BSFixedString_ctor_2(void* dest, const void* src);

void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities(Holder* apEntry, void* apNext, const void* aKey, RefObject** aValue)
{
    if (!apEntry) return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->second = *aValue;
    if (*aValue) _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->value = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSmartPointer_BSScript_StructTypeInfo_BSScriptUtilities

// @f4 0x142716770  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
struct ObjectTypeInfo
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(void** apEntry)
{
	apEntry[2] = 0;
	ObjectTypeInfo* pObject = static_cast<ObjectTypeInfo*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427167c0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
struct StructTypeInfo
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(void** apEntry)
{
	apEntry[2] = 0;
	StructTypeInfo* pObject = static_cast<StructTypeInfo*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427168a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSScriptUtilities_2 {

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* freeEntry;
    HashEntry* end;
};

HashEntry* BSTScatterTableKernel_GetAt_BSScriptUtilities_2(const HashTable* table, HashEntry* apTable, uint32_t aHashValue, const uintptr_t& aKey)
{
    HashEntry* found = 0;
    if (apTable)
    {
        size_t index = size_t(table->capacity - 1) & size_t(aHashValue);
        HashEntry* entry = apTable + index;
        if (entry && entry->next)
        {
            uintptr_t searchKey = aKey;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptUtilities_2

// @f4 0x142716900  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ReadableTypeTable {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_ReadableTypeTable(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_ReadableTypeTable(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_ReadableTypeTable(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ReadableTypeTable

// @f4 0x142716a50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_15e19293_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_15e19293_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_15e19293_GetErrorMsg

// @f4 0x142716ad0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_1af8c5e2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_1af8c5e2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1af8c5e2_GetErrorMsg

// @f4 0x142716b50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_35d81f77_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_35d81f77_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_35d81f77_GetErrorMsg

// @f4 0x142716bd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_6c92b5e9_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_6c92b5e9_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c92b5e9_GetErrorMsg

// @f4 0x142716c50  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_9dc072ec_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_9dc072ec_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9dc072ec_GetErrorMsg

// @f4 0x142716d80  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUtilities_lambda_c03fb01d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUtilities_lambda_c03fb01d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c03fb01d_GetErrorMsg

// @f4 0x142716e10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142716e70  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ReadableTypeTable {

// Hash-map bookkeeping: bucket count (power of two), free bucket count and the free-search cursor.
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c

    HashEntry* BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(HashEntry* entries);
};

// Walks the cursor backwards to the next free bucket and takes it; returns null when none are left.
HashEntry* HashTable::BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(HashEntry* apTable)
{
    HashEntry* result = nullptr;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeCursor = (freeCursor - 1) & mask;
            HashEntry* entry = apTable + freeCursor;
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ReadableTypeTable

// @f4 0x142716ed0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427170a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427170b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ReadableTypeTable

// @f4 0x1427170c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427170d0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSScript {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSScript(Obj* apPage) { return (Obj*)(apPage + 0x1010); }
}   // namespace ns_BSTObjectArena_PageEnd_BSScript

// @f4 0x1427170e0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_ObjectTypeInfo {
struct Holder;

Holder* BSTScatterTableDefaultKVStorage_QKey_ObjectTypeInfo(Holder* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_ObjectTypeInfo

// @f4 0x1427170f0  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_ReadableTypeTable(void* value)
{
    return value;
}

// @f4 0x142717100  bscore/BSTScatterTable.h:1615
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_StructTypeInfo(void* object)
{
    return object;
}

// @f4 0x142717110  bscore/BSTScatterTable.h:77
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey_ObjectTypeInfo(void* object)
{
    return object;
}

// @f4 0x142717120  bscore/BSTScatterTable.h:77
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey_ReadableTypeTable(void* object)
{
    return object;
}

// @f4 0x142717130  bscore/BSTScatterTable.h:77
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey_StructTypeInfo(void* object)
{
    return object;
}

// @f4 0x142717140  bsscript/BSScriptInternalVDescTable.h:53
// The object this accessor reads from: a 64-bit field followed by the 16-bit value it returns.
struct Rec {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t BSScript_Internal_VDescTable_QParamCount(Rec* self)
{
    return self->unk08;
}

// @f4 0x142717150  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSFixedString_BSTDefaultScrapScatterTable(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142717160  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_ObjectTypeInfo_BSTDefaultScrapScatterTable(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142717170  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_StructTypeInfo_BSTDefaultScrapScatterTable(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142717180  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BSTScatterTableScrapAllocator {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_BSTScatterTableScrapAllocator

// @f4 0x142717190  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_ObjectTypeInfo_BSTScatterTableScrapAllocator {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427171a0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_StructTypeInfo_BSTScatterTableScrapAllocator {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427171b0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427171c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ReadableTypeTable {
extern char BSTScatterTableKernel_deadbeef_ReadableTypeTable;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_ReadableTypeTable() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_ReadableTypeTable() const
{
    return &BSTScatterTableKernel_deadbeef_ReadableTypeTable;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ReadableTypeTable

// @f4 0x1427171d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x1427171e0  bsscript/BSScriptStructTypeInfo.h:78
bool BSScript_StructTypeInfo_QValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x68) == 0x3u;
}

// @f4 0x1427171f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectTypeInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_ObjectTypeInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectTypeInfo

// @f4 0x142717200  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ReadableTypeTable {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_ReadableTypeTable(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ReadableTypeTable

// @f4 0x142717210  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_StructTypeInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_StructTypeInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_StructTypeInfo

// @f4 0x142717220  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ObjectTypeInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_ObjectTypeInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ObjectTypeInfo

// @f4 0x142717230  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ReadableTypeTable {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_ReadableTypeTable(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ReadableTypeTable

// @f4 0x142717240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_StructTypeInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_StructTypeInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_StructTypeInfo

// @f4 0x142717250  bsscript/BSScriptStructTypeInfo.h:99
struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    int field30;
};

int BSScript_StructTypeInfo_QVariableCount(const Item* self)
{
    return self->field30;
}

// @f4 0x142717260  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142717330  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ReadableTypeTable {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptUtilities_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_ReadableTypeTable(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptUtilities_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ReadableTypeTable

// @f4 0x142717400  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142717540  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ReadableStringTable {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x1010];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1010)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1018);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1010;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_ReadableStringTable

// @f4 0x1427175d0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_ReadableTypeTable {
// BSTScatterTableBase_ReserveImpl_ReadableTypeTable: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl_ReadableTypeTable(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl_ReadableTypeTable(uint32_t auiSize)
{
    if (auiSize && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < auiSize && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_ReadableTypeTable

// @f4 0x1427176b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142717800  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptUtilities_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptUtilities_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ReadableTypeTable(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptUtilities_2

// @f4 0x142717950  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator

// @f4 0x142717ac0  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_3 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_3(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_3(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_ObjectTypeInfo(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTScatterTableScrapAllocator();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_3

// @f4 0x142717b60  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_StructTypeInfo(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_BSScript_StructTypeInfo_BSTScatterTableScrapAllocator();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSmartPointer_BSScript_BSScriptUtilities_4

// @f4 0x142717c00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptUtilities_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptUtilities(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ReadableTypeTable(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSScriptUtilities_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptUtilities(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ReadableTypeTable(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptUtilities_2

// @f4 0x142717c90  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_Internal {

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t pData;
};

class BSScript
{
public:
    class Internal
    {
    public:
        class ReadableStringTable
        {
        public:
            // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
            class StringEntry
            {
            public:
                uint64_t unk00;
                BSFixedString unk08;
            };
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x142717c90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = this->Allocate(aiNewSize, sizeof(T));
        } else {
            result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_SetSize_Internal

// @f4 0x142717e20  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_BSTObjectArena_32 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Payload_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor
{
public:
    ~Payload_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad[8];
};

class Holder
{
public:
    ~Holder() throw()
    {
        if (object)
            delete object;
    }

    Payload_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor* object;
};

void std_unique_ptr_Delete_BSTObjectArena_32(Holder* self)
{
    self->~Holder();
}
}   // namespace ns_std_unique_ptr_Delete_BSTObjectArena_32

// @f4 0x142717e70  VC/Memory:1442
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* param);
}

void std_unique_ptr_Delete_BSTScrapHashMap(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = (reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = (reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}

// @f4 0x142717ef0  VC/Memory:1432
namespace ns_std_unique_ptr_reset_BSScrapArray {
struct Holder {
    void* object;
};
void std_default_delete_operator_call_BSScrapArray(Holder* holder, void* object);

// Replaces the held object, releasing the old one through std_default_delete_operator_call_BSScrapArray.
void std_unique_ptr_reset_BSScrapArray(Holder* holder, void* _Ptr)
{
    void* old = holder->object;
    if (_Ptr != old) {
        if (old) {
            std_default_delete_operator_call_BSScrapArray(holder, old);
        }
        holder->object = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_reset_BSScrapArray

// @f4 0x142717f20  VC/Memory:1432
namespace ns_std_unique_ptr_reset_BSTObjectArena_32 {
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_reset_ButtonHintDataVector_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset_BSTObjectArena_32(std_unique_ptr_reset_ButtonHintDataVector_Struct* self, void* _Ptr)
{
    void* rbx = self->unk00;
    if (_Ptr == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(rbx);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    self->unk00 = _Ptr;
}
}   // namespace ns_std_unique_ptr_reset_BSTObjectArena_32

// @f4 0x142717f90  VC/Memory:1432
namespace ns_std_unique_ptr_reset_StringTableScrapPage {
extern "C" void BSTObjectArena_dtor_ReadableStringTable(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_reset_ButtonHintDataVector_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset_StringTableScrapPage(std_unique_ptr_reset_ButtonHintDataVector_Struct* self, void* _Ptr)
{
    void* rbx = self->unk00;
    if (_Ptr == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_dtor_ReadableStringTable(rbx);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    self->unk00 = _Ptr;
}
}   // namespace ns_std_unique_ptr_reset_StringTableScrapPage

// @f4 0x142718000  VC/Memory:1432
namespace ns_std_unique_ptr_reset_BSTScrapHashMap {
struct Object {
    char pad00[8];
    char member[8];  // 08
};
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Replaces the held object, deleting the old one (BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator, then its block 8 bytes before it).
void std_unique_ptr_reset_BSTScrapHashMap(Object** holder, Object* _Ptr)
{
    Object* old = *holder;
    if (_Ptr != old) {
        if (old) {
            BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(old->member);
            char* block = reinterpret_cast<char*>(old) - 8;
            ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        }
        *holder = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_reset_BSTScrapHashMap

// @f4 0x142b48260  bsscript/BSScriptUtilities.cpp:1096
namespace ns_init_BSScript_sBadTypeC {
class BSFixedString;

extern BSFixedString sBadTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sBadTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sBadTypeC()
{
    BSFixedString_ctor_char(&sBadTypeC, "<bad type>");
    atexit_atonexit(atexit_BSScript_sBadTypeC);
}
}   // namespace ns_init_BSScript_sBadTypeC

// @f4 0x142b48290  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptUtilities, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities

// @f4 0x142b482c0  bsscript/BSScriptUtilities.cpp:1105
namespace ns_init_BSScript_sBoolArrayTypeC {
extern unsigned char sBoolArrayTypeC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sBoolArrayTypeC();

void init_BSScript_sBoolArrayTypeC()
{
    BSFixedString_ctor_char(sBoolArrayTypeC, "Bool[]");
    atexit_atonexit(atexit_BSScript_sBoolArrayTypeC);
}
}   // namespace ns_init_BSScript_sBoolArrayTypeC

// @f4 0x142b482f0  bsscript/BSScriptUtilities.cpp:1104
namespace ns_init_BSScript_sBoolTypeC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sBoolTypeC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sBoolTypeC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sBoolTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sBoolTypeC_BSScriptUtilities, "Bool");
    atexit_atonexit(atexit_BSScript_sBoolTypeC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_sBoolTypeC_BSScriptUtilities

// @f4 0x142b48320  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptUtilities[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptUtilities, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities

// @f4 0x142b48350  bsscript/BSScriptUtilities.cpp:1103
namespace ns_init_BSScript_sFloatArrayTypeC {
extern unsigned char sFloatArrayTypeC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sFloatArrayTypeC();

void init_BSScript_sFloatArrayTypeC()
{
    BSFixedString_ctor_char(sFloatArrayTypeC, "Float[]");
    atexit_atonexit(atexit_BSScript_sFloatArrayTypeC);
}
}   // namespace ns_init_BSScript_sFloatArrayTypeC

// @f4 0x142b48380  bsscript/BSScriptUtilities.cpp:1102
namespace ns_init_BSScript_sFloatTypeC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sFloatTypeC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sFloatTypeC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sFloatTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sFloatTypeC_BSScriptUtilities, "Float");
    atexit_atonexit(atexit_BSScript_sFloatTypeC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_sFloatTypeC_BSScriptUtilities

// @f4 0x142b483b0  bsscript/BSScriptUtilities.cpp:1101
namespace ns_init_BSScript_sIntArrayTypeC {
extern unsigned char sIntArrayTypeC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sIntArrayTypeC();

void init_BSScript_sIntArrayTypeC()
{
    BSFixedString_ctor_char(sIntArrayTypeC, "Int[]");
    atexit_atonexit(atexit_BSScript_sIntArrayTypeC);
}
}   // namespace ns_init_BSScript_sIntArrayTypeC

// @f4 0x142b483e0  bsscript/BSScriptUtilities.cpp:1100
namespace ns_init_BSScript_sIntTypeC_BSScriptUtilities {
extern unsigned char sIntTypeC_BSScriptUtilities[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sIntTypeC_BSScriptUtilities();

void init_BSScript_sIntTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(sIntTypeC_BSScriptUtilities, "Int");
    atexit_atonexit(atexit_BSScript_sIntTypeC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_sIntTypeC_BSScriptUtilities

// @f4 0x142b48410  bsscript/BSScriptUtilities.cpp:1058
namespace ns_init_BSScript_Internal_sNativeFileNameC {
class BSFixedString;

extern BSFixedString sNativeFileNameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Internal_sNativeFileNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Internal_sNativeFileNameC()
{
    BSFixedString_ctor_char(&sNativeFileNameC, "native");
    atexit_atonexit(atexit_BSScript_Internal_sNativeFileNameC);
}
}   // namespace ns_init_BSScript_Internal_sNativeFileNameC

// @f4 0x142b48440  bsscript/BSScriptUtilities.cpp:1097
class BSFixedString;

extern BSFixedString sNoneTypeC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sNoneTypeC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sNoneTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sNoneTypeC_BSScriptUtilities, "None");
    atexit_atonexit(atexit_BSScript_sNoneTypeC_BSScriptUtilities);
}

// @f4 0x142b48470  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptUtilities, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptUtilities

// @f4 0x142b484a0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptUtilities, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptUtilities

// @f4 0x142b484d0  bsscript/BSScriptUtilities.cpp:1099
namespace ns_init_BSScript_sStringArrayTypeC {
extern unsigned char sStringArrayTypeC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sStringArrayTypeC();

void init_BSScript_sStringArrayTypeC()
{
    BSFixedString_ctor_char(sStringArrayTypeC, "String[]");
    atexit_atonexit(atexit_BSScript_sStringArrayTypeC);
}
}   // namespace ns_init_BSScript_sStringArrayTypeC

// @f4 0x142b48500  bsscript/BSScriptUtilities.cpp:1098
namespace ns_init_BSScript_sStringTypeC_BSScriptUtilities {
class BSFixedString;

extern BSFixedString sStringTypeC_BSScriptUtilities;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sStringTypeC_BSScriptUtilities();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sStringTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(&sStringTypeC_BSScriptUtilities, "String");
    atexit_atonexit(atexit_BSScript_sStringTypeC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_sStringTypeC_BSScriptUtilities

// @f4 0x142b48530  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities {
// A pooled, shared string.  src: shared symbol map (class name and constructor)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();

    void* data;
};

extern BSFixedString sUngroupedPropertyGroupNameC_BSScriptUtilities;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities();
int atexit_atonexit(void (*function)());

// Start-up construction of a global string as the empty string, with its destructor scheduled for exit.
void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities()
{
    new (&sUngroupedPropertyGroupNameC_BSScriptUtilities) BSFixedString("");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities

// @f4 0x142b48560  bsscript/BSScriptUtilities.cpp:1107
namespace ns_init_BSScript_sVarArrayTypeC {
extern unsigned char sVarArrayTypeC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sVarArrayTypeC();

void init_BSScript_sVarArrayTypeC()
{
    BSFixedString_ctor_char(sVarArrayTypeC, "Var[]");
    atexit_atonexit(atexit_BSScript_sVarArrayTypeC);
}
}   // namespace ns_init_BSScript_sVarArrayTypeC

// @f4 0x142b48590  bsscript/BSScriptUtilities.cpp:1106
namespace ns_init_BSScript_sVarTypeC_BSScriptUtilities {
extern unsigned char sVarTypeC_BSScriptUtilities[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sVarTypeC_BSScriptUtilities();

void init_BSScript_sVarTypeC_BSScriptUtilities()
{
    BSFixedString_ctor_char(sVarTypeC_BSScriptUtilities, "Var");
    atexit_atonexit(atexit_BSScript_sVarTypeC_BSScriptUtilities);
}
}   // namespace ns_init_BSScript_sVarTypeC_BSScriptUtilities

// @f4 0x142c07720
namespace ns_atexit_BSScript_sBadTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBadTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sBadTypeC() { BSFixedString_dtor(&sBadTypeC); }
}   // namespace ns_atexit_BSScript_sBadTypeC

// @f4 0x142c07730
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUtilities

// @f4 0x142c07740
namespace ns_atexit_BSScript_sBoolArrayTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolArrayTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sBoolArrayTypeC() { BSFixedString_dtor(&sBoolArrayTypeC); }
}   // namespace ns_atexit_BSScript_sBoolArrayTypeC

// @f4 0x142c07750
namespace ns_atexit_BSScript_sBoolTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sBoolTypeC_BSScriptUtilities() { BSFixedString_dtor(&sBoolTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sBoolTypeC_BSScriptUtilities

// @f4 0x142c07760
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUtilities

// @f4 0x142c07770
namespace ns_atexit_BSScript_sFloatArrayTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatArrayTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sFloatArrayTypeC() { BSFixedString_dtor(&sFloatArrayTypeC); }
}   // namespace ns_atexit_BSScript_sFloatArrayTypeC

// @f4 0x142c07780
namespace ns_atexit_BSScript_sFloatTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sFloatTypeC_BSScriptUtilities() { BSFixedString_dtor(&sFloatTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sFloatTypeC_BSScriptUtilities

// @f4 0x142c07790
namespace ns_atexit_BSScript_sIntArrayTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntArrayTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sIntArrayTypeC() { BSFixedString_dtor(&sIntArrayTypeC); }
}   // namespace ns_atexit_BSScript_sIntArrayTypeC

// @f4 0x142c077a0
namespace ns_atexit_BSScript_sIntTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sIntTypeC_BSScriptUtilities() { BSFixedString_dtor(&sIntTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sIntTypeC_BSScriptUtilities

// @f4 0x142c077b0
namespace ns_atexit_BSScript_Internal_sNativeFileNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeFileNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Internal_sNativeFileNameC() { BSFixedString_dtor(&sNativeFileNameC); }
}   // namespace ns_atexit_BSScript_Internal_sNativeFileNameC

// @f4 0x142c077c0
namespace ns_atexit_BSScript_sNoneTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sNoneTypeC_BSScriptUtilities() { BSFixedString_dtor(&sNoneTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sNoneTypeC_BSScriptUtilities

// @f4 0x142c077d0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptUtilities() { BSFixedString_dtor(&sSelfVarNameC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptUtilities

// @f4 0x142c077e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptUtilities() { BSFixedString_dtor(&sStateVarNameC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptUtilities

// @f4 0x142c077f0
namespace ns_atexit_BSScript_sStringArrayTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringArrayTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sStringArrayTypeC() { BSFixedString_dtor(&sStringArrayTypeC); }
}   // namespace ns_atexit_BSScript_sStringArrayTypeC

// @f4 0x142c07800
namespace ns_atexit_BSScript_sStringTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sStringTypeC_BSScriptUtilities() { BSFixedString_dtor(&sStringTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sStringTypeC_BSScriptUtilities

// @f4 0x142c07810
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUtilities

// @f4 0x142c07820
namespace ns_atexit_BSScript_sVarArrayTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarArrayTypeC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sVarArrayTypeC() { BSFixedString_dtor(&sVarArrayTypeC); }
}   // namespace ns_atexit_BSScript_sVarArrayTypeC

// @f4 0x142c07830
namespace ns_atexit_BSScript_sVarTypeC_BSScriptUtilities {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarTypeC_BSScriptUtilities;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sVarTypeC_BSScriptUtilities() { BSFixedString_dtor(&sVarTypeC_BSScriptUtilities); }
}   // namespace ns_atexit_BSScript_sVarTypeC_BSScriptUtilities
